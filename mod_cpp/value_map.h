/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_VALUE_MAP_H_
#define _MOD_CPP_VALUE_MAP_H_

#include "mod_cpp/gnu.h"
#include <string>
#include "omnithread.h"

#include "mod_cpp/values_proxy.h"
#include <boost/thread/recursive_mutex.hpp>


namespace mod_cpp {

	class value_map {
	public:
		typedef std::string key_type;
		typedef values_proxy value_type;
		typedef value_map self;
		typedef gnu::hash_map< key_type, value_type, str_hash > storage_type;
 		typedef storage_type::iterator iterator;
		typedef storage_type::const_iterator const_iterator;
		typedef storage_type::size_type size_type;


		virtual const_iterator find( const std::string& key ) const;
		virtual iterator find( const std::string& key );

		size_type size() const;
		bool empty() const;

		std::string get_element_num( unsigned int index );
		std::string get_single_value();
		void set_single_value( const std::string& value );

		iterator begin();
		const_iterator begin() const;

		iterator end();
		const_iterator end() const;
		
		void merge( const value_type &vm );

		void erase( const key_type &key );
		void erase( const iterator &it );

		void clear();

		iterator insert( const key_type &value );
		iterator insert( const const_iterator &val );
		iterator insert( const std::string &key, const value_type &proxy );
		iterator insert( const std::string &key, const std::string &value );

		static value_type get_value( const value_type &value, const std::string &name, const std::string &prepend = "");
		static std::string get_string_value( const value_type& value, const std::string &name, const std::string& prepend="");
		static value_type insert_value( value_type value, const std::string &name, const std::string &prepend = "" );

		value_map();
		value_map( const self& vm );
		virtual ~value_map();
	protected:
		virtual self* create_child();
	private:
		storage_type values_;
		mutable boost::recursive_mutex mutex_;
	};



}

#endif // _MOD_CPP_VALUE_MAP_H_
