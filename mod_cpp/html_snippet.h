/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_HTML_SNIPPET_H_
#define _MOD_CPP_HTML_SNIPPET_H_

#include "mod_cpp/page_snippet.h"
#include "mod_cpp/snippet_args.h"
#include "mod_cpp/chunks_base.h"
#include "boost/date_time/posix_time/posix_time_types.hpp"

namespace mod_cpp {

	class page_snippet;

	class html_snippet : public page_snippet {
	public:

		html_snippet( const std::string location );

		boost::posix_time::time_duration age(); // seconds old the object is

		virtual const_iterator find( const std::string& key ) const;
		virtual iterator find( const std::string& key );

		bool refresh( bool force = false );
		virtual bool good();

		snippet_args &args();
	private:
		std::string location_;
		boost::posix_time::ptime last_read_time_;
		bool good_;
		chunks::base::storage_type chunks_;
		snippet_args args_;
	};
}

#endif // _MOD_CPP_HTML_SNIPPET_H_

		

