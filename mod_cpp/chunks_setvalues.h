/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_CHUNKS_SETVALUES_H_
#define _MOD_CPP_CHUNKS_SETVALUES_H_

#include "mod_cpp/chunks_base.h"

namespace mod_cpp {

	namespace chunks {

		class setvalues : public ::mod_cpp::chunks::base {

		public:
			setvalues( unsigned int line_number, const iterator& end, const value_map& vm );
			virtual iterator output( request& stream , value_map &vars );
			virtual ~setvalues();
		private:
			value_map value_map_;
		};

	}
}

#endif // _MOD_CPP_CHUNKS_SETVALUES_H_
