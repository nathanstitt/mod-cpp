/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/apache_interface.h"
#include "mod_cpp/request.h"
#include "config.h"

#include <cppunit/ui/text/TestRunner.h>
#include <cppunit/TestResult.h> 
#include <cppunit/TestResultCollector.h>
#include <cppunit/TextOutputter.h>

int
mod_cpp_call_handler( request_rec *r ) {
	if ( strcmp(r->handler, "mod_cpp_call_handler") ) {
		return DECLINED;
	}

	char *tok_cntx;

	std::string server = ap_get_server_version();
	server += " (";
	server += PACKAGE;
	server += " ";
	server += VERSION;
	server += ")";
	apr_table_setn(r->headers_out, "Server", server.c_str() );

	char* top_lev_req = apr_strtok( r->path_info, "/", &tok_cntx);

	
	char *pa = r->path_info;
	pa++;

	mod_cpp::request req(r);


	req << r->path_info << ":" << pa << ":" << top_lev_req << "\n";

// 	CppUnit::TestResultCollector *result = new CppUnit::TestResultCollector;
// 	CppUnit::TextOutputter *outputter = new CppUnit::TextOutputter( result, req );

//  	CppUnit::TextUi::TestRunner runner( outputter );

// 	runner.run();


// 	req.dump();

	return OK;
}

