/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/permission.h"
#include "mod_cpp/user.h"
#include "mod_cpp/user_groups.h"
#include "mod_cpp/functions.h"

#include <tmplsql/tmplsql.h>
#include <boost/lexical_cast.hpp>

using namespace mod_cpp::users;

typedef utils::tree< permission::id_t > tree_type;
typedef gnu::hash_map< permission::id_t,permission_proxy > active_hash_t;
static active_hash_t active_hash;
static boost::recursive_mutex active_mutex_;

static permission_proxy
active_list_retrieve( permission::id_t id ){
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( id );
	if ( active_hash.end() != it ) {
		return  (*it).second;
	} else {
		return permission_proxy();
	}
}

static void
active_list_add( permission_proxy grp ) {
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( grp->id() );
	if ( active_hash.end() == it ) {
		active_hash.insert( std::pair< permission::id_t, permission_proxy >( grp->id(),grp ) );
	}
}

static tree_type permission_tree;
typedef gnu::hash_map< permission::id_t,tree_type* > tree_loc_t;
static tree_loc_t permission_tree_loc;
static boost::recursive_mutex tree_lookup_mutex_;

void
mod_cpp::users::read_perm_tree(){
	boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
	permission_tree.clear();
	permission_tree_loc.clear();
	tmplsql::handle h;
	*h << "select permission_id,parent from permission_tree";
	tmplsql::recordset<permission::id_t,permission::id_t> rs(h);
	bool inserted = true;
	while ( inserted ) {
		inserted = false;
		for ( tmplsql::recordset<permission::id_t,permission::id_t>::iterator gid = rs.begin(); rs.end() != gid; ++gid ){
			if (  gid.get<0>() ==  gid.get<1>() && ! permission_tree.num_children() ) {
				tree_loc_t::iterator p_tloc = permission_tree_loc.find( gid.get<0>() );
				if ( p_tloc == permission_tree_loc.end() ) {
					permission_tree_loc.insert( tree_loc_t::value_type(gid.get<0>(), &permission_tree ) );
					permission_tree.set_value( gid.get<0>() );
					inserted = true;
				}
			}
			tree_loc_t::iterator tloc = permission_tree_loc.find( gid.get<0>() );
			if ( permission_tree_loc.end() == tloc ){
				tree_loc_t::iterator p_tloc = permission_tree_loc.find( gid.get<1>() );
				if ( permission_tree_loc.end() != p_tloc ){
					utils::tree<permission::id_t>* child=(*p_tloc).second->add_child( gid.get<0>() );
					permission_tree_loc.insert( std::pair<permission::id_t,utils::tree<permission::id_t>* >(gid.get<0>(), child) );
					inserted = true;
				}
			}
		}
	}
}


void
::mod_cpp::users::reap_perms(){
	boost::recursive_mutex::scoped_lock scoped_lock2( active_mutex_ );
	active_hash.clear();
}



void
permission::dump_tree( mod_cpp::request &r, utils::tree<permission::id_t>* tr, int depth ){
	int spaces = depth*15;
	if ( !tr ){
		tr = &permission_tree;
	}
	r << "<ul>\n";
	for ( tree_type::iterator it = tr->begin(); it != tr->end(); it++ ){
		r.width( spaces );
		r << "<li>" << (*it).first << std::endl;
		if ( (*it).second && (*it).second->num_children() ) {
			r << " - " << (*it).second->num_children() << "\n";
			dump_tree( r,(*it).second, 1+depth );
		} else {
			r << "\n";
		}
	}
	r.width(spaces );
	r << "</ul>\n";
}






//////////////////////////////// group -> perm mapping /////////////////////////////////

typedef gnu::hash_multimap< group::id_t,permission::id_t > group_perm_map_t;
static group_perm_map_t group_perm_map;
static boost::recursive_mutex group_perm_mutex;


void
mod_cpp::users::initialize_group_perms(){
	boost::recursive_mutex::scoped_lock gscoped_lock( group_perm_mutex );
	group_perm_map.clear();

	tmplsql::handle h;
	*h << "select group_id,permission_id from group_perm_map";

	tmplsql::recordset< group::id_t,permission::id_t > rs(h);

	for ( tmplsql::recordset< group::id_t,permission::id_t>::iterator it = rs.begin(); rs.end() != it; ++it ){
		group_perm_map.insert( group_perm_map_t::value_type( it.get<0>(),it.get<1>() ) );
	}
}


static
bool
has_perm( group::id_t grp,tree_type* perm ) {
	bool ret_val = false;

	boost::recursive_mutex::scoped_lock g_scoped_lock( group_perm_mutex );
	boost::recursive_mutex::scoped_lock t_scoped_lock( tree_lookup_mutex_ );

	std::pair< group_perm_map_t::const_iterator, group_perm_map_t::const_iterator > perms = group_perm_map.equal_range( grp );

	for ( group_perm_map_t::const_iterator it = perms.first; it != perms.second; ++it) {
		tree_loc_t::iterator tloc = permission_tree_loc.find( (*it).second );
		if ( tloc != permission_tree_loc.end() ) {
			if ( perm->is_parent( (*tloc).second ) ){
				ret_val = true;
			}
		}
	}
	return ret_val;
}

bool
permission::has( const group_proxy &g ) const {
	return has_perm( g->id(),location_ );
}

bool
permission::has( const user_proxy &u ) const {
	if ( u ) {
		std::list< group_proxy > groups = u->groups();
		for  ( std::list< group_proxy >::iterator group = groups.begin(); group != groups.end(); ++group ){
			if ( has_perm( (*group)->id(),location_ ) ) {
				return true;
			}
		}
	}
	return false;
}


permission_proxy
permission::find( permission::id_t id ) {
	permission_proxy ret_val( active_list_retrieve( id ) );
	if ( ! ret_val ){
		boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
		tree_loc_t::iterator it = permission_tree_loc.find( id );
		if ( permission_tree_loc.end() != it ){
			permission *grp = new permission( id,(*it).second );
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

permission_proxy
permission::create( const std::string& name, const permission_proxy& parent ){
       	if (  ! parent ) {
		return permission_proxy();
	}

	tmplsql::handle h;
	h->begin_trans();
	*h << "insert into permissions ( name ) values ( " << tmplsql::rdms::quote( name ) << " )";

	id_t new_id = 0;
	tree_type* location = 0;
	std::string strid = h->insert( "permissions_id_seq" );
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
			tree_loc_t::iterator tloc = permission_tree_loc.find( parent->id() );
			if ( tloc != permission_tree_loc.end() ) {
				location = (*tloc).second->add_child( new_id );

				if ( location ){
					*h << "insert into permission_tree ( permission_id, parent ) values ( " << new_id << "," << parent->id() << ")";
					h->exec();
				}

				permission_tree_loc.insert( std::pair<permission::id_t,utils::tree<permission::id_t>* >( new_id, location ) );
			}
		}
	} else {
		h->abort_trans();
	}

	if ( new_id && location && h->in_trans() && ! h->trans_error() &&  h->commit_trans() ){
		permission *g = new permission( new_id, location );
		permission_proxy ret_val( g );
		active_list_add( ret_val );
		return  ret_val;
	} else {
		return permission_proxy();
	}
}



/////////////////// BEGIN PERMISSION METHODS ///////////////////////////////////

permission::permission( permission::id_t id, tree_type* location ) :
	id_( 0 ),
	location_( location ),
	modified_ ( false )
{
	this->initialize( id );
}


permission::id_t
permission::id() const {
	return id_;
}

bool
permission::valid() const{
	return id_;
}

std::string
permission::name() const {
	return name_;
}

bool
permission::rename( const std::string& name ) {
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	modified_ = true;
	name_ = name;
	if ( cache_enabled() ){
		this->sync();
	}
	return true;
}


permission_proxy
permission::parent(){
	boost::recursive_mutex::scoped_lock scoped_lock( tree_lookup_mutex_ );
	if ( location_ ){
		tree_type* parent = location_->parent();
		if ( parent ){
			return permission::find( parent->value() );
		} else {
			return permission_proxy();
		}
	} else {
		return permission_proxy();
	}
}

bool
permission::set_parent( const permission_proxy &parent ){
	if ( this->valid() && location_ && parent && parent->location_ ){
		tmplsql::handle h;
		h->begin_trans();
		*h << "update permission_tree set parent = " <<  parent->location_->value() << " where permission_id = " << id_;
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


std::list< group_proxy >
permission::groups_having() {
	return std::list< group_proxy >();
}

void
permission::initialize( permission::id_t id ){
	tmplsql::handle h;
	*h << "select name from permissions where id = " << id;
	tmplsql::recordset<std::string,permission::id_t> rs(h);
	tmplsql::recordset<std::string,permission::id_t>::iterator it = rs.begin();
	if ( rs.end() != it ){
		id_ = id;
		name_ = it.get<0>();
	}

}

void
permission::sync(){
	boost::recursive_mutex::scoped_lock scoped_lock( mutex_ );
	if ( this->valid() && modified_ ){
		tmplsql::handle h;
		*h << "update permissions set name=" << tmplsql::rdms::quote( name_ ) <<  " where id = " << id_;
		h->exec();
	}
}

permission::~permission(){
	this->sync();
}

