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

	value_map::value_type idv = value_map::get_value( req.values(), "env.id" );
	tmplsql::handle h;
	int id = 0;
	if ( idv ) {
		id = tmplsql::lexical_cast<int>( idv->get_single_value() );
	}

	while ( id ) {
		*h << "select id,parent,name from item_categories where id = " << id;

		tmplsql::recordset<int,int,std::string> rs(h);
		tmplsql::recordset<int,int,std::string>::iterator it = rs.begin();
		if ( ( it != rs.end() ) && ( it.get<1>() != id ) ){
			id = it.get<1>();
			outs o;
			o.id = it.get<0>();
			o.name = it.get<2>();
			vals.push_back( o );
		} else {
			id=0;
		}
	}

	unsigned int i = 0;
	for ( std::list<outs>::reverse_iterator ri = vals.rbegin(); ri != vals.rend(); ++ri ){
		if ( ++i == vals.size() ){
			req << "<strong>" << (*ri).name << "</strong>";
		} else {
			req << "<a href=\"/catalog?id=" << (*ri).id << "\">" << (*ri).name << "</a> --> ";
		}
	}

}

