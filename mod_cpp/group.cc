/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/group.h"
#include "mod_cpp/user.h"
#include "mod_cpp/user_groups.h"
#include "mod_cpp/functions.h"

#include <tmplsql/tmplsql.h>
#include <boost/lexical_cast.hpp>

using namespace mod_cpp::users;

typedef utils::tree< group::id_t > tree_type;
typedef gnu::hash_map< group::id_t,group_proxy > active_hash_t;
static active_hash_t active_hash;
static boost::recursive_mutex active_mutex_;

static group_proxy
active_list_retrieve( group::id_t id ){
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( id );
	if ( active_hash.end() != it ) {
		return  (*it).second;
	} else {
		return group_proxy();
	}
}

static void
active_list_add( group_proxy grp ) {
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( grp->id() );
	if ( active_hash.end() == it ) {
		active_hash.insert( std::pair< group::id_t, group_proxy >( grp->id(),grp ) );
	}
}


static tree_type group_tree;
typedef gnu::hash_map< group::id_t,tree_type* > tree_loc_t;
static tree_loc_t group_tree_loc;
static boost::recursive_mutex tree_lookup_mutex_;

void
::mod_cpp::users::read_group_tree(){
	boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
	group_tree.clear();
	group_tree_loc.clear();
	tmplsql::handle h;
	*h << "select group_id,parent from group_tree";
	tmplsql::recordset<group::id_t,group::id_t> rs(h);
	bool inserted = true;
	while ( inserted ) {
		inserted = false;
		for ( tmplsql::recordset<group::id_t,group::id_t>::iterator gid = rs.begin(); rs.end() != gid; ++gid ){
			if (  gid.get<0>() ==  gid.get<1>() && ! group_tree.num_children() ) {
				tree_loc_t::iterator p_tloc = group_tree_loc.find( gid.get<0>() );
				if ( p_tloc == group_tree_loc.end() ) {
					group_tree_loc.insert( std::pair<group::id_t,utils::tree<group::id_t>* >(gid.get<0>(), &group_tree ) );
					std::cout << "Inserted Root: " << gid.get<0>() << "\n";
					inserted = true;
				}
			}
			tree_loc_t::iterator tloc = group_tree_loc.find( gid.get<0>() );
			if ( group_tree_loc.end() == tloc ){
				tree_loc_t::iterator p_tloc = group_tree_loc.find( gid.get<1>() );
				if ( group_tree_loc.end() != p_tloc ){
					utils::tree<group::id_t>* child=(*p_tloc).second->add_child( gid.get<0>() );
					group_tree_loc.insert( std::pair<group::id_t,utils::tree<group::id_t>* >(gid.get<0>(), child) );
					std::cout << "Inserted: " << gid.get<0>() << " -> " << gid.get<1>() << "\n";
					inserted = true;
				}
			}
		}
	}
}

void
::mod_cpp::users::reap_groups(){
	boost::recursive_mutex::scoped_lock scoped_lock2( active_mutex_ );
	active_hash.clear();
}


void
group::dump_tree( mod_cpp::request &r, utils::tree<group::id_t>* tr, int depth ){
	int spaces = depth*15;
	if ( !tr ){
		tr = &group_tree;
	}
	for ( tree_type::iterator it = tr->begin(); it != tr->end(); it++ ){
		r.width( spaces );
		r << (*it).first << std::endl;
		if ( (*it).second ) {
			dump_tree( r , (*it).second, 1+depth );
		}
	}
}


group_proxy
group::find( group::id_t id ) {
	group_proxy ret_val( active_list_retrieve( id ) );
	if ( ! ret_val ){
		boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
		tree_loc_t::iterator it = group_tree_loc.find( id );
		if ( group_tree_loc.end() != it ){
			group *grp = new group( id,(*it).second );
			if ( grp->valid() ){
				ret_val.reset( grp );
				active_list_add( ret_val );
			} else {
				delete grp;
			}
		}
	}
	return ret_val;
}

group_proxy
group::create( std::string name,user_proxy admin, group_proxy parent ){
       	if ( ! admin || ! parent ) {
		return group_proxy();
	}

	tmplsql::handle h;
	h->begin_trans();
	*h << "insert into groups ( name,admin ) values ( " << tmplsql::rdms::quote( name ) 
	   << ", " << admin->id() << " )";

	id_t new_id = 0;
	tree_type* location = 0;
	std::string strid = h->insert( "groups_id_seq" );
	if ( ! strid.empty() ) {
		try { 
			 new_id = boost::lexical_cast<id_t>( strid );
		}
		catch ( boost::bad_lexical_cast ) {
			new_id = 0;
			h->abort_trans();
		}
		if ( new_id ){
			boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
			tree_loc_t::iterator tloc = group_tree_loc.find( parent->id() );
			if ( tloc != group_tree_loc.end() ) {
				location = (*tloc).second->add_child( new_id );

				if ( location ){
					*h << "insert into group_tree ( group_id, parent ) values ( " << new_id << "," << parent->id() << ")";
					h->exec();
				}

				group_tree_loc.insert( std::pair<group::id_t,utils::tree<group::id_t>* >( new_id, location ) );
			}
		}
	} else {
		h->abort_trans();
	}

	if ( new_id && location && h->in_trans() && ! h->trans_error() &&  h->commit_trans() ){
		group *g = new group( new_id, location );
		group_proxy ret_val( g );
		active_list_add( ret_val );
		return  ret_val;
	} else {
		return group_proxy();
	}
}



/////////////////// BEGIN GROUP METHODS ///////////////////////////////////

group::group( group::id_t id, tree_type* location ) :
	id_( 0 ),
	admin_id_(0),
	location_( location ),
	modified_ ( false )
{
	this->initialize( id );
}


group::id_t
group::id() const {
	return id_;
}

bool
group::valid() const{
	return id_;
}

std::string
group::name() const {
	return name_;
}

bool
group::rename( const std::string& name ) {
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	modified_ = true;
	name_ = name;
	if ( cache_enabled() ){
		this->sync();
	}
	return true;
}

user_proxy
group::admin() const{
	return user::find( admin_id_ );
}

bool
group::set_admin( const user_proxy &admin ){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	modified_ = true;
	admin_id_ = admin->id();
	if ( cache_enabled() ){
		this->sync();
	}
	return true;
}

group_proxy
group::parent(){
	boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
	if ( location_ ){
		tree_type* parent = location_->parent();
		if ( parent ){
			return group::find( parent->value() );
		} else {
			return group_proxy();
		}
	} else {
		return group_proxy();
	}
}

bool
group::set_parent( group_proxy parent ){
	if ( this->valid() && location_ && parent && parent->location_ ){
		tmplsql::handle h;
		h->begin_trans();
		*h << "update group_tree set parent = " <<  parent->location_->value() << " where group_id = " << id_;
		if ( h->exec() && location_->reparent( parent->location_ ) ) {
			h->commit_trans();
			return true;
		} else {
			return false;
		}
	} else {
		return false;
	}
}


std::list< user_proxy >
group::users(){
	return users::users_in_group( this->find( id_ ) );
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

void
group::sync(){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	if ( this->valid() && modified_ ){
		tmplsql::handle h;
		*h << "update groups set name=" << tmplsql::rdms::quote( name_ ) << ",admin=" << admin_id_ << " where id = " << id_;
		h->exec();
	}
}

group::~group(){
	this->sync();
}

