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

	request_values &vars = stream.values();

	value_map::const_iterator it = vars.find( name_ );

	if ( it != vars.end() ) {
		if ( (*it).second ){
			value_map::iterator value = (*it).second->begin();
			if ( (*it).second->end() != value ){
				stream << (*value).first;
			} else {
				stream << "<b> [ key had no value associated with it ] </b>";
			}
		} else {
			stream << "<b> [ key had no value associated with it ] </b>";
		}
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

