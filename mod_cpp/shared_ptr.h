/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_SHARED_PTR_H_
#define _MOD_CPP_SHARED_PTR_H_

#include <boost/thread/recursive_mutex.hpp>
#include "mod_cpp/exceptions.h"

namespace mod_cpp {

	template<class T>
	class shared_ptr {

	public:
		typedef shared_ptr<T> self;
		typedef unsigned int count_type;



		shared_ptr() :
			ptr_( 0 ),
			mutex_( new boost::recursive_mutex ),
			count_( new unsigned int(1) )
		{ }

		

		explicit shared_ptr( T *val ) :
			ptr_( val ),
			mutex_( new boost::recursive_mutex ),
			count_( new unsigned int(1) )
		{
		
		}


		shared_ptr( const shared_ptr &vp ) :
			ptr_ ( vp.ptr_ ),
			mutex_( vp.mutex_ ),
			count_( vp.count_ )
		{
			boost::recursive_mutex::scoped_lock scoped_lock( *mutex_);
			++*count_;
		}



		shared_ptr& operator=( const self& vp ) {
			bool del = false;
			{
				boost::recursive_mutex::scoped_lock scoped_lock( *mutex_ );
				if ( this != &vp ) {
					if ( 0 == --*count_ ) {
						del = true;
						delete count_;
						delete ptr_;
					}
					count_ = vp.count_;
					ptr_ = vp.ptr_;
					++*count_;
				}
			}
			if ( del ) {
				delete mutex_;
			}
			mutex_ = vp.mutex_;
			return *this;
		}


		void set( T *val ){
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

		T& operator*() const throw(bad_dref) {
			if ( ! ptr_ ){
				throw bad_dref();
			}
			return *ptr_;
		}

		T* operator->() const throw(bad_dref) {
			if ( ! ptr_ ){
				throw bad_dref();
			}
			return ptr_;
		}

		bool valid() const {
			return ptr_;
		}

		operator bool() const {
			return ptr_;
		}

		virtual ~shared_ptr() {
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

		count_type use_count() const {
			return *count_;
		}

		T* get(){
			return ptr_;
		}
	private:
		T *ptr_;
		mutable boost::recursive_mutex *mutex_;
		count_type *count_;

		void zero_count(){
			delete count_;
			delete ptr_;
			delete mutex_;
		}
	};
}

#endif // _MOD_CPP_SHARED_PTR_H_
