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

		inline void push_back( const value_type& value ){
			values_.push_back( value );
		}

		inline bool empty() {
			return values_.empty();
		}

		inline std::list<value_type>::size_type size() const {
			return values_.size();
		}

	private:
		std::list<value_type> values_;
	};
}


#endif // _MOD_CPP_VALUE_LIST_H_
