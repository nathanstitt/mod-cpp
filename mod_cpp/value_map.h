/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_VALUE_MAP_H_
#define _MOD_CPP_VALUE_MAP_H_

#include "mod_cpp/gnu.h"
#include "mod_cpp/value_list.h"

namespace mod_cpp {
	class value_map {

	public:
		typedef value_list value_type;
		typedef std::string key_type;

		typedef gnu::hash_map< key_type, value_type, str_hash >::iterator iterator;
		typedef gnu::hash_map< key_type, value_type, str_hash >::const_iterator const_iterator;

		inline const_iterator begin() const {
			return values_.begin();
		}


		inline const_iterator end() const {
			return values_.end();
		}

		inline void merge( const value_map& vm ) {
			for ( const_iterator it = vm.begin(); it != vm.end(); ++it ){
				iterator found = values_.find( (*it).first );
				if ( values_.end() == found ) {
					values_.insert( std::pair<key_type, value_type>( (*it).first,(*it).second ) );
				} else {
					(*found).second.merge( (*it).second );
				}
			}

		}

		inline iterator begin() {
			return values_.begin();
		}

		inline iterator end() {
			return values_.end();
		}

		inline const_iterator find(const key_type& key ) const {
			return values_.find( key );
		}

		inline iterator find(const key_type& key ) {
			return values_.find( key );
		}

		inline iterator insert( const key_type& key ){
			return values_.insert( std::pair<key_type, value_type>( key,value_type() ) ).first;
		}

		inline value_type& operator[]( const key_type& key ) {
			return values_[ key ];
		}

		inline gnu::hash_map< key_type, value_type, str_hash >::size_type size() const {
			return values_.size();
		}

	private:
		gnu::hash_map< key_type, value_type, str_hash > values_;
	};
}

#endif // _MOD_CPP_VALUE_MAP_H_
