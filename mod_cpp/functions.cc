/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "functions.h"
#include <unistd.h>


static std::string tmpl_dir_;
static boost::posix_time::time_duration tmpl_cache_time_;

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
		tmpl_cache_time_ = boost::posix_time::minutes( boost::lexical_cast<long>(minutes) );
	}
	catch( boost::bad_lexical_cast &) {
		ret_val = false;
	}
	return ret_val;
}

const boost::posix_time::time_duration&
mod_cpp::tmpl_cache_time(){
	return tmpl_cache_time_;
}
