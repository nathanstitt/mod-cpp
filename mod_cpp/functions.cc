/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "functions.h"
#include <unistd.h>
#include "config.h"
#include <boost/lexical_cast.hpp>
#include <iostream>

static std::string tmpl_dir_;
static time_t tmpl_cache_time_ = 0;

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



bool
set_tmpl_cache_minutes( const char* minutes ) {
	bool ret_val = true;
	try {
		tmpl_cache_time_ = boost::lexical_cast<time_t>(minutes) * 60;
	}
	catch( boost::bad_lexical_cast &) {
		ret_val = false;
	}
	return ret_val;
}

time_t
mod_cpp::tmpl_cache_seconds(){
	return tmpl_cache_time_;
}
