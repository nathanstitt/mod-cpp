/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/parse_html_snippet.h"
#include "mod_cpp/chunks_text.h"
#include "mod_cpp/chunks_setvalues.h"
#include "mod_cpp/chunks_print.h"

#include <boost/tokenizer.hpp>

std::string
strip_beg_end_spaces( const std::string& str );

mod_cpp::value_map
split_values( const std::string& str );

mod_cpp::chunks::base*
get_command( const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end );

mod_cpp::chunks::base::storage_type
mod_cpp::parse_html_snippet( std::ifstream& file ){

	mod_cpp::chunks::base::storage_type chunks;
	bool in_command;
	std::string memory;
	char  lch,ch;
	lch = ' ';
	unsigned int line_number = 1;
	while ( file ){
		lch = ch;
		ch = file.get();

		if ( '\n' == ch ){
			++line_number;
		}

		if ( '<' == lch && '?' == ch ) {
			in_command = true;
			if ( memory.size() > 2 ) {
				memory.resize( memory.size() - 1 );
				chunks.push_back ( new mod_cpp::chunks::text( line_number, chunks.end(), memory ) );
			}
			memory.clear();
		}

		if ( '?' == lch && '>' == ch &&  true == in_command ) {
			in_command = false;
			if ( memory.size() > 2 ) {
				memory.resize( memory.size() - 1 );
				mod_cpp::chunks::base* chunk = get_command( memory, line_number, chunks.end() );
				if ( chunk ) {
					chunks.push_back ( chunk );
				} else {
					// FIXME need to do error handling here
				}
			}
			memory.clear();
		}


		memory += ch;


	}

	return chunks;
}


mod_cpp::chunks::base*
get_command( const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& it_end ){
	mod_cpp::chunks::base* ret_val = 0;	


	std::string::size_type begin =  command.find_first_not_of(" ");
	std::string::size_type end   =  command.find_first_of( ' ', begin );
	std::string command_type = command.substr( begin,end );
	std::string remainder = strip_beg_end_spaces( command.substr( end,command.length()+1 )  );

	if ( "setvalues" == command_type ) {
		ret_val = new mod_cpp::chunks::setvalues( line_number,  it_end, split_values( remainder  ) );
	} else if ( "print" == command_type ) {
		ret_val = new mod_cpp::chunks::print( line_number, it_end, remainder );
	}

	return ret_val;
}


mod_cpp::value_map
split_values( const std::string& str ) {
	mod_cpp::value_map vals;

	boost::escaped_list_separator<char> pair_sep( '\\',  ',', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > pairs_tok( str ,pair_sep );

	boost::escaped_list_separator<char> key_val_sep( '\\',  '=', '\"');

	for( boost::tokenizer< boost::escaped_list_separator<char> >::iterator pair = pairs_tok.begin();  pairs_tok.end() != pair; ++pair ){
		
		boost::tokenizer< boost::escaped_list_separator<char> > key_val_tok( *pair ,key_val_sep );
		boost::tokenizer< boost::escaped_list_separator<char> >::iterator key_val = key_val_tok.begin();

		std::string key;
		if ( key_val_tok.end() != key_val ) {
			key = *key_val;
		}
		++key_val;

		if ( key_val_tok.end() != ++key_val ) {
			vals.insert( key, *key_val );
		}

	}

	return vals;
}


std::string
strip_beg_end_spaces( const std::string& str ){
	return str.substr( str.find_first_not_of(" "), str.find_last_not_of(" ")+1 );
}
