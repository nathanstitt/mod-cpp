/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_CHUNKS_ENDLOOP_H_
#define _MOD_CPP_CHUNKS_ENDLOOP_H_

#include "mod_cpp/chunks_base.h"

namespace mod_cpp {

	namespace chunks {

		class endloop : public base {
		public:
			endloop( unsigned int line_number, const iterator& end );
			virtual iterator output( request& stream );
			virtual bool is_valid() const;
			virtual std::string identifier() const;
		private:
			base *match_;
		};
	}
}

#endif // _MOD_CPP_CHUNKS_ENDLOOP_H_
