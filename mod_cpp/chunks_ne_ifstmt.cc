/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "chunks_ne_ifstmt.h"

using namespace  mod_cpp::chunks;



ne_ifstmt::ne_ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value  ) :
	ifstmt( line_number,  end, name, value )
{

}

ne_ifstmt::iterator
ne_ifstmt::output( request& stream , value_map &vars ){

// 	values::const_iterator it = vars.find( name_ );

// 	if ( it != vars.end() ){
// 		if ( ! (*it).second->find( value_ ) ) {
// 			return self_++;
// 		}
// 	} else {
// 		values vals = stream.get_value( name_ );
// 		if ( vals && vals->size() && ( ! vals->has_value( value_ ) ) ) {
// 			return self_++;
// 		}
// 	}
	return ++(match_->self());

}

