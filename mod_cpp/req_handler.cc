/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/page_snippet.h"
#include "mod_cpp/apache_interface.h"
#include "mod_cpp/request.h"
#include "config.h"
#include "mod_cpp/modules.h"
#include "mod_cpp/values_proxy.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"


int
mod_cpp_call_handler( request_rec *r ) {

	return DECLINED;
// 	std::string server = ap_get_server_version();
// 	server += " (";
// 	server += PACKAGE;
// 	server += " ";
// 	server += VERSION;
// 	server += ")";
// 	apr_table_setn(r->headers_out, "Server", server.c_str() );

//  	mod_cpp::request req(r);

// 	char *pi = r->path_info;
// 	pi++;
// 	int ret_code = DECLINED;
// 	mod_cpp::values_proxy vp = mod_cpp::get_snippet( pi );
// 	if ( vp ) {
// 		mod_cpp::html_snippet *snip = dynamic_cast<mod_cpp::html_snippet*>( &(*vp) );
// 		if ( snip ) {
// 			try {
// 				req << *snip;
// 				ret_code = OK;
// 			}
// 			catch ( ... ) {
// 				req << "Execption!\n";
// 			}
// 		}
// 	}
// 	return ret_code;
}

