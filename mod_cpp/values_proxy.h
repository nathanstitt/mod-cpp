/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */



#ifndef _MOD_CPP_VALUES_PROXY_H_
#define _MOD_CPP_VALUES_PROXY_H_



namespace mod_cpp {
	class values;

	class values_proxy {
	public:
		values_proxy();
		values_proxy( const values_proxy &vp );
		values_proxy( values *val );
		values_proxy& operator=( const values_proxy& vp );
		void reset( values *val );
		values& operator*() const;
		values* operator->() const;
		bool valid() const;
		virtual void zero_count();
		virtual ~values_proxy();
		operator bool() const;	
	private:
		values *ptr_;
		unsigned int *count_;
	};
}

#endif // _MOD_CPP_VALUES_PROXY_H_
