/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

/** 
 * @brief  attempts to make up for the libstdc++ teams lack of namespace 
 * solidity in where to put the non-standard hash_map containers.
 * The have been placed in both different file locations, and namespaces
 * throughout the last three g++ releases.
 * 
 * Pick one and stick to it, damn it!
 *
 * FIXME, replace this with an passel of autoconf tests someday.
 */

#ifndef _MOD_CPP_GNU_H_
#define _MOD_CPP_GNU_H_

#include <string>

#if (__GNUC__ < 3)

#include <hash_map>
#include <rope>
namespace gnu = std;
#else
#include <ext/hash_map>
#include <ext/rope>
#if ( __GNUC_MINOR__ > 0 )

namespace gnu = __gnu_cxx;
#else
namespace gnu = std;

#endif

#endif

//! string hashing functor, mostly ripped from libstdc++'s const char*
struct str_hash {
	std::size_t inline operator()(const std::string& key) const {
		const char* __s = key.c_str();
		unsigned long __h = 0; 
		for ( ; *__s; ++__s) {
			__h = 5*__h + *__s;
		}
		return size_t(__h);
	}
};


#endif // _MOD_CPP_GNU_H_
