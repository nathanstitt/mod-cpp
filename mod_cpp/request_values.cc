/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "request_values.h"

using namespace mod_cpp;

request_values::request_values( bool is_get ) :
	is_get_( is_get )
{


}


//! is request method get?
bool
request_values::is_get() {
	return is_get_;
}


request_values*
request_values::new_value_type(){
	return new request_values( is_get_ );
}
