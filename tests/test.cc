/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "test.h"



#include <cppunit/ui/text/TestRunner.h>
#include <cppunit/TestResult.h> 
#include <cppunit/TestResultCollector.h>
#include <cppunit/TextOutputter.h>


mod_cpp::page_snippet*
test_harness(){

	test_runner *runner = new test_runner();

	return runner;
}


void
test_runner::output_yourself(  mod_cpp::request& req ) {
	req << "Testing\n";
	req.dump();

	req << "---------------------------------------------------\n";

 	CppUnit::TestResultCollector *result = new CppUnit::TestResultCollector;
 	CppUnit::TextOutputter *outputter = new CppUnit::TextOutputter( result, req );
  	CppUnit::TextUi::TestRunner runner( outputter );

	runner.run();

	req << "---------------------------------------------------\n";
}
