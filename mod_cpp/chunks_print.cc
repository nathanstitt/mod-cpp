/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/chunks_print.h"
#include "mod_cpp/value_map.h"
#include "boost/lexical_cast.hpp"
using namespace mod_cpp::chunks;


print::print( unsigned int line_number, const iterator& end, const std::string& name ) :
	base( line_number,end ),
	name_( name )
{

}


print::iterator
print::output( request& stream  ){
	value_map::value_type vars;

	std::string::size_type dot = name_.find( "." );
	if ( std::string::npos == dot ) {
		vars = value_map::get_value( stream.values(), name_ );
	} else {
		std::string namer = "loops."+name_.substr(0, dot );
		vars =value_map::get_value( stream.values(),namer );
		if ( vars ){
			value_map::value_type count = value_map::get_value( stream.values(), "loops."+name_+".count" );
			if ( count ) {
				unsigned int cur_count = 0;
				try {
					cur_count = boost::lexical_cast<unsigned int>( count->get_single_value() );
				}
				catch( boost::bad_lexical_cast &) { }
				
				if ( cur_count ){
					value_map::iterator it = vars->begin();
					value_map::iterator val;
					for ( unsigned int i = 0; i<= cur_count; ++i ){
						val = it;
						++it;
					}
					vars = (*it).second;//stream << (*it).first;
				} else {
					stream << "1 NO COUNT\n";
				}

			} else {
				stream << "loops." << name_ << ".count" << "2 NO COUNT\n";
			}

		} else {
			stream << "Didn't find " << namer << std::endl;
		}
	}
	if ( vars ) {
		stream << vars->get_single_value();
	}
	iterator temp = this->self();
	return  ++temp;




}


std::string
print::identifier() const {
	std::string ret_val = "print ";
	ret_val += name_;
	return ret_val;	
}


