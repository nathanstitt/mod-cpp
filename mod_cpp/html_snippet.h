/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_HTML_SNIPPET_H_
#define _MOD_CPP_HTML_SNIPPET_H_

#include "mod_cpp/page_snippet.h"
#include "mod_cpp/snippet_args.h"



namespace mod_cpp {

	class page_snippet;

	class html_snippet : public page_snippet {
	public:
		html_snippet( const std::string location );

		time_t age(); // seconds old the object is

		bool good();

		bool refresh();

		snippet_args &args();
	private:
		time_t creation_;
		std::string location_;
		snippet_args args_;
	};
}

#endif // _MOD_CPP_HTML_SNIPPET_H_

		

