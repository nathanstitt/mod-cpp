/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_PARSE_HTML_SNIPPET_H_
#define _MOD_CPP_PARSE_HTML_SNIPPET_H_

#include <fstream>
#include "mod_cpp/chunks_base.h"

namespace mod_cpp {
	
	extern bool parse_html_snippet( std::ifstream& file, mod_cpp::chunks::base::storage_type &chunks );






}

#endif // _MOD_CPP_PARSE_HTML_SNIPPET_H_
