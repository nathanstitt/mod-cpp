/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/modules.h"

#include "mod_cpp/hash_map.h"
#include "dlfcn.h"

#include "httpd.h"
#include "http_log.h"

#include "omnithread.h"
#include <iostream>



typedef mod_cpp::page_snippet* (*snippet_func)();

static omni_mutex modules_mutex;

struct eqstr {
	bool operator()(const char* s1, const char* s2) const {
		return strcmp(s1, s2) == 0;
	}
};

static gnu::hash_map<const char*,mod_cpp::page_snippet*,gnu::hash<const char*>,eqstr > modules_hash;

const char* 
load_module( const char* name, const char* path_to_so ){

	omni_mutex_lock l( modules_mutex );

	std::cerr << name << ":" << modules_hash.count(name) << "\n";
	if ( modules_hash.count(name) ){
		ap_log_error(APLOG_MARK, APLOG_CRIT, 0, NULL,"%s is already loaded", name);
		return "attempted to load module twice";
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

	mod_cpp::page_snippet *snippet = snippet_factory();
	if( ! snippet ){
		ap_log_error(APLOG_MARK,APLOG_CRIT, 0, NULL,"shared object function %s returned null pointer!", name);
		return "shared object function returned null pointer!";
	}

	modules_hash.insert( std::pair<const char*,mod_cpp::page_snippet* >(strndup(name,25),snippet ) );

	ap_log_error(APLOG_MARK,APLOG_INFO, 0, NULL,"loaded %s", name);

	return NULL;
}


mod_cpp::page_snippet*
get_snippet( const std::string& name ){
	mod_cpp::page_snippet *ret_val = 0;
	gnu::hash_map<const char*,mod_cpp::page_snippet*,gnu::hash<const char*>,eqstr >::iterator it = modules_hash.find( name.c_str() );

	if ( modules_hash.end() != it ){
		ret_val = (*it).second;
	}

	return ret_val;
}
