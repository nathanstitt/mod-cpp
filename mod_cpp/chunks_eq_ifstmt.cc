/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "chunks_eq_ifstmt.h"


using namespace  mod_cpp::chunks;

eq_ifstmt::eq_ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value  ) :
	ifstmt( line_number,  end, name ),
	value_( value )
{

}


eq_ifstmt::iterator
eq_ifstmt::output( request& stream ) {
	request_values &vars = stream.values();

	iterator ret_val = this->self();
	if ( this->is_valid() ) {
		value_map::const_iterator it = vars.find( name_ );

		if ( it != vars.end() ){

			if ( ( ! (*it).second ) || ( (*it).second->find( value_ ) == (*it).second->end() ) ) {
				ret_val = match_->self();
			}
		} else {

			ret_val = match_->self();
		}
	}
	return ++ret_val;
}




std::string
eq_ifstmt::identifier() const{
	std::string ret_val = name_;
	ret_val += " eq ";
	ret_val += value_;
	return ret_val;	
}
