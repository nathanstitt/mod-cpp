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
			setvalues( unsigned int line_number, const iterator& end, const values_proxy& vals );
			virtual iterator output( request& stream );
			virtual std::string identifier() const;
		private:
			values_proxy values_;
		};

	}
}

#endif // _MOD_CPP_CHUNKS_SETVALUES_H_
