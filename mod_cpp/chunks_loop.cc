/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_loop.h"
#include "mod_cpp/chunks_endloop.h"
#include <iostream>
#include <boost/lexical_cast.hpp>

using namespace mod_cpp::chunks;

loop::loop( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value, unsigned int count  ) :
	base( line_number, end ),
	name_( name ),
	value_( value ),
	count_(count),
	match_( 0 )
{

}

bool
loop::try_match( base *chunk ) {
	endloop* ch = dynamic_cast<endloop*>(chunk);
	if ( ch && ! match_ ){
		match_ = ch;
		return true;
	}
	return false;
}

bool
loop::is_valid() const {
	return match_;
}

loop::iterator
loop::output( request& stream ) {
	if ( ! this->is_valid() ){
		return this->end();
	}

	value_map::value_type value_tree = stream.values();

	iterator ret_val = match_->self();
	std::cout << "value: " << value_ << std::endl;
	value_map::value_type real_val = value_map::get_value(  value_tree , value_ );
	
	if ( real_val ){

		value_map::value_type alias = value_map::get_value( value_tree, name_ );
		if ( ! alias ){
			alias = value_map::insert_value( value_tree , name_ );
			alias->merge( real_val );
		}

		value_map::value_type count = value_map::get_value( value_tree, "loops."+name_+".count" );
		if ( ! count ) {
			count = value_map::insert_value( value_tree ,"loops."+name_+".count" );
		}

		unsigned int cur_count = 0;
		try {
			cur_count = boost::lexical_cast<unsigned int>( count->get_single_value() );
		}
		catch( boost::bad_lexical_cast &) { }


		if ( count_ && cur_count > count_ ) {
			ret_val = match_->self();
		}  else if ( cur_count < real_val->size() ) {
// 			alias->clear();
// 			value_map::iterator it = real_val->begin();
// 			value_map::iterator val;
// 			for ( unsigned int i = 0; i<= cur_count; ++i ){
// 				std::cout << "     " << (*it).first << std::endl;
// 				val = it;
// 				++it;
// 			}
// 			alias->insert( (*val).first,(*val).second );
			ret_val = this->self();
			++cur_count;
			try {
				count->set_single_value( boost::lexical_cast<std::string>( cur_count ) );
			}
			catch ( boost::bad_lexical_cast &) { }
		}
	}

	return ++ret_val;

}




std::string
loop::identifier() const{
	return ( "loop " + value_ );
}

