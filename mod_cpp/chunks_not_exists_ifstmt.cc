/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "chunks_not_exists_ifstmt.h"

using namespace mod_cpp::chunks;



not_exists_ifstmt::not_exists_ifstmt( unsigned int line_number, const iterator& end, const std::string& name  ) :
	ifstmt( line_number,  end, name )
{

}

not_exists_ifstmt::iterator
not_exists_ifstmt::output( request& stream ){
	iterator ret_val = this->end();
	if ( this->is_valid() && value_map::get_value( stream.values(), name_ )  ) {
		ret_val = match_->self();
	} else {
		ret_val = this->self();
	}
	return ++ret_val;
}



std::string
not_exists_ifstmt::identifier() const {
	return name_ + " not_exists ";
}
