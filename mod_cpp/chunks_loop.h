/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_CHUNKS_LOOP_H_
#define _MOD_CPP_CHUNKS_LOOP_H_

#include "mod_cpp/chunks_base.h"
#include "mod_cpp/chunks_endloop.h"


namespace mod_cpp {

	namespace chunks {

		class loop : public base {

		public:
			loop( unsigned int line_number, const iterator& end, const std::string& name, const std::string &value, unsigned int count );

			virtual bool try_match( base *chunk );

			virtual std::string identifier() const;

			virtual iterator output( request& stream );

			virtual bool is_valid() const;

		private:

			std::string name_;
			std::string value_;
			unsigned int count_;
			endloop *match_;
		};

	}
}

#endif // _MOD_CPP_CHUNKS_LOOP_H_
