/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "functions.h"
#include <unistd.h>


static std::string tmpl_dir_;


std::string&
mod_cpp::tmpl_dir(){
	return tmpl_dir_;
}


bool
set_tmpl_dir( const char* location ){
	if ( !  access( location,R_OK | X_OK ) ){
		tmpl_dir_ = location;
		return true;
	}  else {
		return false;
	}
}
