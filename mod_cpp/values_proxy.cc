/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/value_map.h"
#include "mod_cpp/values_proxy.h"

using namespace mod_cpp;

values_proxy::values_proxy() :
	ptr_( 0 ),
	mutex_( new boost::recursive_mutex ),
	count_( new unsigned int(1) )
{

}


values_proxy::values_proxy( value_map *val ) :
	ptr_( val ),
	mutex_( new boost::recursive_mutex ),
	count_( new unsigned int(1) )
{

}

values_proxy::values_proxy(const values_proxy& vp ) :
	ptr_ ( vp.ptr_ ),
	mutex_( vp.mutex_ ),
	count_( vp.count_ )
{
	boost::recursive_mutex::scoped_lock scoped_lock( *mutex_);
	++*count_;
}

values_proxy&
values_proxy::operator=( const values_proxy& vp ) {
	bool del = false;
	{
		boost::recursive_mutex::scoped_lock scoped_lock( *mutex_ );
		if ( this != &vp ) {
			if ( 0 == --*count_ ) {
				del = true;
				delete count_;
				count_ = vp.count_;
				delete ptr_;
				ptr_ = vp.ptr_;
			}
			++*count_;
		}
	}
	if ( del ) {
		delete mutex_;
		mutex_ = vp.mutex_;
	}
        return *this;
}

void
values_proxy::set( value_map *val ){
	bool del = false;
	{
		boost::recursive_mutex::scoped_lock scoped_lock( *mutex_);
		if ( ptr_ && ( 0 == --(*count_) ) ) {
			del = true;
		}
	}
	if ( del ) {
		this->zero_count();
	}
	count_ =  new unsigned int(1);
	mutex_ =  new boost::recursive_mutex;
	ptr_ = val;
}

value_map&
values_proxy::operator*() const throw(bad_dref){
	if ( ! ptr_ ){
		throw bad_dref();
	}
	return *ptr_;
}

value_map*
values_proxy::operator->() const throw(bad_dref){
	if ( ! ptr_ ){
		throw bad_dref();
	}
	return ptr_;
}


void
values_proxy::zero_count(){
	delete count_;
	delete ptr_;
	delete mutex_;
}


values_proxy::~values_proxy() {
	bool del = false;
	{
		boost::recursive_mutex::scoped_lock scoped_lock( *mutex_);
		if ( ptr_ && ( 0 == --(*count_) ) ) {
			del = true;
		}
	}
	if ( del ){
		this->zero_count();
	}
}

values_proxy::operator bool() const{
	return ptr_;
}

bool
values_proxy::valid() const {
	return ptr_;
}
