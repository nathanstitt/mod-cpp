/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_setvalues.h"


using namespace mod_cpp::chunks;


setvalues::setvalues( unsigned int line_number, const iterator& end, const value_map& vals ) :
	base( line_number,end ),
	values_( vals )
{

}


setvalues::iterator
setvalues::output( request& stream ){



	request_values &vars = stream.values();


	stream << " --- My Vals ---\n";
	for ( value_map::iterator it = values_.begin(); it != values_.end(); ++it ){
		stream << "     " << (*it).first << std::endl;		
	}

	vars.merge( values_ );

	stream << " --- Req Vals ---\n";
	for ( value_map::iterator it = vars.begin(); it != vars.end(); ++it ){
		stream << "     " << (*it).first << std::endl;		
	}

	//	values_.merge( vals );
	return self_++;
}


setvalues::~setvalues(){

}
