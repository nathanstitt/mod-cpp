/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/value_map.h"
#include <boost/tokenizer.hpp>

using namespace mod_cpp;

value_map::value_type
value_map::get_value( const value_type &value, const std::string &name, const std::string& prepend ){
	std::string search_str = prepend + "." + name;

	value_type ret_val = const_cast<value_type&>( value );

	bool success  = true;
	boost::escaped_list_separator<char> sep( '\\',  '.', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > tokens( name ,sep );

	for( boost::tokenizer< boost::escaped_list_separator<char> >::iterator cur_name = tokens.begin();  tokens.end() != cur_name; ++cur_name ){
		value_map::iterator it = ret_val->find( *cur_name );

		if (  ret_val->end() != it ){
			ret_val = (*it).second;
		} else {
			success = false;
			break;
		}
	}
	if ( success ) {
		return ret_val;
	} else {
		return value_type();
	}
}

value_map::value_type
value_map::insert_value( const value_type &value, const std::string &name, const std::string& prepend ){
	std::string search_str = prepend + "." + name;

	value_type ret_val = const_cast<value_type&>( value );

	boost::escaped_list_separator<char> sep( '\\',  '.', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > tokens( name ,sep );

	for( boost::tokenizer< boost::escaped_list_separator<char> >::iterator cur_name = tokens.begin();  tokens.end() != cur_name; ++cur_name ){

		value_map::iterator it = ret_val->find( *cur_name );

		if ( ret_val->end() == it ) {
			value_map::iterator it = ret_val->insert( *cur_name );
			ret_val = (*it).second;
		}
	}
	return ret_val;
}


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


std::string
value_map::get_single_value(){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	iterator it = values_.begin();
	std::string ret_val;
	if ( values_.end() != it ){
		ret_val = (*it).first;
	}
	return ret_val;
}

void
value_map::set_single_value( const std::string& value ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	values_.clear();
	this->insert( value );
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
value_map::merge( const value_type &vm, int depth ){
	if ( depth > 100 ) {
		return;
	}

	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);

	for ( const_iterator it = vm->begin(); it != vm->end() ; ++it ){
		iterator found = this->find( (*it).first );
		if ( this->end() == found ){
			this->insert( it );
		} else {
			(*found).second->merge( (*it).second , ++depth );
		}
	}
}


void
value_map::erase( const key_type &key ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	values_.erase( key );
}

void
value_map::erase( const iterator &it ) {
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	values_.erase( it );
}

value_map::iterator
value_map::insert( const std::string &value ){
	return this->insert( value, value_type( this->create_child() ) );
}

value_map::iterator
value_map::insert( const const_iterator &val ) {
	return this->insert( (*val).first,(*val).second );
}

value_map::iterator
value_map::insert( const std::string &key, const value_map::value_type &proxy ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	storage_type::iterator it = values_.find( key );
	if ( it != values_.end() ) {
		return this->end();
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
		if ( (*it).second->find( value ) == (*it).second->end() ){
			(*it).second->insert( value );
		}
	} else {
		it = this->insert( key );
		(*it).second->insert( value );
	}
	return it;
}


value_map* 
value_map::create_child(){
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
