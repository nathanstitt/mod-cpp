/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#ifndef _MOD_CPP_PAGE_CACHE_H_
#define _MOD_CPP_PAGE_CACHE_H_

#include "boost/shared_ptr.hpp"
#include "mod_cpp/page_snippet.h"

extern boost::shared_ptr<page_snippet> get_snippet( const std::string& name );

#endif _MOD_CPP_PAGE_CACHE_H_
