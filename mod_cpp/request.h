/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_REQUEST_H_
#define _MOD_CPP_REQUEST_H_



#include "mod_cpp/output_buffer.h"
#include "mod_cpp/gnu.h"
#include "mod_cpp/env_values.h"

#include "mod_cpp/apache_interface.h"

namespace mod_cpp {
	class parameter;

	class request : public std::ostream {
		
	public:
		friend int ::mod_cpp_call_handler( request_rec *r );

		env_values& enviroment();

		//! dump request detail in ( hopefully ) nicely formatted html
		void dump();

		//! returns number of bytes written to client, -1 on failure
		unsigned int flush_buffer();

		void clear_buffer();

		void set_buffered( bool val );

		bool is_buffered();

		value_list* get_value( const std::string& key );

		std::string domain();
	private:
		request(  request_rec *r );

		~request();

		env_values env_;

		output_buffer output_buffer_;

		request_rec *r_;

		bool truncated_;

		void decode(  char *ch, value_list **value, std::string& current );

	};
}

#endif // _MOD_CPP_REQUEST_H_
