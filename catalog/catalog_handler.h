/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/page_snippet.h"


#ifndef _CATALOG_HANDLER_H_
#define _CATALOG_HANDLER__

class catalog_handler : public mod_cpp::page_snippet {
public:
	virtual void output_yourself( mod_cpp::request& req );
};


extern "C" {
	extern mod_cpp::values_proxy catalog();
}


#endif // _CATALOG_HANDLER_H_
