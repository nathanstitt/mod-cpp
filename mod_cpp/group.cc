/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/group.h"
#include <boost/weak_ptr.hpp>
#include <tmplsql/tmplsql.h>

using namespace mod_cpp::users;

typedef gnu::hash_map< group::id_t,boost::weak_ptr<group> > active_hash_t;
static active_hash_t active_hash;
static boost::recursive_mutex active_mutex_;

static group::proxy
active_list_retrieve( group::id_t id ){
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	group::proxy ret_val;
	active_hash_t::iterator it = active_hash.find( id );
	if ( active_hash.end() != it ) {
		group::proxy up( (*it).second );
		ret_val = up;
	}
	return ret_val;
}

static void
active_list_rm( const group::proxy &grp ){
	if ( grp && grp.unique() ){
		boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
		active_hash.erase( grp->id() );
	}
}

static group::proxy
active_list_add( group *grp ) {
	group::proxy ret_val;
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( grp->id() );
	if ( active_hash.end() == it ) {
		group::proxy gp(grp);
		ret_val = gp;
		active_hash.insert( std::pair< group::id_t, boost::weak_ptr<group> >( grp->id(), boost::weak_ptr<group>(gp) ) );
	} else {
		group::proxy gp( (*it).second );
		ret_val = gp;
	}
	return ret_val;
}




static utils::tree< group::id_t > group_tree;
typedef gnu::hash_map< group::id_t,utils::tree<group::id_t>* > tree_loc_t;
static tree_loc_t group_tree_loc;
static boost::recursive_mutex tree_lookup_mutex_;


group::proxy
group::find( group::id_t id ) {
	group::proxy ret_val( active_list_retrieve( id ) );

	if ( ! ret_val ){
		boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
		tree_loc_t::iterator it = group_tree_loc.find( id );

		if ( group_tree_loc.end() != it ){
			group *grp = new group( id,(*it).second );
			if ( grp->valid() ){
				group::proxy tmp( grp );
				ret_val = tmp;
			} else {
				delete grp;
			}
		}
	}
	return ret_val;
}



group::group( group::id_t id, utils::tree<group::id_t>* location ) :
	id_( 0 ),
	location_( location )
{
	this->initialize( id );

	if ( id_ ){
		me_ = active_list_add(this);
		if ( me_.get() != this ) {

		}
	}
}


group::id_t
group::id(){
	return id_;
}

bool
group::valid(){
	return id_;
}

std::string
group::name(){
	return name_;
}
			
user::proxy
group::admin(){
	return user::find( admin_id_ );
}

void
group::initialize( group::id_t id ){
	tmplsql::handle h;
	*h << "select name,admin from groups where id = " << id;

	tmplsql::recordset<std::string,group::id_t> rs(h);

	tmplsql::recordset<std::string,group::id_t>::iterator it = rs.begin();

	if ( rs.end() != it ){
		id_ = id;
		name_ = it.get<0>();
		admin_id_ = it.get<1>();
	}
}

group::~group(){
	active_list_rm(me_);
}
