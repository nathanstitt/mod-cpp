/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_SITE_H_
#define _MOD_CPP_SITE_H_

namspace mod_cpp {
	classs site {
	public:
		static site* instance( const request& req );

		boost::shared_ptr<html_snippet> get_page( const std::string& name );
	private:
		site();
		~site();

		typedef gnu::hash_map< std::string, boost::shared_ptr<html_snippet>, str_hash > page_hash_type;
		page_hash_type page_hash_;
	}
}

#endif // _MOD_CPP_SITE_H_
