/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_print.h"


using namespace mod_cpp::chunks;


print::print( unsigned int line_number, const iterator& end, const std::string& name ) :
	base( line_number,end ),
	name_( name )
{

}


print::iterator
print::output( request& stream, value_map &vars ){
	value_map::const_iterator it = vars.find( name_ );

	if ( it != vars.end() ){
		if ( (*it).second.size() ){
			stream << (* (*it).second.begin() );
		}
	} else {
		value_list *vals = stream.get_value( name_ );
		if ( vals && vals->size() ){
			stream << *(vals->begin() );
		}
	}
	return self_++;
}


print::~print(){

}
