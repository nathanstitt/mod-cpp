/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_REQUEST_VALUES_H_
#define _MOD_CPP_REQUEST_VALUES_H_

#include "mod_cpp/value_map.h"


namespace mod_cpp {
	class request_values : public value_map {

	public:
		request_values( bool is_get = true );

		//! is request method get?
		bool is_get();

		request_values* new_value_type();
	private:
		bool is_get_;

	};

}


#endif // _MOD_CPP_REQUEST_VALUES_H_
