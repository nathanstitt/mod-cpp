/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_USERS_GROUP_H_
#define _MOD_CPP_USERS_GROUP_H_

#include <boost/thread/recursive_mutex.hpp>
#include <boost/shared_ptr.hpp>
#include "mod_cpp/request.h"
#include "mod_cpp/tree.h"
#include "mod_cpp/user.h"

namespace mod_cpp {
	namespace users {

		class group {
		public:
			typedef unsigned int id_t;
		private:
			group( id_t id, utils::tree<id_t>* location );
		public:
			typedef boost::shared_ptr<group> proxy;

			id_t id() const;
			bool valid() const;

			std::string name() const;
			bool rename( const std::string& name );

			user::proxy admin() const;
			bool set_admin( const user::proxy &admin );

			proxy parent();
			bool set_parent( proxy parent );
			

			static proxy find( id_t id );
			static proxy create( std::string name,user::proxy admin, group::proxy parent );
			static void dump_tree( mod_cpp::request &r , utils::tree<group::id_t>* tr = 0 , int depth = 0 );
			~group();
		private:
			void initialize( user::id_t id );
			id_t id_;
			std::string name_;
			user::id_t admin_id_;
			utils::tree<id_t>* location_;
			bool modified_;
			boost::recursive_mutex mutex_;
		};
	
	} // namespace users
} // namespace mod_cpp
#endif // _GROUPS_USER_H_
