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
	if ( ! value ){
		return value_type();
	}
	value_type val = value;

	std::string search_str;
	if ( ! prepend.empty() ) {
		search_str = prepend + "." + name;
	} else {
		search_str = name;
	}
	bool success = true;

	boost::escaped_list_separator<char> sep( '\\',  '.', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > tokens( search_str ,sep );

	for( boost::tokenizer< boost::escaped_list_separator<char> >::iterator cur_name = tokens.begin();  tokens.end() != cur_name; ++cur_name ){
		value_map::iterator it = val->find( *cur_name );
		if (  val->end() != it ){
			val = (*it).second;
		} else {
			success = false;
			break;
		}
	}

	if ( success ) {
		return val;
	} else {
		return value_type();
	}
}

std::string
value_map::get_string_value( const value_type& value, const std::string &name, const std::string& prepend ){

	value_map::value_type vars = value_map::get_value( value, name,prepend );
	if ( vars ) {
		return vars->get_single_value();
	} else {
		return std::string();
	}
	
}


value_map::value_type
value_map::insert_value( value_type value, const std::string &name, const std::string& prepend ){

	std::string search_str;
	if ( ! prepend.empty() ) {
		search_str = prepend + "." + name;
	} else {
		search_str = name;
	}

	boost::escaped_list_separator<char> sep( '\\',  '.', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > tokens( search_str ,sep );

	for( boost::tokenizer< boost::escaped_list_separator<char> >::iterator cur_name = tokens.begin();  tokens.end() != cur_name; ++cur_name ){
		value_map::iterator it = value->insert( *cur_name );
		value = (*it).second;
	}
	return value;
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
value_map::get_element_num( unsigned int index ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	std::string ret_val;
	unsigned int i = 0;
	const_iterator it = values_.begin();
	for ( ; it != values_.end() && i <= index; it++ ){
		i++;
	}
	if ( i == index && it != values_.end()){
		ret_val = (*it).first;
		std::cout << "map found element num " << i << " ret " << ret_val << std::endl;
	} else {
		std::cout << "map did not find element num " << i << std::endl;
	}
	return ret_val;
}

std::string
value_map::get_single_value(){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	const_iterator it = values_.begin();
	std::string ret_val;
	if ( it != values_.end() ){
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
value_map::merge( const value_type &vm ){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	for ( const_iterator it = vm->begin(); it != vm->end() ; ++it ){
		this->insert( it );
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

void
value_map::clear(){
	boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
	values_.clear();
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
		(*it).second->merge( proxy );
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
