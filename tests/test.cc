/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "test.h"
#include "mod_cpp/html.h"
#include "config.h"

#include <cppunit/ui/text/TestRunner.h>
#include <cppunit/TestResult.h> 
#include <cppunit/TestResultCollector.h>
#include <cppunit/TextOutputter.h>


mod_cpp::values_proxy
test_harness(){
	test_runner *runner = new test_runner();
	return mod_cpp::values_proxy(runner);
}


void
test_runner::output_yourself(  mod_cpp::request& req ) {
	req << DOCTYPE_HTML_4_0S << "<html>\n" 
	    << mod_cpp::br 
	    << mod_cpp::begin_title
	    << PACKAGE << " " << VERSION << " information page"
	    << mod_cpp::end_title
	    << "\n"
	    << "<body bgcolor=\"white\">\n"
	    << "<strong>Test Harness</strong>" << std::endl;

	req.dump();

	req << "<p>"
	    << "---------------------------------------------------"
	    << "<p>";

 	CppUnit::TestResultCollector *result = new CppUnit::TestResultCollector;
 	CppUnit::TextOutputter *outputter = new CppUnit::TextOutputter( result, req );
  	CppUnit::TextUi::TestRunner runner( outputter );

	runner.run();

	req << "---------------------------------------------------\n"
	    << "</body></html>\n";
}
