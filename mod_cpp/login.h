/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_USERS_LOGIN_H_
#define _MOD_CPP_USERS_LOGIN_H_

#include <boost/thread/recursive_mutex.hpp>
#include "mod_cpp/page_snippet.h"

namespace mod_cpp {

	namespace users {

		class login : public mod_cpp::page_snippet {
		public:
			static void register_self();
			virtual void output_yourself( mod_cpp::request& req );
		private:

		};
	}

}


#endif // _MOD_CPP_USERS_LOGIN_H_
