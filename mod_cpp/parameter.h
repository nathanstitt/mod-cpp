/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Alliance Medical. Created by Nathan Stitt
 */

#ifndef _MOD_CPP_PARAMETER_H_
#define _MOD_CPP_PARAMETER_H_

#include <list>

#include <iterator>


namespace mod_cpp {
	class parameter {
		friend class request;
	public:
		typedef std::list<std::string>::const_iterator iterator;
		std::string name() const;

		iterator begin() const;

		iterator end() const;

		int num_vals() const;
	private:
		parameter( const std::string& name );
		void add_value( const std::string& value );
		std::list<std::string> vals_;
		std::string name_;
	};
}

#endif // _MOD_CPP_PARAMETER_H_
