/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/value_map.h"

using namespace mod_cpp;

value_map::const_iterator
value_map::find( const std::string& key ) const {
	return const_iterator(  values_.find( key ) );
}


value_map::iterator
value_map::find( const std::string& key ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	return iterator( values_.find( key ) );
}


value_map::size_type
value_map::size() const {
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	return values_.size();
}

bool
value_map::empty() const {
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	return values_.empty();
}

value_map::iterator
value_map::begin(){
	return iterator( values_.begin() );
}

value_map::const_iterator
value_map::begin() const  {
	return const_iterator( values_.begin() );
}

value_map::iterator
value_map::end(){
	return iterator( values_.end() );
}

value_map::const_iterator
value_map::end() const {
	return const_iterator( values_.end() );
}

void
value_map::merge( const value_map &vm ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	for ( const_iterator it = vm.begin(); vm.end() != it; ++it ){
		iterator found = values_.find( (*it).first );
		if ( this->end() == found ){
			values_.insert( std::pair<key_type, value_type >( (*it).first,(*it).second ) );
		} else if ( (*it).second &&  (*found).second ) {
			(*found).second->merge( *(*it).second );
		} else if ( (*it).second && ! (*found).second ) {
			(*found).second = (*it).second;
		}
	}
}

value_map::iterator
value_map::insert( const std::string &value ){
	return this->insert( value, value_type() );
}

value_map::iterator
value_map::insert( const const_iterator &val ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	storage_type::iterator it = this->end();

	if ( val != values_.end() ) {
		it = values_.find( (*val).first );
		if ( it != values_.end()  ){
			if (  (*it).second && (*val).second ) {
				(*it).second->merge( *(*it).second );
			} else if ( (*val).second ){
				(*it).second = (*val).second;
			}
		} else {
			it = ( values_.insert( std::pair<key_type, value_type >( (*it).first,(*it).second ) ) ).first;
		}
	}
	return it;
}

value_map::iterator
value_map::insert( const std::string &key, const value_map::value_type &proxy ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	storage_type::iterator it = values_.find( key );
	if ( it != values_.end() ) {
		(*it).second = proxy;
		return it;
	} else {
		it = ( values_.insert( std::pair<key_type, value_type >( key,proxy ) ) ).first;
	}
	return it;
}

value_map::iterator
value_map::insert( const std::string &key, const std::string &value ) {
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	storage_type::iterator it = values_.find( key );
	if ( it != values_.end() ){
		if ( ! (*it).second ) {
			(*it).second.set( new_value_type() );
		}
	} else {
		it = ( values_.insert( std::pair<key_type, value_type >( key,value_type( this->new_value_type() ) ) ) ).first;
	}
	(*it).second->insert( value );
	return it;
}


value_map* 
value_map::new_value_type(){
	return new self;
}



value_map::value_map(){

}

value_map::~value_map(){

}


value_map::value_map( const self& vm ) : 
	values_( vm.values_ )
{

}
