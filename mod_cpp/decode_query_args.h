/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_DECODE_QUERY_ARGS_H_
#define _MOD_CPP_DECODE_QUERY_ARGS_H_

#include <string>

#include "mod_cpp/values_proxy.h"
#include "mod_cpp/value_map.h"


namespace mod_cpp {

	extern void 	decode_query_args       ( char *ch,  std::string &memory, std::string& current_key, value_map::value_type &destination, char **leftovers);
	extern void 	finish_query_args_decode           ( std::string &memory, std::string& current_key, value_map::value_type &destination, char **leftovers);


}


#endif //  _MOD_CPP_DECODE_QUERY_ARGS_H_
