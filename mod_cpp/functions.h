/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _FUNCTIONS_H_
#define _FUNCTIONS_H_

#include <string>
#include <time.h>
#include "mod_cpp/html_snippet.h"

extern "C" {
	bool set_tmpl_dir( const char* location );
	bool set_tmpl_cache_minutes( const char* minutes );
	void child_init();
}


namespace mod_cpp {
	extern std::string& tmpl_dir();
	extern time_t tmpl_cache_seconds();
	extern html_snippet::value_type get_html_snippet( const std::string &location );

}

#endif // _FUNCTIONS_H_
