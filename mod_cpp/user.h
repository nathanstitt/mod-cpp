/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */




#ifndef _MOD_CPP_USER_H_
#define _MOD_CPP_USER_H_

#include <boost/thread/recursive_mutex.hpp>
#include <boost/shared_ptr.hpp>
#include "mod_cpp/tree.h"

namespace mod_cpp {
	namespace users {

		class user;

		typedef boost::shared_ptr<user> user_proxy;
		typedef unsigned int userid_t;

		class user {
			friend user_proxy find_user( userid_t id );
			user( userid_t id, utils::tree<userid_t>* location );

		public:
			static user_proxy find( userid_t id );

			//! unique id for the user
			userid_t id();

			//! check for validity
			bool valid() const;

			// allow treating as a boolean value
			operator bool() const;

			//! Date user last logged in
			time_t last_login() const;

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

			// 		//! list of permissions account holds
			// 		std::list< permissions::value_type > permissions_granted();

			// 		//! check a single permission for validity on the user's account
			// 		bool has_perm( permissions::value_type );

			~user();
		private:
			void initialize();
			userid_t id_;
			utils::tree<userid_t> *location_;
			time_t last_login_;
			time_t created_on_;
			std::string login_;
			bool admin_;
			bool disabled_;
			boost::shared_ptr<user> me_;
			mutable boost::recursive_mutex mutex_;
		};
	} // namespace users
} // namespace mod_cpp
#endif // _USERS_USER_H_
