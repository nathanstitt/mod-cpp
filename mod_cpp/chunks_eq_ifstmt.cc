/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "chunks_eq_ifstmt.h"

using namespace  mod_cpp::chunks;



eq_ifstmt::eq_ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value  ) :
	ifstmt( line_number,  end, name, value )
{

}


eq_ifstmt::iterator
eq_ifstmt::output( request& stream , value_map &vars ){

	value_map::const_iterator it = vars.find( name_ );

	if ( it != vars.end() ){
		if ( (*it).second && (*it).second->find( value_ ) != (*it).second->end() ) {
			return self_++;
		}
	} else {
		value_map vals = stream.get_value( name_ );
// 		if ( (*values).second && (*it).second->find( value_ ) != (*it).second->end() ) {

// 		}
// 		if ( vals && vals->size() && ( ! vals->has_value( value_ ) ) ) {
// 			return self_++;
// 		}
	}
	return ++(match_->self());

}
