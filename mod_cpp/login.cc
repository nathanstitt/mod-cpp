/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/login.h"
#include "mod_cpp/html.h"
#include "mod_cpp/user.h"
#include "mod_cpp/cookie.h"
#include "mod_cpp/functions.h"
#include "tmplsql/tmplsql.h"
#include "config.h"

using namespace mod_cpp::users;

static
void
default_output( mod_cpp::request& req ){

	mod_cpp::values_proxy snippet = mod_cpp::get_snippet("login.html");

	if ( snippet ){
		mod_cpp::html_snippet *snip = dynamic_cast<mod_cpp::html_snippet*>( &(*snippet) );
		if ( snip ){
			snip->output_yourself( req );
		}
	}
}

void
login::output_yourself(  mod_cpp::request& req ) {
	value_map::value_type vals = req.values();

	value_map::value_type login = value_map::get_value( vals, "env.login" );
	value_map::value_type pass = value_map::get_value( vals, "env.pass" );


	if ( login && pass ) {


		user::id_t id = 0;
		tmplsql::handle h;
		*h << "select id from users where login = " <<  tmplsql::rdms::quote( login->get_single_value() )
		   << " and password = " << tmplsql::rdms::quote( pass->get_single_value() );

		value_map::value_type company = value_map::get_value( vals, "env.company" );
		if ( company ){
			*h << " and company = "  << tmplsql::rdms::quote( company->get_single_value() );
		}

		tmplsql::recordset<user::id_t,std::string,std::string> rs(h);
		tmplsql::recordset<user::id_t,std::string,std::string>::iterator it = rs.begin();

		if ( rs.end() != it ){
			id = it.get<0>();
		}

		if ( id ) {
			user_proxy u = user::find( id );
			if ( u && login_user( req.raw(), u ) ){
				
				html_snippet::value_type snippet = get_snippet("login_welcome.html");
				if ( snippet ){
					html_snippet *snip = dynamic_cast<html_snippet*>( &(*snippet) );
					if ( snip ){
						snip->output_yourself( req );
					}
				}
			} else {
				value_map::insert_value(vals,"user.badpass");
				value_map::insert_value(vals,"user.attempted.login."+login->get_single_value() );
				if ( company )
					value_map::insert_value(vals,"user.attempted.company."+company->get_single_value() );
				default_output( req );
			}
		} else {
			value_map::insert_value(vals,"user.attempted.login."+login->get_single_value() );
			if ( company )
				value_map::insert_value(vals,"user.attempted.company."+company->get_single_value() );
			value_map::insert_value(vals,"user.badpass");
			default_output( req );
		}

	} else {
		default_output( req );
	}
	req.dump();

}

void
login::register_self(){
	mod_cpp::values_proxy snippet( new login() );

	mod_cpp::values_proxy snip = mod_cpp::site_root();
	if ( snip ) {
		snip->insert( "login", snippet );
	}

}
