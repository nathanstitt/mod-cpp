/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_CHUNKS_IFSTMT_H_
#define _MOD_CPP_CHUNKS_IFSTMT_H_

#include "mod_cpp/chunks_base.h"
#include "mod_cpp/chunks_endif.h"


namespace mod_cpp {

	namespace chunks {

		class ifstmt : public base {

		public:
			ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value );

			virtual bool try_match( endif *chunk );

			virtual iterator output( request& stream ) = 0;

			virtual bool is_valid() const;

		protected:
			std::string name_;
			std::string value_;
			endif *match_;
		};

	}
}

#endif // _MOD_CPP_CHUNKS_IFSTMT_H_
