/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_include.h"

#include "mod_cpp/functions.h"

using namespace mod_cpp::chunks;


include::include( unsigned int line_number, const iterator& end, const std::string& name ) :
	base( line_number,end ),
	snippet_( get_html_snippet(name) ),
	name_( name )
{

}


include::iterator
include::output( request& stream  ){
	value_map::value_type vars = value_map::get_value( stream.values(), name_ );

	if ( snippet_ ) {
		html_snippet *snip = dynamic_cast<html_snippet*>( &(*snippet_) );
		if ( snip ){
			if ( stream.inc_recursive_count() < 100 ){
				snip->output_yourself( stream );
			} else {
				stream << "<b> [ infinite recursion encountered... Far Side Calenders fortell the future. ] </b>";
			}
		} else {
			// FIXME WTF?
		}
	} else {
		stream << "<b> [ include file not found ] </b>";
	}
	iterator temp = this->self();
	return  ++temp;
}

bool
include::is_valid() const {
	return snippet_;
}

std::string
include::identifier() const {
	std::string ret_val = "include ";
	ret_val += name_;
	return ret_val;	
}


