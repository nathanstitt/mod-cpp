/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/html_snippet.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/parse_html_snippet.h"
#include "boost/date_time/posix_time/posix_time.hpp"
#include "boost/date_time/year_month_day.hpp"
#include "boost/date_time/gregorian/gregorian.hpp"
#include "boost/date_time/date_parsing.hpp"
#include <fstream>
#include <iostream>

using namespace mod_cpp;

html_snippet::html_snippet( const std::string location ) : 
	location_ (  tmpl_dir() + "/" + location ),
	last_read_time_ ( boost::posix_time::second_clock::local_time() )
{
	this->refresh( true );
}

bool
html_snippet::refresh( bool force ){
	if ( ( ( last_read_time_ + tmpl_cache_time() ) > boost::posix_time::second_clock::local_time() ) || force ) {
		std::ifstream file( location_.c_str() );
		if ( file.is_open() ){
			chunks_ = parse_html_snippet( file );
			good_=chunks_.size();
		} else {
			good_=false;
		}
		file.close();
		if ( good_ ){
			last_read_time_ = boost::posix_time::second_clock::local_time();
		}
	}
	return true;
}

bool
html_snippet::good(){
	return good_;
}

boost::posix_time::time_duration
html_snippet::age(){
	return boost::posix_time::second_clock::local_time() - last_read_time_;
}

html_snippet::const_iterator
html_snippet::find( const std::string& key ) const {
	const_iterator it = value_map::find( key );
	if ( this->end() == it ) {
		std::string loc = location_ + "/" + key;
		if ( ! access( loc.c_str() , R_OK ) ){
			/// Uhgg - nasty, but needed imho
			html_snippet *hs = const_cast<html_snippet*>(this);
			it = hs->insert( key, values_proxy( new html_snippet( loc ) ) );
		}
	}
	return it;
}


html_snippet::iterator
html_snippet::find( const std::string& key ) {
	iterator it = value_map::find( key );
	if ( this->end() == it ) {
		std::string loc = location_ + "/" + key;
		if ( ! access( loc.c_str() , R_OK ) ){
			it = this->insert( key, values_proxy( new html_snippet( loc ) ) );
		}
	}
	return it;
}

snippet_args&
html_snippet::args() {
	return args_;
}
