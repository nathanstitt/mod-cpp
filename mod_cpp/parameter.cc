/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Alliance Medical. Created by Nathan Stitt  
 */


#include "parameter.h"

using namespace mod_cpp;
 
parameter::parameter( const std::string& name ) :
	name_(name)
{
	
}

std::string
parameter::name() const {
	return name_;
}

int
parameter::num_vals() const {
	return vals_.size();
}

void
parameter::add_value( const std::string& value ){
	vals_.push_back(value);
}

parameter::iterator
parameter::end() const {
	return vals_.end();
}

parameter::iterator
parameter::begin() const {
	return vals_.begin();
};
