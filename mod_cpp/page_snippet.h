/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_PAGE_SNIPPET_H_
#define _MOD_CPP_PAGE_SNIPPET_H_

#include <iostream>
#include <list>
#include "time.h"
#include "boost/shared_ptr.hpp"
#include "mod_cpp/parameter.h"
#include "mod_cpp/request.h"
#include "mod_cpp/value_map.h"

namespace mod_cpp {
	class page_snippet : public value_map {

	public:
		static values_proxy& root();

		virtual bool good();
	
		page_snippet();

		virtual ~page_snippet();

		void virtual output_yourself( request& req, value_map& vals );
		void virtual output_yourself( request& req );
	protected:
		virtual page_snippet* new_value_type();

	};
}

inline
mod_cpp::request &
operator << ( mod_cpp::request& req, mod_cpp::page_snippet& ps ){
 	ps.output_yourself( req  );
 	return req;
}


#endif //  _MOD_CPP_PAGE_SNIPPET_H_
