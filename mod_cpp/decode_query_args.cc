/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/decode_query_args.h"


using namespace mod_cpp;

void
mod_cpp::decode_query_args( char *ch, std::string &memory, std::string& current_key, value_map::value_type &destination, char **leftovers ) {

	if ( *leftovers && strlen(ch) > 2 ) {
		char hexstr[2];
		char *tmp = *leftovers;
		tmp++;
		unsigned int i = 0;
		for ( ; i < strlen( tmp ); i++ ) {
			hexstr[ i ] = tmp[i];
		}

		for ( ; i < 2; ch++ ){
			hexstr[ i ] = *ch;
			++i;
		}
		memory += static_cast<char>( strtol(hexstr, NULL, 16) );
		free( *leftovers );
		*leftovers = 0;
	}


	// basic steps taken from: http://www.papillion.ne.us/~sthomas/cgi_in_c.html
	// I like this better than the examples given on chapter 11 of the Eagle book, as using that method
	// requires parsing the string more than once.
	for (  ; *ch; ch++ ){

		switch ( *ch ) {
			/* have we reached the end of the curent name? */
		case '=':
			if ( ! memory.empty() ) {
				current_key = memory;
				memory.clear();
			}
			break;

			/* have we reached the end of the value, and are switching to a new name? */
		case '&':
			if ( ! memory.empty() && ! current_key.empty()  ) {
				destination->insert( current_key,memory );
				current_key.clear();
				memory.clear();
			}
			break;
			/* Convert all + chars to space chars */
		case '+':
			memory += " ";
			break;

			/* Convert all %xy hex codes into ASCII chars */
		case '%':
			if ( strlen(ch) > 2 ) {
				ch++;
				char hexstr[2];
				hexstr[0] = *ch;
				ch++;
				hexstr[1] = *ch;
				/* Convert the hex to ASCII */
			        memory += static_cast<char>( strtol(hexstr, NULL, 16) );
			} else {
				*leftovers = strndup( ch, 3 );
			}
			break;

			/* Make an exact copy of anything else */
		default:
			memory +=  *ch;
			break;
		}
	}
}


void
mod_cpp::finish_query_args_decode(  std::string &memory, std::string& current_key, value_map::value_type &destination, char **leftovers ){

	if ( *leftovers ) {
		free( *leftovers );
		*leftovers = 0;
	}


	if ( ! memory.empty() && ! current_key.empty()  ) {
		destination->insert( current_key,memory );
	}
}



