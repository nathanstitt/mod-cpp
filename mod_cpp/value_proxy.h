/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_VALUES_PROXY_H_
#define _MOD_CPP_VALUES_PROXY_H_

namespace mod_cpp {

	struct values_proxy {
		values_proxy( const values::iterator &it ) : ptr_( 0 ) { }

		values* incarnate() {
			if ( ! ptr_ ) {
				ptr_ = create();
			}
			return ptr_;
		}
	protected:
		virtual values* create() = 0;

		values *ptr_;
	};

}

#endif _MOD_CPP_VALUES_PROXY_H_
