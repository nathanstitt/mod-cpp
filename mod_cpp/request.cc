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
#include "mod_cpp/user.h"
#include "mod_cpp/group.h"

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
	*this << "begin new request" << std::endl;




	char *leftovers = 0;

 	std::string key,memory;
 	int len_read=0;
 	ap_setup_client_block(r_, REQUEST_CHUNKED_ERROR);
	
 	if( ( r_->method_number == M_POST ) || ( r_->method_number == M_PUT ) ) {
 		char buf[ENV_READ_LEN];
 		while( (len_read =  ap_get_client_block(r_, buf, sizeof(buf)-1) ) > 0) {
 			buf[len_read]='\0';

 			decode_query_args( buf,memory,key,values_,&leftovers );
 		}
 	} else {
 		if (r_->args)
 			decode_query_args( r_->args, memory,key,values_,&leftovers );
 	}

 	finish_query_args_decode( memory,key,values_,&leftovers );



 	users::user::proxy up( users::user::find( 1 ) );
 	if ( up ){
 		*this << "Found user id 1\n";
 	} else {
 		*this << "Didn't find user id 1\n";
 	}


  	users::group::proxy gp( users::group::find( 3 ) );
  	if ( gp ){
  		*this << "Found group 1\n";

// 		users::group::proxy unp = users::group::create("nappy",up,gp );
// 		if ( unp ){
// 			*this << "Successfully created group\n";
// 		} else {
// 			*this << "Failed to create group\n";
// 		}
  	} else {
  		*this << "Didn't find group id 1\n";
  	}
	value_map::iterator it = values_->find("user");
	if ( it != values_->end() ){

 		users::group::proxy unp = users::group::create( (*it).second->get_single_value()  ,up,gp );
 		if ( unp ){
 			*this << "Successfully created group " << (*it).second->get_single_value() << "\n";
 		} else {
 			*this << "Failed to create group " << (*it).second->get_single_value() << "\n";
 		}
	}
	users::group::dump_tree ( *this );

	*this << " BEGIN ENV DUMP \n";

	this->dump_node( values_ );

	*this << " FINISH ENV DUMP \n";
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

int
request::inc_recursive_count(){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_);
	return ++recursion_count_;
}

value_map::value_type
request::values(){
	return values_;
}

unsigned int
request::flush_buffer(){
	return output_buffer_.flush();
}



request::~request(){
	//this->dump_node( values_ , 1);
	output_buffer_.flush();
}



void
request::dump(){
	ap_set_content_type(r_, "text/html");

	*this << strong()  << PACKAGE << " " << VERSION << end_strong << "\n"
	      << br << "\n"
	      << "Recieved: " <<  values_->size() << "  elements\n" << br 
	      << "<ol>\n";

	for ( value_map::const_iterator it = values_->begin(); it != values_->end(); ++it ) {
 		*this << "    <li>" << (*it).first << " - ";
		if ( (*it).second ) {
			*this << (*it).second->size() << " values</li>\n";
			*this << "        <ul>\n";
			for ( value_map::const_iterator val = (*it).second->begin(); val != (*it).second->end(); ++val ){
				*this << "        <li>" << (*val).first << "</li>\n";
			}
			*this << "        </ul>\n";
		} else {
			*this << "0" << " values\n";
		}
 		*this << "    </ol>\n";
 	}
	*this << "</ol>\n";
}


void
request::dump_node( value_map::value_type node, int depth ){
	int spaces = depth*15;
	
	for ( value_map::iterator it = node->begin(); it != node->end(); it++ ){
		this->width(spaces - (*it).first.length() );
		*this << (*it).first << std::endl;
		if ( (*it).second ) {
			dump_node( (*it).second, 1+depth );
		}

	}
}
