/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/site.h"

typedef gnu::hash_map< std::string, site*, str_hash > site_hash_type;

static site_hash_type sites_hash;

using namespace mod_cpp;

site*
site::instance( const request& req ){
	site_hash_type::iterator it = sites_hash.find( req.domain() );

	if ( sites_hash_.end() == it ){ // check in database to see if it was just set up

	}

	return *it;
}


boost::shared_ptr<html_snippet>
site::get_page( const std::string& name ){
	//typedef gnu::hash_map< std::string, boost::shared_ptr<html_snippet>, str_hash > hash_type;
	//hash_type page_hash_;

	boost::shared_ptr<html_snippet> ret_val( 0 );

	page_hash_type::iterator it =  page_hash_.find(name);
	if ( page_hash_.end() == it ){

		// attempt to load page from disk

		html_snippet *snip = new html_snippet( name ); // FIXME need to append complete path to name first

		if ( snip->good() ){
			ret_val = snip;
		} else {
			delete snip;
		}

	} else if ( (*it).second->age() > this->numeric_option("cache_time") ) {
		if ( (*it)->refresh() ){
			ret_val = (*it).second;
		}
	}

	return (*it).second;
}

