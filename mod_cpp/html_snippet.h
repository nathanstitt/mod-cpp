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
#include <boost/thread/recursive_mutex.hpp>

namespace mod_cpp {

	class page_snippet;

	class html_snippet : public page_snippet {
	public:

		html_snippet( const std::string location );

		time_t age(); // seconds old the object is

		virtual const_iterator find( const std::string& key ) const;
		virtual iterator find( const std::string& key );

		bool refresh( bool force = false );
		virtual bool good();

		void virtual output_yourself( request& req );

		snippet_args &args();
		virtual ~html_snippet();
	private:
		std::string location_;
		time_t last_read_time_;

		mutable boost::recursive_mutex mutex_;
		bool good_;
		chunks::base::storage_type chunks_;
		snippet_args args_;
		void clear_chunks();
	};
}

#endif // _MOD_CPP_HTML_SNIPPET_H_

		

