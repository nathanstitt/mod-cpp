/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_VALUES_H_
#define _MOD_CPP_VALUES_H_

#include "mod_cpp/gnu.h"
#include "mod_cpp/values_proxy.h"
#include <string>
#include "omnithread.h"

namespace mod_cpp {

	class values {
	public:
		typedef std::string key_type;
		typedef values_proxy value_type;
		typedef gnu::hash_map< key_type, value_type, str_hash > storage_type;
 		typedef storage_type::iterator iterator;
		typedef storage_type::const_iterator const_iterator;
		typedef storage_type::size_type size_type;

		static value_type root();

		const_iterator find( const std::string& key ) const;

		iterator find( const std::string& key );

		size_type size() const;
		bool empty() const;

		iterator begin();
		const_iterator begin() const;

		iterator end();
		const_iterator end() const;
		
		iterator insert( const std::string &value );
		iterator insert( const std::string &key, const value_type &proxy );
		iterator insert( const std::string &key, const std::string &value );
		values();
		values( const values& );

		virtual ~values();
	protected:
		virtual values* new_value_type();
	private:
		
		storage_type values_;
		mutable omni_mutex mutex_;
	};

}

#endif // _MOD_CPP_VALUES_H_
