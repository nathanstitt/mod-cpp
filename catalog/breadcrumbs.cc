/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "breadcrumbs.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "tmplsql/tmplsql.h"
#include "tmplsql/lexical_cast.h"
#include "config.h"

using namespace mod_cpp;

struct outs {
	int id;
	std::string name;
};

void
breadcrumbs::output_yourself(  mod_cpp::request& req ) {

	std::list<outs> vals;

	value_map::value_type id = value_map::get_value( req.values(), "env.id" );
	tmplsql::handle h;
	int parent = 0;
	if ( id ){
		parent = tmplsql::lexical_cast<int>( id->get_single_value() );
	}
	std::cout << "parent " << parent << std::endl;
	while ( parent ) {
		*h << "select id,name from item_categories where parent = " << parent;
		std::cout << h->current_statement() << std::endl;
		tmplsql::recordset<int,std::string> rs(h);
		tmplsql::recordset<int,std::string>::iterator it = rs.begin();
		if ( ( it != rs.end() ) && ( it.get<0>() != parent ) ){
			parent = it.get<0>();
			outs o;
			o.id = parent;
			o.name = it.get<1>();
			vals.push_back( o );
		} else {
			parent=0;
		}
	}


	for ( std::list<outs>::reverse_iterator ri = vals.rbegin(); ri != vals.rend(); ++ri ){
		req << "<a href=\"/catalog?id=" << (*ri).id << "\">" << (*ri).name << "</a> ";
	}

}

