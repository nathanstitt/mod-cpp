/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_PERMISSIONS_
#define _MOD_CPP_PERMISSIONS_

#include "mod_cpp/group.h"
#include "mod_cpp/user.h"

namespace mod_cpp {
	namespace users {

		enum perm_category {
			PC_ITEMS,
		};

		enum perm_types {
			PT_READ,
			PT_WRITE,
			PT_ADMIN,
		};

		typedef unsigned int perm_id;

		extern bool check_perm( const  user_proxy &user,  perm_types pt, perm_id pid, perm_category pc );
		extern bool check_perm( const group_proxy &group, perm_types pt, perm_id pid, perm_category pc );

	} // namespace users

} // namespace mod_cpp


#endif // _MOD_CPP_PERMISSIONS_
