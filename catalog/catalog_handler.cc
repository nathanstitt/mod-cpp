/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "catalog_handler.h"
#include "categories.h"
#include "mod_cpp/value_map.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "tmplsql/tmplsql.h"
#include "config.h"

using namespace mod_cpp;

mod_cpp::values_proxy
catalog(){
	std::cout << "catalog handler" << std::endl;
	catalog_handler *c = new catalog_handler();
	values_proxy cats( new categories );
	c->insert( "categories",cats );
	return mod_cpp::values_proxy(c);

}


void
catalog_handler::output_yourself(  mod_cpp::request& req ) {

	value_map::value_type id = value_map::get_value( req.values(), "env.id" );

	tmplsql::handle h;
	*h << "select id,name from item_categories where ";
	if ( id ) {
		*h << "parent = " << tmplsql::rdms::quote( id->get_single_value() );
	} else {
		*h << "id = parent";
	}
	*h << " order by sort_order";
	
	tmplsql::recordset<std::string,std::string> rs(h);

	for ( tmplsql::recordset<std::string,std::string>::iterator name=rs.begin(); name != rs.end(); ++name ){
		value_map::insert_value( req.values(),"catalog.category.id."+name.get<0>() );
		value_map::insert_value( req.values(),"catalog.category.name."+name.get<1>() );
	}


	html_snippet::value_type snippet = get_snippet("catalog.html");
	if ( snippet ){
		html_snippet *snip = dynamic_cast<html_snippet*>( &(*snippet) );
		if ( snip ){
			snip->output_yourself( req );
		}
	} else {
		req << "Failed to location template file catalog.html\n";
	}
}

