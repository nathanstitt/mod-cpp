/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public  
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of   
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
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

#ifndef _MOD_CPP_HASH_MAP_H_
#define _MOD_CPP_HASH_MAP_H_

#include <string>

#if (__GNUC__ < 3)

#include <hash_map>
namespace gnu = std;

#else

#include <ext/hash_map>

#if ( __GNUC_MINOR__ > 0 )

namespace gnu = __gnu_cxx;
#else
namespace gnu = std;


#endif

#endif

namespace mod_cpp {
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
}

#endif // _MOD_CPP_HASH_MAP_H_
