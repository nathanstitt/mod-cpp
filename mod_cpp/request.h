/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_REQUEST_H_
#define _MOD_CPP_REQUEST_H_



#include "output_buffer.h"
#include "hash_map.h"

#include "apache_interface.h"

namespace mod_cpp {
	class parameter;

	class request : public std::ostream {
		

		typedef gnu::hash_map< std::string, parameter*, str_hash > hash_type;
	public:
		friend int ::mod_cpp_call_handler(request_rec *r);
		typedef hash_type::const_iterator iterator;

		iterator begin() const;
		iterator end() const;

		//! dump the values in ( hopefully ) nicely formatted html
		void dump();

		//! is request method post?
		bool is_post();

		//! is request method get?
		bool is_get();

		//! returns number of bytes written to client, -1 on failure
		unsigned int flush_buffer();

		void clear_buffer();

		void set_buffered( bool val );

		bool is_buffered();

		parameter* operator[]( const std::string& name );


	private:
		request(  request_rec *r );

		~request();

		hash_type request_;

		output_buffer output_buffer_;

		request_rec *r_;

		parameter* search(const std::string& key);

		bool truncated_;

		void decode(  char *ch, parameter *par, std::string& current );

		bool is_post_;
	};
}

#endif // _MOD_CPP_REQUEST_H_
