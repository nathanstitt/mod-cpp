/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/page_cache.h"
#include "mod_cpp/hash_map.h"
#include "mod_cpp/modules.h"

typedef gnu::hash_map< std::string, boost::shared_ptr<html_snippet>, str_hash > hash_type;

gnu::hash_map< unsigned int, hash_type, str_hash > sites_hash;

static hash_type site_cache_;


boost::shared_ptr<page_snippet>
get_snippet( const std::string& name ) {


	hash_type::iterator it = site_cache_.find( name );

	if ( site_cache_

	// check if in site specific cache

	// check if in master cache

	// check if can be loaded from site specific location

	// check if can be loaded from master location

	// check for module 'name'

}



boost::shared_ptr<html_snippet>
site_cache( const std::string& name ){
	
}
