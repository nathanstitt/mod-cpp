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

namespace mod_cpp {


	class values {
		typedef std::string key_type;
		typedef values value_type;
		typedef gnu::hash_map< key_type, value_type*, str_hash > storage_type;
	public:
		class iterator {
			friend class values;
		private:
			iterator( const storage_type::iterator& it ) : it_( it ) { }
			storage_type::iterator it_;
		public:
			typedef std::forward_iterator_tag iterator_category;
			typedef values::value_type value_type;
			typedef values::key_type  key_type;

			iterator operator++() {
				return iterator( ++it_ );
			}

			iterator operator++(int) {
				iterator tmp(it_);
				++it_;
				return tmp;
			}

			bool operator==( const iterator& it ) const { return it.it_ == it_; }
			bool operator!=( const iterator& it ) const { return it.it_ != it_; }
			const key_type* operator->() const { return &(operator*()); }
			const key_type& operator*() const { return (*it_).first; }

			value_type children(){
				if ( (*it_).second ) {
					return value_type( *(*it_).second );
				} else {
					return value_type();
				}
			}

		};

		class const_iterator {
			friend class values;
		private:
			const_iterator( const storage_type::const_iterator& it ) : it_( it ) { }
			storage_type::const_iterator it_;
		public:
			typedef std::forward_iterator_tag iterator_category;
			typedef values::value_type value_type;
			typedef values::key_type  key_type;

			const_iterator operator++() {
				return const_iterator( ++it_ );
			}

			const_iterator operator++(int) {
				storage_type::const_iterator tmp;
				++it_;
				return const_iterator( tmp );
			}

			bool operator==( const const_iterator& it ) const { return it.it_ == it_; }
			bool operator!=( const const_iterator& it ) const { return it.it_ != it_; }
			const key_type* operator->() const { return &(operator*()); }
			const key_type& operator*() const { return (*it_).first; }

			const value_type children() const {
				if ( (*it_).second ) {
					return value_type( *(*it_).second );
				} else {
					return value_type();
				}
			}

		};

		
		const_iterator value( const std::string& key ) const {
			return const_iterator(  values_.find( key ) );
		}


		iterator value( const std::string& key ) {
			return iterator( values_.find( key ) );
		}


		iterator begin(){
			return iterator( values_.begin() );
		}

		const_iterator begin() const {
			return const_iterator( values_.begin() );
		}

		iterator end(){
			return iterator( values_.end() );
		}

		const_iterator end() const {
			return const_iterator( values_.end() );
		}

		void insert( const std::string &value ) {
			values_.insert( std::pair<key_type, value_type*>( value, 0 ) );
		}

		void insert( const std::string &key, const std::string &value ) {
			value_type *ptr = 0;
			storage_type::iterator it = values_.find( key );
			if ( it != values_.end() ){
				if ( (*it).second ) {
					ptr = (*it).second;
				} else {
					ptr = new value_type;
					ptr->insert( value );
					(*it).second = ptr;
				}
			} else {
				ptr = new value_type;
				ptr->insert( value );
				values_.insert( std::pair<key_type, value_type*>( key,ptr ) );
			}
		}

		virtual ~values(){
			for ( storage_type::iterator it = values_.begin(); it != values_.end(); it++ ){
				delete (*it).second;
				(*it).second=0;
			}
		}
	private:
		
		storage_type values_;
		
	};
}

#endif // _MOD_CPP_VALUES_H_
