/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "categories.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "tmplsql/tmplsql.h"

#include "config.h"

using namespace mod_cpp;



void
categories::output_yourself(  mod_cpp::request& req ) {

	value_map::value_type id = value_map::get_value( req.values(), "env.id" );

	tmplsql::handle h;
	*h << "select id,name from item_categories where parent = ";
	if ( id ) {
		*h << tmplsql::rdms::quote( id->get_single_value() );
	} else {
		*h << 1;
	}
	*h << "and id != parent order by sort_order";
	
	tmplsql::recordset<std::string,std::string> rs(h);

	for ( tmplsql::recordset<std::string,std::string>::iterator name=rs.begin(); name != rs.end(); ++name ){

		req << "<tr  class=\"nav\" onMouseOver=\"this.className='navhilite';\" onMouseOut=\"this.className='nav';\" "
		    << "onClick=\"self.location='/catalog?id=" <<  name.get<0>() << "'\">"
		    << "    <td width=\"5\"><img src=\"/images/1by.png\" width=\"1\" height=\"1\"></td>\n"
		    << "    <td>" << name.get<1>() << "</td>\n"
		    << "</tr>";

	}

}

