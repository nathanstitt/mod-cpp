/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "env_values.h"

using namespace mod_cpp;

env_values::env_values( bool is_get ) :
	is_get_( is_get )
{


}


//! is request method get?
bool
env_values::is_get() {
	return is_get_;
}


env_values*
env_values::new_value_type(){
	return new env_values( is_get_ );
}
