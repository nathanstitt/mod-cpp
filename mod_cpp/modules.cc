/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/modules.h"
#include "mod_cpp/values_proxy.h"
#include "mod_cpp/gnu.h"
#include "dlfcn.h"

#include "httpd.h"
#include "http_log.h"

#include <iostream>
#include "mod_cpp/values_proxy.h"
#include "mod_cpp/functions.h"


typedef mod_cpp::values_proxy (*snippet_func)();


const char* 
load_module( const char* name, const char* path_to_so ){

	std::cout << "attempting to load module " << name << " " << path_to_so << std::endl;
	mod_cpp::values_proxy s = mod_cpp::get_snippet( name );

	if ( s ){
		ap_log_error(APLOG_MARK,APLOG_ERR, 0, NULL,"%s is already loaded", name );
		return NULL;
	}

	void *dlhandle = NULL;

	if( (dlhandle = dlopen( path_to_so, RTLD_GLOBAL) ) == NULL ){
		ap_log_error(APLOG_MARK, APLOG_CRIT, 0, NULL,"could not load shared object file: %s", dlerror());
		return "Could not load shared object file";
	}

	snippet_func snippet_factory;

	if( ( snippet_factory = (snippet_func) dlsym(dlhandle, name) ) == NULL){
		ap_log_error(APLOG_MARK,APLOG_CRIT, 0, NULL,"could not fetch symbol: %s", name);
		return "Could not fetch symbol";
	}

	mod_cpp::values_proxy snippet = snippet_factory();

	if( ! snippet ){
		ap_log_error(APLOG_MARK,APLOG_CRIT, 0, NULL,"shared object function %s returned null pointer!", name);
		return "shared object function returned null pointer!";
	}
	mod_cpp::values_proxy snip = mod_cpp::site_root();
	if ( snip ) {
		snip->insert( name, snippet );
	}

	ap_log_error(APLOG_MARK,APLOG_INFO, 0, NULL,"loaded %s", name);

	return NULL;
}
