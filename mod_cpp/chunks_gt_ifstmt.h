/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_CHUNKS_GT_IFSTMT_H_
#define _MOD_CPP_CHUNKS_GT_IFSTMT_H_

#include "mod_cpp/chunks_ifstmt.h"
#include "mod_cpp/chunks_endif.h"

namespace mod_cpp {

	namespace chunks {
		class gt_ifstmt : public ifstmt {
		public:
			gt_ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value );
			virtual std::string identifier() const;
			virtual iterator output( request& stream );
		private:
			unsigned int value_;
		};
	}
}

#endif // _MOD_CPP_CHUNKS_GT_IFSTMT_H_
