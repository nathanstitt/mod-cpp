/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/page_snippet.h"


#ifndef _SHOWITEMS_H_
#define _SHOWITEMS__

class showitems : public mod_cpp::page_snippet {
public:
	virtual void output_yourself( mod_cpp::request& req );
};



#endif // _SHOWITEMS_H
