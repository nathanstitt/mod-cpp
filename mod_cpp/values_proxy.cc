/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/values.h"
#include "mod_cpp/values_proxy.h"

using namespace mod_cpp;

values_proxy::values_proxy() :
	ptr_( 0 ),
	count_( new unsigned int(1) )
{

}


values_proxy::values_proxy( values *val ) :
	ptr_( val ),
	count_( new unsigned int(1) )
{

}

values_proxy::values_proxy(const values_proxy& vp ) :
	ptr_ ( vp.ptr_ ),
	count_( vp.count_ )
{
	++*count_;
}

values_proxy&
values_proxy::operator=( const values_proxy& vp ) {
	if ( this != &vp ) {
		if ( 0 == --*count_ ) {
			this->zero_count();
		}
		ptr_ = vp.ptr_;
		count_ = vp.count_;
		++*count_;
        }
        return *this;
}

void
values_proxy::reset( values *val ){
	if ( ptr_ && ( 0 == --(*count_) ) ) {
		delete ptr_;
		delete count_;
	}
	count_ =  new unsigned int(1);
	ptr_ = val;
}

values&
values_proxy::operator*() const {
	return *ptr_;
}

values*
values_proxy::operator->() const {
	return ptr_;
}


void
values_proxy::zero_count(){
	delete count_;
	delete ptr_;
	count_ = 0;
	ptr_ 	= 0;
}


values_proxy::~values_proxy() {
	if ( ptr_ && ( 0 == --(*count_) ) ) {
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
