/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "categories.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "config.h"

using namespace mod_cpp;



void
categories::output_yourself(  mod_cpp::request& req ) {
	std::cout << " categories outputing\n";
	req << "fee fie foe fum\n";
}

