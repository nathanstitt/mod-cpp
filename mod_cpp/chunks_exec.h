/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_CHUNKS_EXEC_H_
#define _MOD_CPP_CHUNKS_EXEC_H_

#include "mod_cpp/chunks_base.h"
#include "mod_cpp/page_snippet.h"

namespace mod_cpp {

	namespace chunks {

		class exec : public ::mod_cpp::chunks::base {

		public:
			exec( unsigned int line_number, const iterator& end, const std::string& name,const value_map &vars );
			virtual iterator output( request& stream , value_map &vars );
		private:
			page_snippet *snippet_;
			value_map vars_;
			
		};
	}
}

#endif // _MOD_CPP_CHUNKS_EXEC_H_
