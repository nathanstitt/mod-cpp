/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_CHUNKS_INCLUDE_H_
#define _MOD_CPP_CHUNKS_INCLUDE_H_

#include "mod_cpp/chunks_base.h"
#include "mod_cpp/html_snippet.h"

namespace mod_cpp {

	namespace chunks {

		class include : public ::mod_cpp::chunks::base {

		public:
			include( unsigned int line_number, const iterator& end, const std::string& name );
			virtual iterator output( request& stream );
			virtual std::string identifier() const;
			virtual bool is_valid() const;
		private:
			html_snippet::value_type snippet_;
			std::string name_;
		};

	}
}

#endif // _MOD_CPP_CHUNKS_INCLUDE_H_
