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
	iterator ret_val = this->end();
	if ( this->is_valid() ) {
		value_map::value_type vars = value_map::get_value( stream.values(), name_ );
		if ( vars ) {
			value_map::const_iterator it = vars->find( value_ );
			if ( it != vars->end() ){
				ret_val = this->self();
			} else {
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
