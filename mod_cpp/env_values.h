/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_ENV_VALUES_H_
#define _MOD_CPP_ENV_VALUES_H_

#include "mod_cpp/values.h"


namespace mod_cpp {
	class env_values : public values {

	public:
		env_values( bool is_get = true );

		//! is request method get?
		bool is_get();

		env_values* new_value_type();
	private:
		bool is_get_;

	};

}


#endif // _MOD_CPP_ENV_VALUES_H_
