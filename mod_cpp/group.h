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

			id_t id();
			bool valid();

			std::string name();
			user::proxy admin();
			static proxy find( id_t id );
			~group();
		private:
			void initialize( user::id_t id );
			id_t id_;
			std::string name_;
			user::id_t admin_id_;
			utils::tree<id_t>* location_;
			boost::shared_ptr<group> me_;
		};

	} // namespace groups
} // namespace mod_cpp
#endif // _GROUPS_USER_H_
