/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/page_snippet.h"


using namespace mod_cpp;

bool
page_snippet::add_snippet( const ptr& snippet,const std::list<parameter>& p ){
	children ch;
	ch.child = snippet;
	ch.parameters = p;
	children_.push_back( ch );
	return true;
}

void
page_snippet::output_yourself( request& req ) {
	req << "ouputing myself " << this << std::endl;
	this->output_children( req );
}

void
page_snippet::output_children( request& req ){
	
	for ( std::list<page_snippet::children>::const_iterator it = children_.begin();
	      it != children_.end(); it++ ){
		(*it).child->output_yourself( req );
	}
}

page_snippet::page_snippet(){

}

page_snippet::~page_snippet(){

}

