/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _APACHE_INTERFACE_H_
#define _APACHE_INTERFACE_H_

#include "httpd.h"
#include "http_config.h"
#include "http_protocol.h"
#include "http_request.h"
#include "http_connection.h"
#include "http_log.h"
#include "apr_strings.h"
#include "apr_hash.h"


#ifdef __cplusplus
extern "C" {
#endif
	extern int mod_cpp_call_handler(request_rec *r);

#ifdef __cplusplus
}
#endif


#endif // _APACHE_INTERFACE_H_
