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

#include "shared_ptr.h"
#include "parameter.h"

namespace mod_cpp {
	class page_snippet;
}

std::ostream & operator << ( std::ostream& out_stream, mod_cpp::page_snippet& ps );

namespace mod_cpp {
	class page_snippet {
	public:
		typedef shared_ptr<page_snippet> ptr;
		friend ::std::ostream & ::operator << ( ::std::ostream& out_stream,  ::mod_cpp::page_snippet& ps );

		bool add_snippet( const ptr& snippet,const std::list<parameter>& p );

		//		virtual std::string get_argument();

		page_snippet();

		virtual ~page_snippet();
	protected:
		void virtual output_yourself( std::ostream& out_stream );
	private:
		struct children {
			shared_ptr<page_snippet> child;
			std::list<parameter> parameters;
		};
		
		std::list<children> children_;

		std::string argument_;
	};

}



#endif //  _MOD_CPP_PAGE_SNIPPET_H_
