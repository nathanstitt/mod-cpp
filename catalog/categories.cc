/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "categories.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "mod_cpp/permission.h"

#include "tmplsql/tmplsql.h"

#include "config.h"

using namespace mod_cpp;

static const users::permission::id_t show_hide = 4;

void
categories::output_yourself(  mod_cpp::request& req ) {

	value_map::value_type id = value_map::get_value( req.values(), "env.id" );

	tmplsql::handle h;
	*h << "select id,name,(select permission_id from item_cat_perms where category_id = item_categories.id ) from item_categories where parent = ";
	if ( id ) {
		*h << tmplsql::rdms::quote( id->get_single_value() );
	} else {
		*h << 1;
	}
	*h << "and id != parent order by sort_order,name";
	
	tmplsql::recordset<std::string,std::string,users::permission::id_t> rs(h);

	for ( tmplsql::recordset<std::string,std::string,users::permission::id_t>::iterator name=rs.begin(); name != rs.end(); ++name ){

		users::permission_proxy p = users::permission::find( name.get<2>() );

		if ( p  && p->has( req.user() ) ){
			req << "<tr  class=\"nav\" onMouseOver=\"this.className='navhilite';\" onMouseOut=\"this.className='nav';\" "
			    << "onClick=\"self.location='/catalog?id=" <<  name.get<0>() << "'\">"
			    << "    <td width=\"5\"><img src=\"/images/1by.png\" width=\"1\" height=\"1\"></td>\n"
			    << "    <td>" << name.get<1>() << "</td>\n"
			    << "</tr>";
		}
		     
	}

}

