;/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_PARAMETER_H_
#define _MOD_CPP_PARAMETER_H_

#include <list>

#include <iterator>


namespace mod_cpp {
	class parameter {

	public:
		typedef std::list<std::string>::const_iterator iterator;

		parameter( const std::string& name );


		bool operator!=(const parameter &p) const;

		bool operator== (const parameter &p) const;

		std::string name() const;

		iterator begin() const;

		iterator end() const;

		int num_vals() const;

		void add_value( const std::string& value );
	private:
		std::list<std::string> vals_;

		std::string name_;
	};
}

#endif // _MOD_CPP_PARAMETER_H_
