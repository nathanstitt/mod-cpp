/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_VALUES_H_
#define _MOD_CPP_VALUES_H_

#include "mod_cpp/gnu.h"
#include <string>

namespace mod_cpp {

	class values {
		typedef gnu::hash_map< key_type, value_type*, str_hash > storage_type;
	public:
		struct iterator {
			typedef std::forward_iterator_tag iterator_category;
			typedef std::string value_type;

			iterator operator++() {
				++it_;
				return *this;
			}

			iterator operator++(int) { 
				    iterator tmp = *this;
				    ++it_;
				    return tmp;
			}

			iterator operator--() { 
				++it_;
				return *this;
			}

			iterator operator--(int) { 
				iterator tmp = *this;
				--it;
				return tmp;
			}

			bool operator==( const iterator& it ) const { return it.it_ == it_; }
			bool operator!=( const iterator& it ) const { return it.it_ != it_; }
			value_type* operator->() const { return &(operator*()); }
			value_type& operator*() const { return (*it_).first; }

			values* children(){
				if ( (*it_).second ) {
					return *(*it_).second;
				} else {
					return 0;
				}
			}
		private:
			iterator( const storage_type::iterator& it ) : it_( it ) { }
			storage_type::iterator it_;
		};
		
		typedef values value_type;
		typedef std::string key_type;

		iterator value( const std::string& key ) const {
			return iterator( values_.find( key ) );
		}

		iterator begin();

		iterator end();

		insert( const std::string &value ) {
			inline iterator insert( const key_type& key ){
				return insert( value,0 );
			}
		}

		insert( const std::string &key, const std::string &value ) {
			return values_.insert( std::pair<key_type, value_type>( key,value_type() ) ).first;
		}

		
	private:
		
		storage_type values_;
		
	};
}

#endif // _MOD_CPP_VALUES_H_
