/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/html_snippet.h"


html_snippet::html_snippet( const std::string& location ) :
	location_ ( location )
{
	this->refresh();
}

bool
html_snippet::refresh(){
	

}
