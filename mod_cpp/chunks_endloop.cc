/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/chunks_endloop.h"
#include <iostream>

using namespace mod_cpp::chunks;

endloop::endloop( unsigned int line_number, const iterator& end ) :
	base( line_number,end ),
	match_( 0 )
{
	iterator curpos = this->self();
	while ( --curpos !=  this->end() ) {
		if ( (*curpos)->try_match( this ) ){
			match_ = *curpos;
			break;
		}
	}
}

endloop::iterator
endloop::output( request& stream ){
	if ( match_ ) {
		return match_->self();
	} else {
		iterator it = this->self();
		return ++it;
	}
}

bool
endloop::is_valid() const {
	return match_;
}

std::string
endloop::identifier() const {
	return "endloop";
}
