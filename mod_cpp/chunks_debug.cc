/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_debug.h"
#include "mod_cpp/functions.h"

using namespace mod_cpp::chunks;


debug::debug( unsigned int line_number, const iterator& end ) :
	base( line_number,end )
{

}


debug::iterator
debug::output( request& stream  ){
	stream << "<p>\n";
	stream << "-------------------------------------\n";
	stream << "<br>Begin dump of values\n";
	stream << "<p>\n";
	stream.dump();
	stream << "<p>\n";
	stream << "End dump of values\n";
	stream << "<br>-------------------------------------\n";
	stream << "<br>Begin dump of cached files\n";
	stream << "<p>\n";
	stream.dump_node( mod_cpp::site_root() );
	stream << "<p>\n";
	stream << "End dump of files\n";
	stream << "<br>-------------------------------------\n";

	iterator temp = this->self();
	return  ++temp;
}


std::string
debug::identifier() const {
	return "debug";	
}


