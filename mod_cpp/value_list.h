/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_VALUE_LIST_H_
#define _MOD_CPP_VALUE_LIST_H_

#include <list>

namespace mod_cpp {
	class value_list {

	public:
		typedef std::string key_type;
		typedef std::string value_type;

		typedef std::list<value_type>::const_iterator const_iterator;
		typedef std::list<value_type>::iterator iterator;



		inline const_iterator begin() const {
			return values_.begin();
		}


		inline const_iterator end() const {
			return values_.end();
		}

		inline iterator begin() {
			return values_.begin();
		}

		inline iterator end() {
			return values_.end();
		}

		inline bool has_value( const std::string& value ) const {
			bool ret_val = false;
			for ( const_iterator val = values_.begin(); val != values_.end(); ++val ){
				if ( value == *val ) {
					ret_val = true;
				}
			}
			return ret_val;
		}

		inline void push_back( const value_type& value ){
			values_.push_back( value );
		}

		inline void insert_keyed_value( const key_type& key, const value_type& value ){
			values_.push_front( value );
			keys_.insert(  std::pair<key_type, const_iterator>( key,values_.begin()  ) );
		}

		inline const_iterator get_keyed_value( const key_type& key ) const {
			gnu::hash_map< key_type, const_iterator, str_hash >::const_iterator it = keys_.find( key );
			if ( it == keys_.end() ){
				return values_.end();
			} else {
				return (*it).second;
			}
		}

		inline bool empty() {
			return values_.empty();
		}

		
		inline void merge( const value_list& vl ) {
			for ( const_iterator it = vl.begin(); it != vl.end(); ++it ){
				bool found = false;
				for ( const_iterator val = values_.begin(); val != values_.end(); ++val ){
					if ( *it == *val ) {
						found = true;
					}
				}
				if ( ! found ){
					values_.push_back( *it );	
				}
			}
		}

		inline std::list<value_type>::size_type size() const {
			return values_.size();
		}

	private:
		std::list<value_type> values_;
		gnu::hash_map< key_type, const_iterator, str_hash > keys_;
	};
}


#endif // _MOD_CPP_VALUE_LIST_H_
