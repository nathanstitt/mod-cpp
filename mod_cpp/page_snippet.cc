/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/page_snippet.h"

using namespace mod_cpp;

std::ostream &
::operator << ( std::ostream& out_stream, mod_cpp::page_snippet& ps ){

	ps.output_yourself(out_stream);

	for ( std::list<page_snippet::children>::const_iterator it = ps.children_.begin();
	      it != ps.children_.end(); it++ ){
		out_stream << (*(*it).child);
	}
	return out_stream;
}

bool
page_snippet::add_snippet( const ptr& snippet,const std::list<parameter>& p ){
	children ch;
	ch.child = snippet;
	ch.parameters = p;
	children_.push_back( ch );
	return true;
}

void
page_snippet::output_yourself( std::ostream& out_stream ){

}

page_snippet::page_snippet(){

}

page_snippet::~page_snippet(){

}

