/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/chunks_endif.h"

endif::endif( unsigned int line_number, const iterator& end ) :
	base( line_number,end ),
	valid_( false ),
{
	iterator curpos = self_;
	while ( --curpos !=  end_ ) {
		if ( (*curpos)->try_match( this ) ){
			valid_ = true;
		}
	}
}


endif::iterator
endif::output( request& stream , value_map &vars ){
	return self_++;
}


endif::~endif(){

}
