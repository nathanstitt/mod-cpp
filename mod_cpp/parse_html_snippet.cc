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
#include <iostream>

std::string
strip_beg_end_spaces( const std::string& str );

mod_cpp::value_map
split_values( const std::string& str );

mod_cpp::chunks::base*
get_command( const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end );

mod_cpp::chunks::base*
get_if_stmt(  const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end );

mod_cpp::chunks::base::storage_type
mod_cpp::parse_html_snippet( std::ifstream& file ){

	mod_cpp::chunks::base::storage_type chunks;
	bool in_command = false;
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

		if ( '<' == lch && '?' == ch && false == in_command ) {
			in_command = true;
			if ( memory.size() > 2 ) {
				memory.resize( memory.size() - 1 );
				chunks.push_back ( new mod_cpp::chunks::text( line_number, chunks.end(), memory ) );
			}
			memory.clear();
			if ( file ) {
				ch = file.get();
			}
		}

		if ( '?' == lch && '>' == ch && true == in_command ) {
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
			if ( file ) {
				ch = file.get();
			}
		}


		memory += ch;


	}

	if ( memory.size() > 1 ) {
		memory.resize( memory.size() - 1 );
		chunks.push_back ( new mod_cpp::chunks::text( line_number, chunks.end(), memory ) );
	}

	return chunks;
}

mod_cpp::chunks::base*
get_if_stmt(  const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end ) {

	return 0;
}


mod_cpp::chunks::base*
get_command( const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& it_end ){
	mod_cpp::chunks::base* ret_val = 0;	

	std::string::size_type begin =  command.find_first_not_of(" ");
	std::string::size_type end   =  command.find_first_of( ' ', begin )-1;
	std::string command_type = command.substr( begin,end );
	std::string remainder = strip_beg_end_spaces( command.substr( end+1,command.length()+1 )  );

// 	std::string tmp = "|";
// 	tmp += command_type;
// 	tmp += "|";
// 	tmp += command;
// 	tmp += "|";
// 	tmp += "|";
// 	tmp += remainder;
// 	tmp += "|";
// 	return  new mod_cpp::chunks::text( line_number, it_end, tmp );
 
	if ( "setvalues" == command_type ) {
		ret_val = new mod_cpp::chunks::setvalues( line_number,  it_end, split_values( remainder  ) );
	} else if ( "print" == command_type ) {
		ret_val = new mod_cpp::chunks::print( line_number, it_end, remainder );
	} else if ( "if" == command_type ) {
		ret_val = get_if_stmt( remainder, line_number, it_end );
	}

	return ret_val;
}



mod_cpp::value_map
split_values( const std::string& str ) {
	mod_cpp::value_map vals;

	std::cerr << std::endl << "Split Values: " << str << std::endl;

	boost::escaped_list_separator<char> pair_sep( '\\',  ',', '\"');
	boost::tokenizer< boost::escaped_list_separator<char> > pairs_tok( str ,pair_sep );

	boost::escaped_list_separator<char> key_val_sep( '\\',  '=', '\"');

	for( boost::tokenizer< boost::escaped_list_separator<char> >::iterator pair = pairs_tok.begin();  pairs_tok.end() != pair; ++pair ){
		
		std::cerr << "First pair " << *pair << std::endl;
		boost::tokenizer< boost::escaped_list_separator<char> > key_val_tok( *pair ,key_val_sep );

		boost::tokenizer< boost::escaped_list_separator<char> >::iterator key_val = key_val_tok.begin();

		std::string key;
		if ( key_val_tok.end() != key_val ) {
			key = *key_val;
		}
		++key_val;
		std::cerr << "     " << key << std::endl;

		if ( key_val_tok.end() != ++key_val ) {
			std::cerr << "     " << *key_val << std::endl;
			vals.insert( key, *key_val );
		}

	}


	for ( mod_cpp::value_map::iterator it = vals.begin(); it != vals.end(); ++it ){
		std::cerr << "     " << (*it).first << std::endl;		
	}

	return vals;
}


std::string
strip_beg_end_spaces( const std::string& str ){
	return str.substr( str.find_first_not_of(" "), str.find_last_not_of(" ") );
}
