/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_CHUNKS_BASE_H_
#define _MOD_CPP_CHUNKS_BASE_H_

#include "mod_cpp/value_map.h"
#include "mod_cpp/request.h"
#include <list>

namespace mod_cpp {

	namespace chunks {

		class base {
		public:
			typedef std::list< base* > storage_type;
			typedef std::list< base* >::iterator iterator;

			base( unsigned int line_number, const iterator& end );

			unsigned int line_number();

			bool set_location( const iterator& self );

			virtual bool try_match( base *chunk );

			virtual bool is_valid();

			virtual iterator output( request& stream , value_map &vars ) = 0;

			iterator self();

			virtual ~base();
		protected:
			iterator self_;
			iterator end_;
		private:
			unsigned int line_number_;
		};
	}
}

#endif // _MOD_CPP_CHUNKS_BASE_H_
