/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/gnu.h"
#include "mod_cpp/user_groups.h"

#include <tmplsql/tmplsql.h>


using namespace mod_cpp::users;

typedef gnu::hash_multimap<user::id_t, group::id_t>  user_map_t;
typedef gnu::hash_multimap<group::id_t, user::id_t>  group_map_t;

static user_map_t user_map;
static group_map_t group_map;

static boost::recursive_mutex group_mutex_;
static boost::recursive_mutex  user_mutex_;


void
::mod_cpp::users::initialize_user_groups(){
	boost::recursive_mutex::scoped_lock uscoped_lock( user_mutex_ );
	boost::recursive_mutex::scoped_lock gscoped_lock( group_mutex_ );
	group_map.clear();
	user_map.clear();

	tmplsql::handle h;
	*h << "select user_id,group_id from user_group_map";
	tmplsql::recordset< user::id_t,group::id_t > rs(h);

	for ( tmplsql::recordset< user::id_t,group::id_t>::iterator it = rs.begin(); rs.end() != it; ++it ){
		std::cout << "Mapped user " <<  it.get<0>() << " to group " << it.get<1>() << std::endl;
		group_map.insert( std::pair<group::id_t,user::id_t>( it.get<1>(),it.get<0>() ) );
		user_map.insert( std::pair<user::id_t,group::id_t>( it.get<0>(),it.get<1>() ) );
	}
}


std::list< mod_cpp::users::user_proxy >
mod_cpp::users::users_in_group( const mod_cpp::users::group_proxy& g ){
	std::list<user_proxy> ret_val;
	if ( g ){
		boost::recursive_mutex::scoped_lock gscoped_lock( group_mutex_ );
		std::pair< group_map_t::const_iterator, group_map_t::const_iterator > usrs = group_map.equal_range( g->id() );

		for ( group_map_t::const_iterator it = usrs.first; it != usrs.second; ++it) {
			user_proxy u = user::find( (*it).second );
			if ( u ){
				ret_val.push_back(u);
			}
		}
	}
	return ret_val;
}


std::list< mod_cpp::users::group_proxy >
mod_cpp::users::groups_user_belongs( const user_proxy& u ) {
	std::list<group_proxy> ret_val;
	if ( u ){
		boost::recursive_mutex::scoped_lock gscoped_lock( user_mutex_ );
		std::pair< user_map_t::const_iterator, user_map_t::const_iterator > grps = user_map.equal_range( u->id() );
		for ( user_map_t::const_iterator it = grps.first; it != grps.second; ++it) {
			group_proxy g = group::find( (*it).second );
			if ( g ){
				ret_val.push_back(g);
			}
		}
	}
	return ret_val;
}


bool
mod_cpp::users::add_user_to_group( const user_proxy& u , const group_proxy &g ){
	if ( u && g){
		tmplsql::handle h;
		*h << "insert into user_group_map ( user_id,group_id ) values ( " 
		   << u->id() << "," << g->id() << ")";
		std::cout << "insert into user_group_map ( user_id,group_id ) values ( " 
		   << u->id() << "," << g->id() << ")";
		if ( h->exec() ){
			h.release();
			boost::recursive_mutex::scoped_lock uscoped_lock( user_mutex_ );
			boost::recursive_mutex::scoped_lock gscoped_lock( group_mutex_ );

			group_map.insert( std::pair<group::id_t,user::id_t>( g->id(), u->id() ) );
			user_map.insert( std::pair<user::id_t,group::id_t>( u->id(), g->id() ) );

			return true;
		} else {
			return false;
		}

	} else {
		return false;
	}
}
