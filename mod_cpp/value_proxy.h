/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_VALUES_PROXY_H_
#define _MOD_CPP_VALUES_PROXY_H_

namespace mod_cpp {
		class values_proxy {
	
		public:
			//! ctor
			value_proxy();
			//! copy ctor
			value_proxy( const value_proxy &h );
			//! assignment operator
			value_proxy& operator=(const value_proxy& h);
			//! dref operator
			rdms& operator*() const;

			rdms* operator->() const;


			bool valid();

			

			virtual ~value_proxy();
		private:
			values *ptr_;

			unsigned int *count_;
	};


}

#endif _MOD_CPP_VALUES_PROXY_H_
