/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/html_snippet.h"
#include "mod_cpp/functions.h"
#include <fstream>

using namespace mod_cpp;

html_snippet::html_snippet( const std::string location ) : 
	location_ (  tmpl_dir() + "/" + location )
{
	this->refresh();
}

bool
html_snippet::refresh(){
	


	//	std::ifstream file( location_ );

	//	if (/
	creation_= time(0);
	return true;
}

time_t
html_snippet::age(){
	return time(0) - creation_ ;
}


snippet_args&
html_snippet::args() {
	return args_;
}
