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
#include "boost/shared_ptr.hpp"

namespace mod_cpp {
	namespace users {

		class user {
		public:
			typedef unsigned int id_t;
		private:
			user( id_t id );

		public:
			typedef boost::shared_ptr<user> proxy;
			friend class proxy;
			static proxy find( id_t id );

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

			//! Password 
			void set_password( const std::string &password );

			bool is_admin();
			/*! is account active.  For various reasons, administrators may wish to 
			  temporarily deactivate accounts rather than outright deleting them.
			  If account is deactivated the user will be unable to login, or
			  do anything else with the system. */
			bool disabled() const;

			//			std::list<group::proxy> groups();

			// 		//! list of permissions account holds
			// 		std::list< permissions::value_type > permissions_granted();

			// 		//! check a single permission for validity on the user's account
			// 		bool has_perm( permissions::value_type );

			~user();

		private:
			void initialize( id_t id );
			id_t id_;
			std::string login_;
			std::string password_;
			time_t last_pageview_;
			time_t created_on_;

			bool admin_;
			bool disabled_;
		
			mutable boost::recursive_mutex mutex_;
		};
	} // namespace users
} // namespace mod_cpp
#endif // _MOD_CPP_USERS_USER_H_
