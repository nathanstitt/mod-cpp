/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_ifstmt.h"

using namespace mod_cpp::chunks;

ifstmt::ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value ) :
	base( line_number, end ),
	name_( name ),
	value_( value ),
	match_( 0 )
{

}

			
bool
ifstmt::try_match( endif *chunk ) {
	if ( ! match_ ){
		match_ = chunk;
		return true;
	}
	return false;
}

bool
ifstmt::is_valid() const {
	return match_;
}

