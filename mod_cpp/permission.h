/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_USERS_PERMISSION_H_
#define _MOD_CPP_USERS_PERMISSION_H_

#include <boost/thread/recursive_mutex.hpp>
#include <boost/shared_ptr.hpp>
#include "mod_cpp/request.h"
#include "mod_cpp/tree.h"
#include "mod_cpp/user.h"

namespace mod_cpp {
	namespace users {
		extern void read_perm_tree();
		extern void reap_perms();
		extern void initialize_group_perms();

		class group;
		class user;
		class permission;
		typedef boost::shared_ptr<group> group_proxy;
		typedef boost::shared_ptr<user> user_proxy;
		typedef boost::shared_ptr<permission> permission_proxy;
		class permission {
		public:
			typedef unsigned int id_t;
		private:
			permission( id_t id, utils::tree<id_t>* location );
		public:
			id_t id() const;
			bool valid() const;

			std::string name() const;
			bool rename( const std::string& name );

			permission_proxy parent();
			bool set_parent(  const permission_proxy &parent );

			std::list< group_proxy > groups_having();

			static permission_proxy find( id_t id );

			bool has( const group_proxy &g ) const;
			bool has( const user_proxy &u ) const;

			static permission_proxy create( const std::string &name , const permission_proxy &parent );
			static void dump_tree( mod_cpp::request &r , utils::tree<permission::id_t>* tr = 0 , int depth = 0 );
			~permission();
		private:
			void initialize( id_t id );
			id_t id_;
			std::string name_;
			utils::tree<id_t>* location_;
			void sync();
			bool modified_;
			boost::recursive_mutex mutex_;
		};
	
	} // namespace users
} // namespace mod_cpp

#endif // _MOD_CPP_USERS_PERMISSION_H_
