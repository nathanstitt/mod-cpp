/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_VALUES_PROXY_H_
#define _MOD_CPP_VALUES_PROXY_H_

#include <boost/thread/recursive_mutex.hpp>
#include "mod_cpp/exceptions.h"

namespace mod_cpp {
	class value_map;

	class values_proxy {

	public:
		

		values_proxy();
		values_proxy( const values_proxy &vp );
		explicit values_proxy( value_map *val );
		values_proxy& operator=( const values_proxy& vp );
		void set( value_map *val );
		value_map& operator*() const throw(bad_dref);
		value_map* operator->() const throw(bad_dref);
		bool valid() const;
		virtual void zero_count();
		virtual ~values_proxy();
		operator bool() const;	
	private:
		value_map *ptr_;
		mutable boost::recursive_mutex *mutex_;
		unsigned int *count_;
	};
}

#endif // _MOD_CPP_VALUES_PROXY_H_
