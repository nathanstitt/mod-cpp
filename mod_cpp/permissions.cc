/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#include "mod_cpp/permissions.h"
#include "mod_cpp/gnu.h"

typedef short int perm;

typedef gnu::hash_map< mod_cpp::users::perm_id, perm > perm_map_t;

struct perm_mapping {
	perm_map_t map;
	boost::recursive_mutex mutex;
};

typedef gnu::hash_map< mod_cpp::users::group::id_t, perm_mapping* > group_map_t;

static group_map_t group_map;

static boost::recursive_mutex group_map_mutex;



static
bool
has_perm( int check,short int perm ){
	return perm & check ? 1 : 0;
}




bool
mod_cpp::users::check_perm( const  user_proxy &user,  perm_types pt, perm_id pid, perm_category pc ) {
	std::list< group_proxy > groups = user->groups();
	for ( std::list< group_proxy >::const_iterator it = groups.begin(); groups.end() != it; ++it){
		if ( check_perm( (*it),pt,pid,pc ) ){
			return true;
		}
	}
	return false;
}



bool
mod_cpp::users::check_perm( const group_proxy &group, perm_types pt, perm_id pid, perm_category pc ){
	//	group_map_t *map = get_group_map( pc, group );
	group_map_t *map = &group_map;
	perm_mapping *pm = 0;
	perm p = 0;
	{
		boost::recursive_mutex::scoped_lock group_lock( group_map_mutex );
	
		group_map_t::const_iterator it = map->find( group->id() );
		if ( it != map->end()  ){
			pm = (*it).second;
		}
	}
	if ( pm ){
		boost::recursive_mutex::scoped_lock perms_lock( pm->mutex );
		perm_map_t::const_iterator it = pm->map.find( pid );
		if ( it != pm->map.end() ) {
			p = (*it).second;
		}
	}

	if ( p ){
		return has_perm( pt, p );
	} else {
		return false;
	}

}

