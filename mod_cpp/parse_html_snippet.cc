/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/parse_html_snippet.h"
#include "mod_cpp/chunks.h"
#include <boost/lexical_cast.hpp>
#include <boost/tokenizer.hpp>
#include <iostream>
#include <stdexcept>

std::string
strip_beg_end_spaces( const std::string& str );

mod_cpp::values_proxy
split_values( const std::string& str );

mod_cpp::chunks::base*
get_command( const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end );

mod_cpp::chunks::base*
get_if_stmt(  const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end );

mod_cpp::chunks::base*
get_loop_stmt(  const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end );


bool
mod_cpp::parse_html_snippet( std::ifstream& file, mod_cpp::chunks::base::storage_type &chunks ){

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
				if ( '\n' == ch ){
					++line_number;
				}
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
					chunks.push_back
						( new mod_cpp::chunks::text( line_number, chunks.end(), "<b>[ an error occured while proccessing this directive ]</b>" ) );
				}
			}

			memory.clear();
			if ( file ) {
				ch = file.get();
				if ( '\n' == ch ){
					++line_number;
				}
			}
		}
		memory += ch;
	}

	if ( memory.size() > 1 ) {
		memory.resize( memory.size() - 1 );
		chunks.push_back ( new mod_cpp::chunks::text( line_number, chunks.end(), memory ) );
	}

	for ( mod_cpp::chunks::base::storage_type::iterator it = chunks.begin(); chunks.end() != it; ++it ){
		if ( ! (*it)->set_location(it) ){
			std::cerr << "chunk " << (*it)->identifier() <<  " on line " << (*it)->line_number() << " failed to accept it's location!" << std::endl;
		}
	}

	for ( mod_cpp::chunks::base::storage_type::reverse_iterator it = chunks.rbegin(); chunks.rend() != it; ++it ){
		if ( ! (*it)->is_valid() ) {
			std::cerr << "chunk " << (*it)->identifier() <<  " on line " << (*it)->line_number() << " isn't valid!" << std::endl;
		}
	}


	return chunks.size();
}



mod_cpp::chunks::base*
get_command( const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& it_end ){
	mod_cpp::chunks::base* ret_val = 0;	
	std::string::size_type begin,end;
	std::string command_type;
	if ( command[0] == ' ' ){
		begin = command.find_first_not_of(" ");
	} else {
		begin = 0;
	}

	for ( std::string::size_type i = begin ; i < command.size(); i++ ){
		if ( ' ' != command[i] ){
			command_type+=command[i];
		} else {
			end=i;
			break;
		}
	}

	std::string remainder;
	if ( end < command.length() ){
		remainder = strip_beg_end_spaces( command.substr( end+1,command.length()+1 )  );
	}

//  	std::string tmp = "|";
//  	tmp += command_type;
//  	tmp += "|";
//  	tmp += command;
//  	tmp += "|";
//  	tmp += "|";
//  	tmp += remainder;
//  	tmp += "|";
	//	return  new mod_cpp::chunks::text( line_number, it_end, tmp );

	if ( "setvalues" == command_type ) {
		ret_val = new mod_cpp::chunks::setvalues( line_number,  it_end, split_values( remainder  ) );
	} else if ( "print" == command_type ) {
		ret_val = new mod_cpp::chunks::print( line_number, it_end, remainder );
	} else if ( "if" == command_type ) {
		ret_val = get_if_stmt( remainder, line_number, it_end );
	} else if ( "endif" == command_type ) {
		ret_val = new mod_cpp::chunks::endif( line_number, it_end );
	} else if ( "loop" == command_type ) {
		ret_val = get_loop_stmt( remainder, line_number, it_end );
	} else if ( "endloop" == command_type ) {
		ret_val = new mod_cpp::chunks::endloop( line_number, it_end );
	} else if ( "include" == command_type ) {
		ret_val = new mod_cpp::chunks::include( line_number, it_end, remainder );
	} else if ( "debug" == command_type ) {
		ret_val = new mod_cpp::chunks::debug( line_number, it_end );
	} else {
		ret_val = new mod_cpp::chunks::text( line_number, it_end, "<b>[ unknown command ]</b>" );
	}

	return ret_val;
}



mod_cpp::values_proxy
split_values( const std::string& str ) {
	mod_cpp::values_proxy vals( new mod_cpp::value_map );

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
		if ( key_val_tok.end() != key_val ) {
			mod_cpp::values_proxy loc = mod_cpp::value_map::get_value( vals, key );
			if ( ! loc ){
				loc = mod_cpp::value_map::insert_value( vals, key );
			}
			loc->insert( *key_val );
		}
	}
	return vals;
}


std::string
strip_beg_end_spaces( const std::string& str ){
	std::string ret_val;
	if ( ! str.empty() ) {
		std::string::size_type begin,end;
		if ( str[0] == ' ' ){
			begin = str.find_first_not_of(" ");
		} else {
			begin = 0;
		}
		if ( str[ str.size() -1 ] == ' ' ){
			end = str.find_last_not_of(" ")+1;
		} else {
			end=str.size();
		}

		try {
			ret_val = str.substr( begin,end );
		}
		catch ( std::logic_error ) {
			ret_val = str;
		}
	}
	return ret_val;
}


mod_cpp::chunks::base*
get_if_stmt(  const std::string &str, unsigned int line_number, const mod_cpp::chunks::base::iterator& end ) {
	mod_cpp::chunks::base* ret_val = 0;

	boost::escaped_list_separator<char> sep( '\\',  ' ', '\"');
	boost::tokenizer<boost::escaped_list_separator<char> > tok(str,sep);
	boost::tokenizer<boost::escaped_list_separator<char> >::iterator word=tok.begin();
	if ( word == tok.end() ){
		return 0;
	}


	std::string name = *word;
	if ( tok.end() != ++word ) {
		std::string command = *word;
		if ( tok.end() != ++word ) {
			std::string value = *word;
			if ( "eq" == command ){
				ret_val = new mod_cpp::chunks::eq_ifstmt( line_number,end,name,value );
			}  else if ( "ne" == command ){
 				ret_val = new mod_cpp::chunks::ne_ifstmt( line_number,end,name,value );
 			} else if ( "gt" == command ){
 				ret_val = new mod_cpp::chunks::gt_ifstmt( line_number,end,name,value );
 			} else if ( "lt" == command ){
 				ret_val = new mod_cpp::chunks::lt_ifstmt( line_number,end,name,value );
 			}
		} else if ( "exists" == command ) {
			ret_val = new mod_cpp::chunks::exists_ifstmt( line_number,end,name );
		}  else if ( "not_exists" == command ) {
			ret_val = new mod_cpp::chunks::not_exists_ifstmt( line_number,end,name );
		}

	}
	return ret_val;	
}


mod_cpp::chunks::base*
get_loop_stmt(  const std::string &command, unsigned int line_number, const mod_cpp::chunks::base::iterator& end ){
	mod_cpp::chunks::base* ret_val = 0;
	boost::escaped_list_separator<char> sep( '\\',  ' ', '\"');
	boost::tokenizer<boost::escaped_list_separator<char> > tok(command,sep);
	boost::escaped_list_separator<char> key_val_sep( '\\',  '=', '\"');
	std::string name,value,limit;
	boost::tokenizer<boost::escaped_list_separator<char> >::iterator word=tok.begin();
	if ( tok.end() != word ) {
		boost::tokenizer<boost::escaped_list_separator<char> > key_val_tok(*word,key_val_sep);
		boost::tokenizer<boost::escaped_list_separator<char> >::iterator key_val_it = key_val_tok.begin();
		if (  key_val_it != key_val_tok.end() ){
			name=*key_val_it;
		}
		if (  ++key_val_it != key_val_tok.end() ){
			value=*key_val_it;
		}
	}

	if ( tok.end() != ++word ) {
		boost::tokenizer<boost::escaped_list_separator<char> > key_val_tok(*word,key_val_sep);
		boost::tokenizer<boost::escaped_list_separator<char> >::iterator key_val_it = key_val_tok.begin();
		
		if ( ( key_val_it != key_val_tok.end() ) && ( ++key_val_it != key_val_tok.end() ) ){
			limit=*key_val_it;
		}
	}
	if ( ! name.empty() && ! value.empty() ){
		if ( limit.empty() ){
			ret_val = new mod_cpp::chunks::loop( line_number,end,name,value,0 );
		} else {
			try {
				ret_val = new mod_cpp::chunks::loop( line_number,end,name,value, boost::lexical_cast<unsigned int>( limit ) );
			}
			catch( boost::bad_lexical_cast &) {
				ret_val = new mod_cpp::chunks::loop( line_number,end,name,value,0 );
			}
		}
		
	}
	return ret_val;
}
