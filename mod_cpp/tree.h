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

		self* parent_node(){
			return  parent_;
		}

		tree() :
			parent_(0)
		{ }



		self* add_child( key_type key ){
			boost::recursive_mutex::scoped_lock scoped_lock(mutex_);
			typename storage_type::iterator it = children_.find( key );
			if ( it != children_.end() ){
				return (*it).second;
			} else {
				self *val = new self( this );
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
		tree( self *parent ) :
			parent_(parent)
		{ }
		self *parent_;
		storage_type children_;
		mutable boost::recursive_mutex mutex_;
	};
}

#endif // _UTILS_TREE_H_
