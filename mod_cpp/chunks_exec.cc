/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_exec.h"

#include "mod_cpp/modules.h"

using namespace mod_cpp::chunks;


exec::exec( unsigned int line_number, const iterator& end, const std::string& name,const value_map &vars ) :
	base( line_number,end ),
	snippet_( get_snippet( name.c_str() ) ),
	vars_( vars )
{

}


exec::iterator
exec::output( request& stream, value_map &vars ){

	return ++self_;

}


