/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/group.h"
#include <tmplsql/tmplsql.h>
#include <boost/lexical_cast.hpp>

using namespace mod_cpp::users;

typedef gnu::hash_map< group::id_t,group::proxy > active_hash_t;
static active_hash_t active_hash;
static boost::recursive_mutex active_mutex_;

static group::proxy
active_list_retrieve( group::id_t id ){
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( id );
	if ( active_hash.end() != it ) {
		return  (*it).second;
	} else {
		return group::proxy();
	}
}

static void
active_list_add( group::proxy grp ) {
	boost::recursive_mutex::scoped_lock scoped_lock( active_mutex_ );
	active_hash_t::iterator it = active_hash.find( grp->id() );
	if ( active_hash.end() == it ) {
		active_hash.insert( std::pair< group::id_t, group::proxy >( grp->id(),grp ) );
	}
}


static utils::tree< group::id_t > group_tree;
typedef gnu::hash_map< group::id_t,utils::tree<group::id_t>* > tree_loc_t;
static tree_loc_t group_tree_loc;
static boost::recursive_mutex tree_lookup_mutex_;

void
read_group_tree(){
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
					inserted = true;
				}
			}
			tree_loc_t::iterator tloc = group_tree_loc.find( gid.get<0>() );
			if ( group_tree_loc.end() == tloc ){
				tree_loc_t::iterator p_tloc = group_tree_loc.find( gid.get<1>() );
				if ( group_tree_loc.end() != p_tloc ){
					utils::tree<group::id_t>* child=(*p_tloc).second->add_child( gid.get<0>() );
					group_tree_loc.insert( std::pair<group::id_t,utils::tree<group::id_t>* >(gid.get<0>(), child) );
					inserted = true;
				}
			}
		}
	}
}

void
group::dump_tree( mod_cpp::request &r, utils::tree<group::id_t>* tr, int depth ){
	int spaces = depth*15;
	if ( !tr ){
		tr = &group_tree;
	}
	for ( utils::tree< group::id_t >::iterator it = tr->begin(); it != tr->end(); it++ ){
		r.width( spaces );
		r << (*it).first << std::endl;
		if ( (*it).second ) {
			dump_tree( r , (*it).second, 1+depth );
		}
	}
}


group::proxy
group::find( group::id_t id ) {
	group::proxy ret_val( active_list_retrieve( id ) );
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

group::proxy
group::create( std::string name,user::proxy admin, group::proxy parent ){
       	if ( ! admin || ! parent ) {
		return proxy();
	}

	tmplsql::handle h;
	h->begin_trans();
	*h << "insert into groups ( name,admin ) values ( " << tmplsql::rdms::quote( name ) 
	   << ", " << admin->id() << " )";

	id_t new_id = 0;
	utils::tree<id_t>* location = 0;
	if ( h->exec() ) {
		*h << "select currval('groups_id_seq')";
		try { 
			 new_id = boost::lexical_cast<id_t>( h->single_value() );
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
		proxy ret_val( g );
		active_list_add( ret_val );
		return  ret_val;
	} else {
		return proxy();
	}
}

group::group( group::id_t id, utils::tree<group::id_t>* location ) :
	id_( 0 ),
	admin_id_(0),
	location_( location )
{
	this->initialize( id );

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

}
