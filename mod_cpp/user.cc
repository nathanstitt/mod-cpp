/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "mod_cpp/user.h"
#include <tmplsql/tmplsql.h>
#include "mod_cpp/user_groups.h"
#include <iostream>
#include <boost/lexical_cast.hpp>
#include "mod_cpp/functions.h"

using namespace mod_cpp::users;

typedef gnu::hash_map<user::id_t,user_proxy > active_hash_t;
static active_hash_t active_hash;

static boost::recursive_mutex lookup_mutex_;
static boost::recursive_mutex active_mutex_;

void
active_list_add( user_proxy usr ) {
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( usr->id() );
	if ( active_hash.end() == it ) {
		active_hash.insert( std::pair< user::id_t, user_proxy >( usr->id(),  usr  ) );
	}
}

static user_proxy 
active_list_retrieve( user::id_t id ){
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( id );
	if ( active_hash.end() != it ) {
		return  (*it).second;
	} else {
		return 	user_proxy();
	}
}

//////////////////// BEGIN USER CLASS METHODS /////////////////////

user::user( user::id_t id ) :
	id_(0)
{
	this->initialize( id );
}


user_proxy
user::find( user::id_t id ) {
	user_proxy u( active_list_retrieve( id ) );
	if ( ! u ){
 		user *usr = new user( id );
 		if ( usr->valid() ){
			user_proxy ret_val( usr );
			active_list_add( ret_val );
			return ret_val;
			
 		} else {
 			delete usr;
			return user_proxy();
 		}
	} else {
		return u;
	}
}

user_proxy
user::create( std::string login,std::string password, group_proxy &group ){
	if (  login.empty() || ! group  ) {
		return user_proxy();
	}
	user_proxy ret_val;
	tmplsql::handle h;
	h->begin_trans();
	*h << "insert into users ( login,password ) values ( " 
	   << tmplsql::rdms::quote( login )   <<  ","
	   << tmplsql::rdms::quote( password ) << ")";

	id_t new_id = 0;

	
	std::string strid = h->insert( "users_id_seq" );

	if ( ! strid.empty() ) {
		try {
			new_id = boost::lexical_cast<id_t>( strid );
		}
		catch ( boost::bad_lexical_cast ) {
			new_id = 0;
			h->abort_trans();
		}

		if ( new_id && h->in_trans() && ! h->trans_error() && h->commit_trans() ){
			h.release();
			user * u = new user( new_id );
			if ( u->valid() ) {
				user_proxy usr( u );
				add_user_to_group( usr,group );
				active_list_add( usr );
				ret_val = usr;
			}
		}
	} else {
		h->abort_trans();
	}
	return ret_val;
}

user::operator bool() const{
	return id_;
}

bool
user::valid() const {
	return id_;
}



void
user::initialize( user::id_t id ){
	tmplsql::handle h;
	std::cout << "Handle status is: " << h->ping() << std::endl;

	*h << "select disabled,login,password," 
	   << tmplsql::rdms::epoch_date("last_pageview") << "," 
	   << tmplsql::rdms::epoch_date("created_on")
	   << " from users where id = " << id;

	tmplsql::recordset<bool,std::string,std::string,time_t,time_t> rs(h);

	tmplsql::recordset<bool,std::string,std::string,time_t,time_t>::iterator it = rs.begin();

	if ( rs.end() != it ){
		id_ = id;
		disabled_ = it.get<0>();
		login_ = it.get<1>();
		password_ = it.get<2>();
		last_pageview_=it.get<3>();
		created_on_ = it.get<4>();
	}
}


user::id_t
user::id(){
	return id_;
}

time_t
user::last_pageview() const {
	return last_pageview_;
}


time_t
user::created_on() const {
	return created_on_;
}


std::string
user::login() const {
	return login_;
}

bool
user::set_login( const std::string& login ){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	login_ = login;
	modified_ = true;
	if ( cache_enabled() ){
		this->sync();
	}
	return true;
}

bool
user::set_password( const std::string &password ){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	password_ = password;
	modified_ = true;
	if ( cache_enabled() ){
		this->sync();
	}
	return true;
}

bool
user::is_admin(){
	return admin_;
}

bool
user::disabled() const {
	return disabled_;
}

std::list< group_proxy >
user::groups() const {
	return users::groups_user_belongs( this->find( id_ ) );
}


void
user::sync(){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	if ( this->valid() && modified_ ){
		tmplsql::handle h;
		*h << "update users set login=" << tmplsql::rdms::quote( login_ ) << ",password=" << password_ << " where id = " << id_;
		h->exec();
	}
}


void
user::populate_vars_tree( value_map::value_type &vars ){
	value_map::iterator u = vars->insert( "user" );
	if ( u != vars->end() ){
		(*u).second->insert( "login",login_ );
	}

}

user::~user(){
	this->sync();
}
