/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _FUNCTIONS_H_
#define _FUNCTIONS_H_

#include <string>
#include "boost/date_time/posix_time/posix_time.hpp"

extern "C" {
	bool set_tmpl_dir( const char* location );
	bool set_tmpl_cache_minutes( const char* minutes );
}


namespace mod_cpp {
	extern std::string& tmpl_dir();
	extern const boost::posix_time::time_duration& tmpl_cache_time();
}

#endif // _FUNCTIONS_H_
