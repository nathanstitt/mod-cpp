/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/page_snippet.h"


using namespace mod_cpp;

static values_proxy root_;

values_proxy&
page_snippet::root() {
	return root_;
}

bool
page_snippet::good() {
	return true;
}

void
page_snippet::output_yourself( request& req, value_map& vals ) {
	req << "ouputing myself two vals " << this << std::endl;
}

void
page_snippet::output_yourself( request& req ) {
	req << "ouputing myself one vals " << this << std::endl;
}

page_snippet*
page_snippet::new_value_type(){
	return new page_snippet;
}

page_snippet::page_snippet() {

}

page_snippet::~page_snippet(){

}

