/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_USERS_USER_GROUP_H_
#define _MOD_CPP_USERS_USER_GROUP_H_

#include <list>
#include "mod_cpp/group.h"
#include "mod_cpp/user.h"

namespace mod_cpp {
	namespace users {
		extern void initialize_user_groups();


		extern std::list<user_proxy>  	users_in_group( const group_proxy& g );
		extern std::list<group_proxy> 	groups_user_belongs( const user_proxy& u );
		extern bool add_user_to_group( const user_proxy& u , const group_proxy &g  );

	}
}




#endif // _MOD_CPP_USERS_USER_GROUP_H_
