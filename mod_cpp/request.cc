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

#define ENV_READ_LEN 1024

using namespace mod_cpp;


request::request( request_rec *r ) :
	// seems silly/dangerous to to do this, as output_buffer 
	// isn't defined yet, but is needed to keep gcc 3.x happy
	std::ostream( &output_buffer_ ),
	env_( new env_values( ( M_GET == r_->method_number ) ) ),
	output_buffer_( r ),
	r_(r)
	//	,user_cookie_( user_cookie::instance() )
{

	//	not sure where this should be set
	//	ap_set_content_type( r_ , "text/html" );

	this->rdbuf( &output_buffer_ );


	values_proxy root = values::root();
	if ( ! root ){
		// FIXME - do something meaningfull here
	}

	values::iterator it = root.find("request");
	if ( it == root.end() ){
		it = root.insert("request",values::value_type( env_ ) );
	} else {
		// FIXME - an error occured somewhere, becouse the request branch is persisting between requests
	}


	std::string cur_env;




	int len_read=0;
	ap_setup_client_block(r_, REQUEST_CHUNKED_ERROR);


	if( ( r_->method_number == M_POST ) || ( r_->method_number == M_PUT ) ) {
		char buf[ENV_READ_LEN];
		while( (len_read =  ap_get_client_block(r_, buf, sizeof(buf)-1) ) > 0) {
			buf[len_read]='\0';
			this->decode( buf,&cur_value,cur_env );
		}
	} else {
		if (r_->args)
			this->decode( r_->args,&it,cur_env );
	}
}



void
request::decode( char *ch, values_proxy &cur_value, std::string& current ){

	// basic steps in alogorith taken from: http://www.papillion.ne.us/~sthomas/cgi_in_c.html
	// I like this better than the examples given on chap 11 of the eagle book, as using that method
	// requires parsing the string more than once.
	size_t ch_len = strlen(ch);

	for (size_t i = 0 ; i < ch_len; i++ ){

 		switch ( ch[i] ) {

			/* test for end of string */
		case '\0':
			i = ch_len;
			break;

  			/* have we reached the end of the curent name? */
  		case '=':
  			if ( ! current.empty() ) {
 				value_map::iterator it = env_.find(current);
				if ( env_.end() == it ) {
					it = env_.insert(current);
				}
				*cur_value = &((*it).second);
				current = "";
 			}
 			break;

  			/* have we reached the end of the value, and are switching to a new name? */
  		case '&':
  			if ( ( ! current.empty() ) && *cur_value ) {
				(*cur_value)->push_back( current);
  				current = "";
  			}
  			break;
  			/* Convert all + chars to space chars */
  		case '+':
  			current += " ";
 			break;

  			/* Convert all %xy hex codes into ASCII chars */
  		case '%':
			if ( i < ch_len+2 ) {
 				char hexstr[2];
 				i++;
 				hexstr[0] = ch[i];
 				i++;
 				hexstr[1] = ch[i];

 				/* Convert the hex to ASCII */
 				current += static_cast<char>( strtol(hexstr, NULL, 16) );
 			}
  			break;

  			/* Make an exact copy of anything else */
  		default:
  			current +=  ch[i];
  			break;
  		}
 	}
	if ( ( ! current.empty() ) && *cur_value ) {
		(*cur_value)->push_back( current);
		current = "";
	}
}


void
request::set_buffered( bool val ){
	output_buffer_.set_buffered(val);
}

void
request::clear_buffer(){
	output_buffer_.reset();
}

bool
request::is_buffered(){
	return output_buffer_.is_buffered();
}

std::string
request::domain(){
	return r_->server->server_hostname;
}


value_list *
request::get_value( const std::string& key ){
	// FIXME -  do something here 
	return 0;

}

unsigned int
request::flush_buffer(){
	return output_buffer_.flush();
}



request::~request(){
	output_buffer_.flush();
}



void
request::dump(){
	ap_set_content_type(r_, "text/html");
	*this << strong()  << PACKAGE << " " << VERSION << end_strong << "\n"
	      << br << "\n"
	      << "Recieved: " <<  env_.size() << "  elements\n" << br 
	      << "<ol>\n";

	for ( env_values::const_iterator it = env_.begin(); it != env_.end(); it++ ) {
		*this << "    <li>" << (*it).first << " - " << (*it).second.size() << " values\n";
		*this << "    <ol>\n";
		for ( env_values::value_type::const_iterator val = (*it).second.begin(); val != (*it).second.end(); val++ ){
			*this << "        <li>" << (*val) << "\n";
		}
		*this << "    </ol>\n";
	}
	*this << "</ol>\n";
}

