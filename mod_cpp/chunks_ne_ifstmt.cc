/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "chunks_ne_ifstmt.h"

using namespace  mod_cpp::chunks;



ne_ifstmt::ne_ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value  ) :
	ifstmt( line_number,  end, name ),
	value_(value)
{

}

ne_ifstmt::iterator
ne_ifstmt::output( request& stream ){

	request_values &vars = stream.values();
	value_map::const_iterator it = vars.find( name_ );
	iterator ret_val = this->self();
	if ( this->is_valid() ) {
		if ( it != vars.end() ){
			if ( ( ! (*it).second ) || ( (*it).second->find( value_ ) != (*it).second->end() ) ) {
				ret_val = match_->self();
			}
		} else {
			ret_val = match_->self();
		}
	}
	return ++ret_val;

}



std::string
ne_ifstmt::identifier() const {
	std::string ret_val = name_;
	ret_val += " eq ";
	ret_val += value_;
	return ret_val;	
}
