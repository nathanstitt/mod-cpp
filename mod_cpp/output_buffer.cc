/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Nathan Stitt
 * See file COPYING for use and distribution permission.  
 */


#include "mod_cpp/output_buffer.h"
#include "http_protocol.h"

using namespace mod_cpp;

output_buffer::output_buffer(  request_rec* r, bool buffer ) : 
	r_(r),
	buffer_(buffer)
{

}


output_buffer::~output_buffer() {

}


unsigned int
output_buffer::flush() {
	int ret_val = 0;
	ret_val = ap_rputs( memory_.c_str(), r_ );
	if ( -1 != ret_val ) {
		memory_ = "";
	}
	return ret_val;
}


void
output_buffer::reset(){
	memory_ = "";
}


void
output_buffer::set_buffered ( bool val ){
	if ( buffer_ && ! val )
		this->flush();
	buffer_ = val;
}

bool
output_buffer::is_buffered() const{
	return buffer_;
}

int
output_buffer::overflow(int c) {
	if (buffer_) {
		memory_ += static_cast<char>(c);
	} else {
		ap_rputc( static_cast<char>(c),r_ );
	}
	return c;
}


