/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
  
*/


#include "cookie.h"
#include <sstream>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <boost/thread/recursive_mutex.hpp>
#include "mod_cpp/gnu.h"


#include "apr.h"
#include "apr_lib.h"
#include "apr_strings.h"

#define APR_WANT_STRFUNC
#include "apr_want.h"

#include "httpd.h"
#include "http_config.h"
#include "http_core.h"
#include "http_request.h"
#include "http_log.h"


static boost::recursive_mutex mutex;
static bool set_cookie(request_rec *r);
static bool refresh_rand_pool();
static bool set_cookie(request_rec *r);

static const time_t valid_time = 10800; // 3 hours
static const time_t expires = 604800; // number of seconds in one week
static const char* name = "BBCookie"; // default name of cookie
//static const char* domain = "test.allmed.net";
static const short int num_rand_pool_buckets = 100; // how much randomness should be cached
static const short int num_cookie_bytes = 16; // number of bytes long the cookie should be
static short int cur_rand_pool_pos = 16000;
static std::vector<unsigned char> rand_buffer(1600);
static const unsigned char table[64] = { 'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
					  'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z',
					  '0','1','2','3','4','5','6','7','8','9','!','#'  };



struct user_info {
	mod_cpp::users::user::id_t id;
	time_t last_access;
};


typedef gnu::hash_map< std::string,user_info,str_hash > user_map_t;
static user_map_t user_map;

mod_cpp::users::user_proxy
mod_cpp::users::get_current_user(  request_rec *r){
	std::string cookie = get_cookie( r );
	if ( ! cookie.empty() ){
		boost::recursive_mutex::scoped_lock scoped_lock( mutex );
		user_map_t::iterator it = user_map.find( cookie );
		if ( it != user_map.end() ){
			if ( (*it).second.last_access >  time(0) - valid_time ){
				(*it).second.last_access = time(0);
				return user::find( (*it).second.id );
			} else {
				user_map.erase( it );
			}
		}
	}
	return user_proxy();
}

bool
mod_cpp::users::login_user( request_rec *r, const user_proxy &user ){
	std::string cookie = get_cookie( r );
	if ( ! cookie.empty() ){
		boost::recursive_mutex::scoped_lock scoped_lock( mutex );
		user_map_t::iterator it = user_map.find( cookie );
		if ( it != user_map.end() ){
			user_map.erase(it);
		} else {
			user_info u = { user->id(),time(0) };
			
			user_map.insert( user_map_t::value_type( cookie,u ) );
		}
		return true;
	}
	return false;
}


std::string
mod_cpp::users::get_cookie(request_rec *r) {
	std::string ret_val;
	const char *cookie;
	const char *value;

	if ( ! ( cookie = apr_table_get( r->headers_in,"Cookie") ) ) {
	       	if ( ! ( cookie = apr_table_get( r->notes,"cookie") ) ) {
			set_cookie(r);
			cookie = apr_table_get( r->notes,"cookie");
		}
	}

   	if ( ( value = ap_strstr_c(cookie, name ) ) ) {
   		value +=  strlen( name )  + 1;  /* Skip over the '=' */
  		ret_val = value;
  		int t = ret_val.find(';');
  		if ( t > 0 )
  			ret_val.erase( t,ret_val.size() );
  	}

	return ret_val;
}

static
bool
refresh_rand_pool(){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex );
	FILE *fp;
	fp = fopen("/dev/urandom", "r");
	if ( fp != NULL ){
		for ( int i = 0 ; i < ( num_rand_pool_buckets * num_cookie_bytes ) ; i++ ){
			rand_buffer[ i ] = getc(fp);
		}
		cur_rand_pool_pos=0;
	}
	fclose(fp);

	return true;
}

static
std::string
get_rand_string(){
	std::string ret_val;
	if ( cur_rand_pool_pos >= ( num_rand_pool_buckets * num_cookie_bytes ) ) {
		refresh_rand_pool();
	}
	boost::recursive_mutex::scoped_lock scoped_lock( mutex );
	for ( int i = cur_rand_pool_pos; i < cur_rand_pool_pos+num_cookie_bytes; i+=3 ) {
		ret_val += table[ rand_buffer[i]  >> 2 ];
		ret_val += table[ ((rand_buffer[i] & 3) << 4) | ( rand_buffer[i+1] >> 4) ];
		ret_val += table[ ((rand_buffer[i+1] & 0xF) << 2) | (rand_buffer[i+2] >> 6) ];
		ret_val += table[ rand_buffer[i+2] & 0x3F ];
	}

	cur_rand_pool_pos += num_cookie_bytes;
	return ret_val;
}


static
bool
set_cookie(request_rec *r) {
	std::stringstream cookie;

	cookie << name << "=" << get_rand_string();

	/* Cookie with date; as strftime '%a, %d-%h-%y %H:%M:%S GMT' */
	cookie << "; path=/; expires=";

	apr_time_exp_t tms;

	apr_time_exp_gmt(&tms, r->request_time + expires * APR_USEC_PER_SEC );

	cookie << apr_day_snames[tms.tm_wday] << ", " 
	       << std::setprecision(2) << tms.tm_mday << "-"
	       << apr_month_snames[tms.tm_mon] << "-"
	       << std::setprecision(2) << tms.tm_year % 100 << " "
	       << std::setprecision(2) << tms.tm_hour << ":"
	       << std::setprecision(2) << tms.tm_min << ":"
	       << std::setprecision(2) << tms.tm_sec << " GMT";

	cookie << "; domain=" << r->server->server_hostname;

	apr_table_setn(r->headers_out,"Set-Cookie", apr_pstrdup(r->pool, cookie.str().c_str() ) );
	apr_table_setn(r->notes, "cookie", apr_pstrdup(r->pool, cookie.str().c_str()));
	return true;
}
