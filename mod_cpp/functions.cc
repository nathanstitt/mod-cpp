/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "functions.h"
#include <unistd.h>
#include "config.h"
#include <boost/lexical_cast.hpp>
#include <boost/tokenizer.hpp>
#include <iostream>
#include "tmplsql/rdms.h"

#include "mod_cpp/permission.h"
#include "mod_cpp/user_groups.h"
#include "mod_cpp/group.h"

static std::string tmpl_dir_;
static time_t tmpl_cache_time_ = 0;
static bool initialized = false;
static std::string sql_username_;
static std::string sql_database_;

static bool cache_enabled_ = true;

static mod_cpp::values_proxy snippet_root;

std::string&
mod_cpp::tmpl_dir(){
	return tmpl_dir_;
}


bool
set_tmpl_dir( const char* location ){
	std::cout << "Set tmpl dir\n";
	if ( !  access( location,R_OK | X_OK ) ){
		tmpl_dir_ = location;
		std::cout << "Set tmpl dir\n";
		snippet_root.set( new mod_cpp::html_snippet( location ) );
		std::cout << "Set tmpl dir\n";
		return true;
	}  else {
		return false;
	}

}



bool
set_tmpl_cache_minutes( const char* minutes ) {
	bool ret_val = true;
	try {
		tmpl_cache_time_ = boost::lexical_cast<time_t>(minutes) * 60;
	}
	catch( boost::bad_lexical_cast &) {
		ret_val = false;
	}
	return ret_val;
}




void
set_sql_username( const char* username ){
	sql_username_=username;
}

void set_sql_database( const char* database ){
	sql_database_=database;
} 

void
child_init(){
	if ( ! initialized ){
		std::cout << "Initialization" << std::endl;

		tmplsql::rdms::connection_string cs;
		cs.dbname = mod_cpp::get_sql_database();
		cs.login = mod_cpp::get_sql_username();
		tmplsql::rdms::initialize(  cs,5 );
		
		initialized = true;

		mod_cpp::users::read_group_tree();
		mod_cpp::users::initialize_user_groups();

		mod_cpp::users::read_perm_tree();
		mod_cpp::users::initialize_group_perms();
	}
};

void
disable_caching( bool value ){
	cache_enabled_ = value;
}

void
cleanup_mess(){
	std::cerr << "Cleaning Up\n";
	mod_cpp::users::reap_groups();
	std::cerr << "Finis!\n";
}

time_t
mod_cpp::tmpl_cache_seconds(){
	return tmpl_cache_time_;
}


mod_cpp::html_snippet*
mod_cpp::site_root(){
	value_map *vm = &(*snippet_root);
	if ( vm ) {
		mod_cpp::html_snippet *snip = dynamic_cast<mod_cpp::html_snippet*>( &(*vm) );
		if ( snip ){
			return snip;
		} else {
			return 0;
		}
	} else {
		return 0;
	}
}

mod_cpp::values_proxy
mod_cpp::get_snippet( const std::string& name ){

	values_proxy snip = snippet_root;

	boost::escaped_list_separator<char> sep( '\\',  '/', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > tok( name, sep );
	bool success = true;

       	boost::tokenizer< boost::escaped_list_separator<char> >::iterator file = tok.begin();
	for( ; tok.end() != file; ++file ){
		page_snippet::iterator it = snip->find( *file );
		if (  snip->end() != it ){
			snip = (*it).second;
		} else {
			success = false;
			break;
		}
	}

	if ( success ) {
		return snip;
	} else {
		return values_proxy();
	}
}






std::string
mod_cpp::get_sql_username(){
	return sql_username_;
}

std::string
mod_cpp::get_sql_database(){
	return sql_database_;
}


bool
mod_cpp::cache_enabled(){
	return cache_enabled_;
}
