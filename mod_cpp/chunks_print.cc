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
print::output( request& stream  ){

	request_values vars = stream.values();

	value_map::const_iterator it = vars.find( name_ );

	if ( it != vars.end() ){
		stream <<  (*it).first;
	}

	stream << "OUTPUT PRINT " << name_ << " ";
	return self_++;
}


print::~print(){

}
