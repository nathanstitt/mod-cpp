/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2001 Nathan Stitt
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_OUTPUT_BUFFER_
#define _MOD_CPP_OUTPUT_BUFFER_

#include <iostream>
#include <string>

class request_rec;

namespace mod_cpp {

	class request;

	class output_buffer
		: public std::streambuf {
		friend class request;
	public:

		//! if buffering output, send buffered output to browser immediatly
		unsigned int flush();
		
		//! if beffering output, clear buffer
		void reset();

		//! set whether or not to buffer output
		void set_buffered( bool val );

		//! is output being buffered?
		bool is_buffered() const;
	protected:
		int overflow(int c);
	private:
		output_buffer( request_rec* r, bool buffer = false );

		~output_buffer();

		request_rec *r_;
		std::string memory_;
		bool buffer_;
	};
}


#endif // _MOD_CPP_OUTPUT_BUFFER_
