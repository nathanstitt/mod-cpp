/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/values.h"

using namespace mod_cpp;

static values::value_type root_element;

values::value_type
values::root(){
	if ( ! root_element ) {
		root_element.reset( new values );
	}
	return root_element;
}


values::const_iterator
values::find( const std::string& key ) const {
	return const_iterator(  values_.find( key ) );
}


values::iterator
values::find( const std::string& key ) {
	omni_mutex_lock l( mutex_ );
	return iterator( values_.find( key ) );
}


values::size_type
values::size() const {
	return values_.size();
}

bool
values::empty() const {
	return values_.empty();
}

values::iterator
values::begin(){
	return iterator( values_.begin() );
}

values::const_iterator
values::begin() const {
	return const_iterator( values_.begin() );
}

values::iterator
values::end(){
	return iterator( values_.end() );
}

values::const_iterator
values::end() const {
	return const_iterator( values_.end() );
}

values::iterator
values::insert( const std::string &value ) {
	omni_mutex_lock l( mutex_ );
	storage_type::iterator it = values_.find( value );
	if ( it == values_.end() ) {
		it = ( values_.insert( std::pair< key_type, value_type >( value, value_type() ) ) ).first;
	}
	return it;
}

values::iterator
values::insert( const std::string &key, const values::value_type &proxy ) {
	omni_mutex_lock l( mutex_ );
	storage_type::iterator it = values_.find( key );
	if ( it != values_.end() ) {
		(*it).second = proxy;
		return it;
	} else {
		it = ( values_.insert( std::pair<key_type, value_type >( key,proxy ) ) ).first;
	}
	return it;
}

values::iterator
values::insert( const std::string &key, const std::string &value ) {
	omni_mutex_lock l( mutex_ );
	storage_type::iterator it = values_.find( key );
	if ( it != values_.end() ){
		if ( ! (*it).second ) {
			(*it).second.reset( new_value_type() );
		}
		(*it).second->insert( value );
	} else {
		it = ( values_.insert( std::pair<key_type, value_type >( key,value_type( this->new_value_type() ) ) ) ).first;
	}
	return it;
}


values* 
values::new_value_type(){
	return new values();
}


values::~values(){

}

values::values(){

}

values::values( const values& ){

}
