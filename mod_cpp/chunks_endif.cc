/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/chunks_endif.h"
#include <iostream>

using namespace mod_cpp::chunks;

endif::endif( unsigned int line_number, const iterator& end ) :
	base( line_number,end ),
	valid_( false )
{
	iterator curpos = this->self();
	while ( --curpos !=  this->end() ) {
		if ( (*curpos)->try_match( this ) ){
			valid_ = true;
			break;
		}
	}
}

endif::iterator
endif::output( request& stream ){
	iterator tmp = this->self();
	return ++tmp;
}

bool
endif::is_valid() const {
	return valid_;
}

std::string
endif::identifier() const {
	return "endif";
}
