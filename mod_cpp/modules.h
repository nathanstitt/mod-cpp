/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_MODULES_H_
#define _MOD_CPP_MODULES_H_


#include "mod_cpp/page_snippet.h"

extern "C" {
	extern const char* load_module( const char* name, const char* path_to_so );
}


extern mod_cpp::page_snippet* get_snippet( const std::string& name );

#endif // _MOD_CPP_MODULES_H_
