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
#include "mod_cpp/tree.h"
#include <boost/weak_ptr.hpp>
#include <iostream>
using namespace mod_cpp::users;


static utils::tree<userid_t> user_tree;

typedef gnu::hash_map<userid_t,utils::tree<userid_t>* > user_loc_t;
static user_loc_t user_tree_loc;

typedef gnu::hash_map<userid_t,boost::weak_ptr<user> > active_hash_t;
static active_hash_t active_hash;

static boost::recursive_mutex lookup_mutex_;
static boost::recursive_mutex active_mutex_;

static user_proxy
active_list_add( user * usr ) {
	user_proxy ret_val;
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( usr->id() );
	if ( active_hash.end() == it ) {
		user_proxy up(usr);
		ret_val = up;
		active_hash.insert( std::pair< userid_t, boost::weak_ptr<user> >( usr->id(), boost::weak_ptr<user>(up) ) );
	} else {
		user_proxy up( (*it).second );
		ret_val = up;
	}
	return ret_val;
}


static void
active_list_rm( const user_proxy &usr ){
	if ( usr && usr.unique() ){
		boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
		active_hash.erase( usr->id() );
	}
}

static user_proxy 
active_list_retrieve( userid_t id ){
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	user_proxy ret_val;
	active_hash_t::iterator it = active_hash.find( id );
	if ( active_hash.end() != it ) {
		user_proxy up( (*it).second );
		ret_val = up;
	}
	return ret_val;
}


user_proxy
user::find( userid_t id ) {
	boost::recursive_mutex::scoped_lock scoped_lock( lookup_mutex_ );

	user_proxy ret_val( active_list_retrieve( id ) );

	if ( ! ret_val ){
		user_loc_t::iterator it = user_tree_loc.find( id );
		if ( it != user_tree_loc.end() ) {
			user *usr = new user( id, (*it).second );
			if ( usr->valid() ){
				user_proxy tmp( usr );
				ret_val = tmp;
			} else {
				delete usr;
			}
		}
	}
	return ret_val;
}



user::user( userid_t id,utils::tree<userid_t> *location ) : 
	id_( id ),
	location_(location)
{
	me_ = active_list_add(this);
	if ( me_.get() != this ) {
		// FIXME - figure out what the hell to do in this situation
	}
	this->initialize();
}


user::operator bool() const{
	return id_;
}

bool
user::valid() const {
	return id_;
}


void
user::initialize(){


}


userid_t
user::id(){
	return id_;
}

time_t
user::last_login() const {
	return last_login_;
}


time_t
user::created_on() const {
	return created_on_;
}


std::string
user::login() const {
	return login_;
}

void
user::set_password( const std::string &password ){

}

bool
user::is_admin(){
	return admin_;
}

bool
user::disabled() const {
	return disabled_;
}

// std::list< permissions::value_type >
// user::permissions_granted(){
// 	return std::list< permissions::value_type >();
// }




// bool
// user::has_perm( permissions::value_type ){

// 	return true;
// }


user::~user(){
	active_list_rm(me_);
}
