/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_text.h"


using namespace mod_cpp::chunks;


text::text( unsigned int line_number, const iterator& end, const std::string& text ) :
	base( line_number,end ),
	text_( text )
{

}


text::iterator
text::output( request& stream ){
	stream << text_;
	iterator temp = this->self();
	return  ++temp;
}

std::string
text::identifier() const {
	return "text";
}
