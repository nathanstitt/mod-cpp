/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#ifndef _UTILS_TREE_H_
#define _UTILS_TREE_H_

#include <boost/thread/recursive_mutex.hpp>
#include <boost/shared_ptr.hpp>
#include <list>
#include <algorithm>
#include "mod_cpp/gnu.h"

namespace utils {

	template<class Key, class hash_func=gnu::hash<Key>, class equal_key=gnu::equal_to<Key> >
	class tree {

	public:
		typedef Key key_type;
		typedef tree<Key, hash_func, equal_key > self;

	private:
		typedef typename gnu::hash_map< Key, self*, hash_func,equal_key > storage_type;
	public:

		typedef typename storage_type::iterator iterator;
		typedef typename storage_type::const_iterator const_iterator;

		//! return parent of current node, or 
		//! NULL if this node is root

		self* parent(){
			return  parent_;
		}

		tree() :
			parent_(0)
		{ }

		bool reparent( self *new_parent ){
			boost::recursive_mutex::scoped_lock scoped_lock(mutex_);	
			if ( parent_ && ! new_parent->is_parent( this ) &&  parent_->remove( this ) && new_parent->add( this ) ){
				return true;
			} else {
				return false;
			}
		}


		bool is_parent(  self *parent ){
			self *it = this;
			for ( ; it != parent && it != 0; it=it->parent_ ){ 
				std::cout << "    " << it->value();
			}
			if ( 0 == it ){
				return false;
			} else {
				return true;
			}
		}
	
		self* add_child( key_type key ){
			boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
			typename storage_type::iterator it = children_.find( key );
			if ( it != children_.end() ){
				return (*it).second;
			} else {
				self *val = new self( this, key );
				children_.insert( std::pair<key_type, self* >( key,val ) );
				return val;
			}
		}

		//! iterator to first child node
		iterator begin(){
			return children_.begin();
		};

		//! iterator to first child node
		const_iterator begin() const {
			return children_.begin();
		};

		//! iterator to last child node (end)
		iterator end(){
			return children_.end();
		};
		//! iterator to last child node (end)
		const_iterator end() const{
			return children_.end();
		};
		void set_value( key_type val ){
			value_=val;
		}

		key_type value() const {
			return value_;
		}

		//! return number of children this node has
		int num_children(){
			boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
			return children_.size();
		}
		void clear(){
			boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
			for ( iterator it = begin(); end() != it; ++it ){
				delete (*it).second;
			}
		}
		//! dtor
		~tree(){
			this->clear();
		}

	private:
		tree( self *parent, key_type key ) :
			parent_(parent),
			value_ ( key )
		{ }
		self *parent_;
		key_type value_;
		storage_type children_;
		mutable boost::recursive_mutex mutex_;

		bool add( self *tree ){
			if ( tree ) {
				boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
				typename storage_type::iterator it = children_.find( tree->value() );
				if ( it == children_.end() ){
					children_.insert( std::pair<key_type, self* >( tree->value() ,tree ) );
					return true;
				} else {
					return false;
				}
			} else {
				return false;
			}
		}

		bool remove( self *tree ){
			if ( tree ) {
				boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
				children_.erase( tree->value() );
				return true; 
			} else {
				return false;
			}
		}
		
	};
}

#endif // _UTILS_TREE_H_
