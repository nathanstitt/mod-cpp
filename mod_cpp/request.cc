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

#define ENV_READ_LEN 1024

using namespace mod_cpp;



request::iterator
request::begin() const {
	return request_.begin();
}

request::iterator
request::end() const {
	return request_.end();
}

request::request( request_rec *r ) :
	// seems silly/dangerous to to do this, as output_buffer 
	// isn't defined yet, but is needed to keep gcc 3.x happy
	std::ostream( &output_buffer_ ),
	output_buffer_( r ),
	r_(r)
	//	,user_cookie_( user_cookie::instance() )
{

	//	not sure where this should be set
	//	ap_set_content_type( r_ , "text/html" );

	this->rdbuf( &output_buffer_ );

	std::string cur_env;

	parameter *par=0;

	int len_read=0;

	ap_setup_client_block(r_, REQUEST_CHUNKED_ERROR);

	if( ( r_->method_number == M_POST ) || ( r_->method_number == M_PUT ) ) {
		is_post_ = true;
		char buf[ENV_READ_LEN];
		while( (len_read =  ap_get_client_block(r_, buf, sizeof(buf)-1) ) > 0) {
			buf[len_read]='\0';
			this->decode( buf,par,cur_env );
		}
	} else {
		if (r_->args)
			this->decode( r_->args,par,cur_env );
	}
}



void
request::decode( char *ch, parameter *par, std::string& current ){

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
 				par = this->search(current);
 				if ( ! par ) {
 					par = new parameter( current );
 					request_[current] = par;
 				}
  				current = "";
 			}
 			break;

  			/* have we reached the end of the value, and are switching to a new name? */
  		case '&':
  			if ( ( ! current.empty() ) && par) {
 				par->add_value( current );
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
 	if ( ( ! current.empty() ) && par){
 		par->add_value( current );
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

unsigned int
request::flush_buffer(){
	return output_buffer_.flush();
}



request::~request(){
	output_buffer_.flush();

	for ( hash_type::const_iterator it = request_.begin(); 
	      it != request_.end(); it++ ) {
		delete (*it).second;
	}
}

bool
request::is_post(){
	return  is_post_;
}

bool
request::is_get(){
	return  ! is_post_;
}

parameter*
request::search(const std::string& key){
	parameter *ret_val = 0;
	hash_type::const_iterator it = request_.find(key);
	if ( it != request_.end() ){
		ret_val = (*it).second;
	}
	return ret_val;
}

void
request::dump(){
	ap_set_content_type(r_, "text/html");
	*this << DOCTYPE_HTML_4_0S << "<html><title>\n" 
	      << PACKAGE << " " << VERSION << " information page\n"
	      << "</title>\n"
	      << "<body bgcolor=\"white\">\n"
	      << "<h3>" << PACKAGE << " " << VERSION << " information page</h3>\n"
	      << "<p>\n"
	      << "Recieved: " <<  request_.size() << "  elements\n"
	      << "<ol>\n";

	for ( hash_type::const_iterator it = request_.begin(); 
	      it != request_.end(); it++ ) {
		*this << "    <li>" << (*it).first << " - " << (*it).second->num_vals() << " values\n";
		*this << "    <ol>\n";
		for ( parameter::iterator val = (*it).second->begin(); val != (*it).second->end(); val++ ){
			*this << "        <li>" << (*val) << "\n";
		}
		*this << "    </ol>\n";
	}
	*this << "</ol>\n"
	      << "</body></html>\n";
}

parameter*
request::operator[](const std::string& name ){
	return this->search( name );
}
