/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "chunks_lt_ifstmt.h"
#include "boost/lexical_cast.hpp"

using namespace  mod_cpp::chunks;

lt_ifstmt::lt_ifstmt( unsigned int line_number, const iterator& end, const std::string& name, const std::string& value  ) :
	ifstmt( line_number,  end, name ),
	value_( boost::lexical_cast<unsigned int>( value ) )
{

}


lt_ifstmt::iterator
lt_ifstmt::output( request& stream ) {
	iterator ret_val = this->end();
	if ( this->is_valid() ) {
		ret_val = match_->self();
		values_proxy vars = value_map::get_value( stream.values(), name_ );
		if ( vars ) {
			for ( value_map::const_iterator it = vars->begin(); it != vars->end(); ++it ) {
				try {
					if (  boost::lexical_cast<unsigned int>( (*it).first ) < value_  ){
						ret_val = this->self();
						break;
					}
				}
				catch( boost::bad_lexical_cast &) { }
			}
		} 
	}
	return ++ret_val;

}




std::string
lt_ifstmt::identifier() const{
	std::string ret_val = name_;
	ret_val += " gt ";
	ret_val +=  boost::lexical_cast<std::string>(value_);
	return ret_val;	
}
