/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_CHUNKS_NOT_EXISTS_IFSTMT_H_
#define _MOD_CPP_CHUNKS_NOT_EXISTS_IFSTMT_H_

#include "mod_cpp/chunks_ifstmt.h"
#include "mod_cpp/chunks_endif.h"


namespace mod_cpp {
	namespace chunks {
		class not_exists_ifstmt : public ifstmt {
		public:
			not_exists_ifstmt( unsigned int line_number, const iterator& end, const std::string& name );
			virtual std::string identifier() const;
			virtual iterator output( request& stream ); 
		private:

		};
	}
}

#endif // _MOD_CPP_CHUNKS_NOT_EXISTS_IFSTMT_H_
