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
#include "mod_cpp/user.h"
#include "mod_cpp/request_values.h"
#include "mod_cpp/apache_interface.h"
#include "mod_cpp/cookie.h"
#include <boost/thread/recursive_mutex.hpp>

namespace mod_cpp {
	class parameter;

	class request : public std::ostream {
		
	public:
		friend int ::mod_cpp_call_handler( request_rec *r );
		request_rec * raw() const;

		value_map::value_type values() const;

		//! dump request detail in ( hopefully ) nicely formatted html
		void dump() const ;

		//! returns number of bytes written to client, -1 on failure
		unsigned int flush_buffer();
		void clear_buffer();
		users::user_proxy user() const;
		void set_buffered( bool val );
		bool is_buffered() const;
		void dump_node( value_map::value_type node, int depth = 0 ) const;
		int inc_recursive_count();
		std::string domain() const;
	private:
		request(  request_rec *r );
		value_map::value_type values_;
		users::user_proxy user_;
		~request();

		

		output_buffer output_buffer_;

		request_rec *r_;

		bool truncated_;
		mutable boost::recursive_mutex mutex_;
		gnu::hash_map<int,int,gnu::hash<int> > numeric_vals_;
		int recursion_count_;

	};
}

#endif // _MOD_CPP_REQUEST_H_
