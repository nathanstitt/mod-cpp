/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "catalog_handler.h"
#include "categories.h"
#include "showitems.h"
#include "breadcrumbs.h"
#include "textcrumbs.h"

#include "mod_cpp/value_map.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "mod_cpp/permission.h"

#include "tmplsql/tmplsql.h"

#include "config.h"

using namespace mod_cpp;

mod_cpp::values_proxy
catalog(){
	catalog_handler *parent = new catalog_handler();

	values_proxy a( new categories );
	parent->insert( "categories",a );

	values_proxy b( new showitems );
	parent->insert( "showitems",b );

	values_proxy c( new breadcrumbs );
	parent->insert( "breadcrumbs",c );

	values_proxy d( new textcrumbs );
	parent->insert( "textcrumbs",d );

	return mod_cpp::values_proxy( parent );
}


void
catalog_handler::output_yourself(  mod_cpp::request& req ) {


	html_snippet::value_type snippet = get_snippet("catalog.html");
	if ( snippet ){
		html_snippet *snip = dynamic_cast<html_snippet*>( &(*snippet) );
		if ( snip ){
			snip->output_yourself( req );
		}
	} else {
		req << "Failed to location template file catalog.html\n";
	}

	users::permission::dump_tree( req );

}

