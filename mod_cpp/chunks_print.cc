/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_print.h"
#include "mod_cpp/value_map.h"
#include "boost/lexical_cast.hpp"
using namespace mod_cpp::chunks;


print::print( unsigned int line_number, const iterator& end, const std::string& name ) :
	base( line_number,end ),
	name_( name )
{

}


print::iterator
print::output( request& stream  ){
	value_map::value_type vars = value_map::get_value( stream.values(), name_ );
	if ( vars ) {
		stream << vars->get_single_value();
	} else {
		stream << "<b> [ key not found ] </b>";
	}
	iterator temp = this->self();
	return  ++temp;
}



std::string
print::identifier() const {
	std::string ret_val = "print ";
	ret_val += name_;
	return ret_val;	
}


