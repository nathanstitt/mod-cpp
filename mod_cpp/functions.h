/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _FUNCTIONS_H_
#define _FUNCTIONS_H_

#include <string>

extern "C" {
	bool set_tmpl_dir( const char* location );
}


namespace mod_cpp {
	extern std::string& tmpl_dir();
}

#endif // _FUNCTIONS_H_
