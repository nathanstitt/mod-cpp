/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_USERS_USER_H_
#define _MOD_CPP_USERS_USER_H_

#include <boost/thread/recursive_mutex.hpp>
#include "mod_cpp/tree.h"
#include "mod_cpp/request.h"
#include "mod_cpp/value_map.h"

#include "boost/shared_ptr.hpp"

namespace mod_cpp {
	namespace users {

		class group;
		class user;
		class permission;
		typedef boost::shared_ptr<group> group_proxy;
		typedef boost::shared_ptr<user> user_proxy;
		typedef boost::shared_ptr<permission> permission_proxy;
		class user {
		public:
			typedef unsigned int id_t;
		private:
			user( id_t id );

		public:
			static user_proxy find( id_t id );
			static user_proxy create( std::string login,std::string password, group_proxy &group );

			//! unique id for the user
			id_t id();

			//! check for validity
			bool valid() const;

			// allow treating as a boolean value
			operator bool() const;

			//! Date user last logged in
			time_t last_pageview() const;

			//! Date account was created.
			time_t created_on() const;

			//! user's login
			std::string login() const;
			bool set_login( const std::string& login );

			//! Password 
			bool set_password( const std::string &password );
			
			bool is_admin();

			/*! is account active.  For various reasons, administrators may wish to 
			  temporarily deactivate accounts rather than outright deleting them.
			  If account is deactivated the user will be unable to login, or
			  do anything else with the system. */
			bool disabled() const;

			std::list< group_proxy > groups() const;

			void populate_vars_tree( value_map::value_type &vars );
			~user();
		private:
			void initialize( id_t id );
			id_t id_;
			std::string login_;
			std::string password_;
			time_t last_pageview_;
			time_t created_on_;
			bool modified_;
			void sync();
			bool admin_;
			bool disabled_;
			
			mutable boost::recursive_mutex mutex_;
		};
	} // namespace users
} // namespace mod_cpp
#endif // _MOD_CPP_USERS_USER_H_
