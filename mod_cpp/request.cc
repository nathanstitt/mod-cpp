/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/request.h"
#include "mod_cpp/parameter.h"

#include "http_protocol.h"

#include <sstream>
#include <iomanip>

#include "config.h"

#include "mod_cpp/html.h"
#include "mod_cpp/value_map.h"

#include "mod_cpp/decode_query_args.h"
#include "mod_cpp/user_groups.h"
#include "mod_cpp/user.h"
#include "mod_cpp/group.h"
#include "mod_cpp/permission.h"

#include "tmplsql/lexical_cast.h"

#define ENV_READ_LEN 1024

using namespace mod_cpp;


request::request( request_rec *r ) :
	// seems silly/dangerous to to do this, as output_buffer 
	// isn't defined yet, but is needed to keep gcc 3.x happy
	std::ostream( &output_buffer_ ),
	values_( new request_values( ( M_GET == r->method_number ) ) ),
  
	output_buffer_( r ),
	r_(r),
        recursion_count_( 0 )
{

	//	not sure where this should be set
	//	ap_set_content_type( r_ , "text/html" );

	this->rdbuf( &output_buffer_ );

	values_proxy env = (*(values_->insert("env"))).second;

	char *leftovers = 0;

 	std::string key,memory;
 	int len_read=0;
 	ap_setup_client_block(r_, REQUEST_CHUNKED_ERROR);
	
 	if( ( r_->method_number == M_POST ) || ( r_->method_number == M_PUT ) ) {
 		char buf[ENV_READ_LEN];
 		while( (len_read =  ap_get_client_block(r_, buf, sizeof(buf)-1) ) > 0) {
 			buf[len_read]='\0';

 			decode_query_args( buf,memory,key,env,&leftovers );
 		}
 	} else {
 		if (r_->args)
 			decode_query_args( r_->args, memory,key,env,&leftovers );
 	}

 	finish_query_args_decode( memory,key,env,&leftovers );
	if ( user_ ){
		user_->populate_vars_tree( values_ );
	}

	std::string user = value_map::get_string_value( this->values(),"env.user");
	users::user::id_t u = tmplsql::lexical_cast<users::user::id_t>( user );
	user_ = users::user::find( u  );
	if ( ! user_ ){
		user_ = users::user::find( 1 );
	}
	//	*this << "Cookie = " << users::get_cookie( r_ ) << std::endl;

 
	//	users::permission::dump_tree ( *this );


}

request_rec *
request::raw() const {
	return r_;

}

void
request::set_buffered( bool val ){
	output_buffer_.set_buffered(val);
}

void
request::clear_buffer(){
	output_buffer_.reset();
}

users::user_proxy
request::user() const {
	return user_;
}

bool
request::is_buffered() const {
	return output_buffer_.is_buffered();
}

std::string
request::domain() const{
	return r_->server->server_hostname;
}

int
request::inc_recursive_count(){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_);
	return ++recursion_count_;
}

value_map::value_type
request::values() const {
	return values_;
}

unsigned int
request::flush_buffer(){
	return output_buffer_.flush();
}



request::~request(){
	output_buffer_.flush();
}



void
request::dump() const {
	this->dump_node( values_, 0 );
}


void
request::dump_node( value_map::value_type node, int depth ) const {
	int spaces = depth*25;

	request *r = const_cast<request*>(this);

	*r << "<ul>\n";
	for ( value_map::iterator it = node->begin(); it != node->end(); it++ ){
		r->width(spaces );
		*r << "<li>" << (*it).first;
		if ( (*it).second && (*it).second->size() ) {
			*r << " - " << (*it).second->size() << "\n";
			dump_node( (*it).second, 1+depth );
		} else {
			*r << "\n";
		}
	}
	r->width(spaces );
	*r << "</ul>\n";
}
