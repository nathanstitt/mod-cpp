/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_HTML_SNIPPET_H_
#define _MOD_CPP_PAGE_SNIPPET_H_

#include "page_snippet.h"

namespace mod_cpp {
	class html_snippet : public page_snippet {
	public:
		html_snippet( const std::string location );

		bool good();

		bool refresh();

		inline snippet_args &args() {
			return args_;
		}
	private:

		std::string location_;
		snippet_args args_;
	};
}

#endif _MOD_CPP_HTML_SNIPPET_H_

		

