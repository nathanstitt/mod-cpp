/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/chunks_base.h"
#include <iostream>

using namespace mod_cpp::chunks;


base::base( unsigned int line_number, const iterator& end ) :
	self_( end ),
	end_( end ),
	line_number_( line_number )
{
	
}

unsigned int
base::line_number() const {
	return line_number_;
}

bool
base::set_location( const iterator& self ){
	if ( this == *self ) {
		self_ = self;
		return true;
	}
	return false;
}

base::iterator
base::self(){
	return self_;
}

base::iterator
base::end(){
	return end_;
}

bool
base::try_match( base *chunk ){
	return false;
}

bool
base::is_valid() const {
	return true;
}


base::~base(){

}
