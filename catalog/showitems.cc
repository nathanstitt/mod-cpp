/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "showitems.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "tmplsql/tmplsql.h"

#include "config.h"

using namespace mod_cpp;



void
showitems::output_yourself(  mod_cpp::request& req ) {

	value_map::value_type id = value_map::get_value( req.values(), "env.id" );

	tmplsql::handle h;
	*h << "select id,name,short_desc,price from items where category = ";
	if ( id ) {
		*h << tmplsql::rdms::quote( id->get_single_value() );
	} else {
		*h << 1;
	}
	
	tmplsql::recordset<int,std::string,std::string,std::string> rs(h);

	for ( tmplsql::recordset<int,std::string,std::string,std::string>::iterator name=rs.begin(); name != rs.end(); ++name ){
		req << "<a href=\"/catalog/viewitem?id=" << name.get<0>() << "\">" << name.get<1>() << "</a><br>\n";
	}

}

