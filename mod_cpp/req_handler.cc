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

static mod_cpp::html_snippet *snip = 0;

int
mod_cpp_call_handler( request_rec *r ) {


	std::string server = ap_get_server_version();
	server += " (";
	server += PACKAGE;
	server += " ";
	server += VERSION;
	server += ")";
	apr_table_setn(r->headers_out, "Server", server.c_str() );

	ap_rputs( "Here We Go.........\n", r );
	if ( ! snip ){
  		mod_cpp::html_snippet::value_type a = mod_cpp::get_html_snippet("out.html");
  		if ( a ){
  			snip = dynamic_cast<mod_cpp::html_snippet*>( &(*a) );
  		}
  	}

 	mod_cpp::request req(r);
 	req << *snip;
	
// 	//	snip.refresh();



// 	try {
// 		//		req.dump();
// 	}
// 	catch (	mod_cpp::values_proxy::bad_dref ) {
// 		req << "Caught bad pointer dereference\n";
// 	}

// // 	if ( strcmp(r->handler, "mod_cpp_call_handler") ) {
// // 		return DECLINED;
// // 	}



	return OK;
// 	char *pi = r->path_info;
// 	pi++;

// 	mod_cpp::page_snippet *ps = get_snippet( pi );

// 	int ret_code = DECLINED;
// 	try {
// 		if ( ps ){
// 			//req << *ps;
// 			ret_code = OK;
// 		}
// 	}

// 	catch ( ... ) {
// 		req << "Execption!\n";
// 	}
// 	return ret_code;
}

