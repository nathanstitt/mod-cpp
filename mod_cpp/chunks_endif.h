/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_CHUNKS_ENDIF_H_
#define _MOD_CPP_CHUNKS_ENDIF_H_

#include "mod_cpp/chunks_base.h"
#include "mod_cpp/chunks_endif.h"


namespace mod_cpp {

	namespace chunks {

		class endif : public base {

		public:
			endif( unsigned int line_number, const iterator& end );

			virtual iterator output( request& stream , value_map &vars );

			virtual ~endif();
		private:
			bool valid_;
		};

	}
}

#endif // _MOD_CPP_CHUNKS_ENDIF_H_
