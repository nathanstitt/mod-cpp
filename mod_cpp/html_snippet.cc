/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/html_snippet.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/parse_html_snippet.h"
#include <fstream>
#include <iostream>
#include "config.h"

using namespace mod_cpp;

html_snippet::html_snippet( const std::string location ) : 
	location_ (  tmpl_dir() + "/" + location )
{
	last_read_time_ = time(0);
	this->refresh( true );
}

bool
html_snippet::refresh( bool force ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	if ( ( ( last_read_time_ + tmpl_cache_seconds() ) < time(0) ) || force ) {
		std::ifstream file( location_.c_str() );
		if ( file.is_open() ){
			this->clear_chunks();
			parse_html_snippet( file , chunks_ );
			good_=chunks_.size();
		} else {
			good_=false;
		}
		file.close();
		if ( good_ ){
			last_read_time_ = time(0);
		}
	}
	return true;
}

bool
html_snippet::good(){
	return good_;
}

time_t
html_snippet::age(){
	return time(0) - last_read_time_;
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


void
html_snippet::output_yourself( request& req ) {
	// make a quick check if we need to refresh or not
	this->refresh();
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	req << "ouputing html_snippet " << location_ << " - last refresh =  " << time(0) - last_read_time_ << " seconds ago " << std::endl;


	for ( 	chunks::base::storage_type::iterator it=chunks_.begin(); chunks_.end() != it ; it = (*it)->output( req ) ) { }
	

}

void
html_snippet::clear_chunks(){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	for ( chunks::base::storage_type::iterator it=chunks_.begin(); it != chunks_.end(); ++it ){
		delete ( *it );
	}
	chunks_.clear();
}


html_snippet::~html_snippet() {

	this->clear_chunks();
}
