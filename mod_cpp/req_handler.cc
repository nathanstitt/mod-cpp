/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#include "mod_cpp/page_snippet.h"
#include "mod_cpp/apache_interface.h"
#include "mod_cpp/request.h"
#include "config.h"
#include "mod_cpp/modules.h"
#include "mod_cpp/values_proxy.h"
#include "mod_cpp/functions.h"
#include "mod_cpp/html_snippet.h"
#include "mod_cpp/exceptions.h"
#include "boost/lexical_cast.hpp"


static
void
handle_exception( const char* msg, request_rec *r ){
	ap_rputs("<html><head><title>This Page Does Not Exist ( no such page )</title></head><body bgcolor=\"oldlace\">",r);
	ap_rputs("<center><br><br><br><br><br><br><table bgcolor=yellow border=1 cellpadding=3><tr><td bgcolor=yellow>",r);
	ap_rputs("<center><font size=\"+3\">Error!</font></center><br><br><font size=\"+1\">",r);
	ap_rputs(msg,r);
	ap_rputs("</font></td></tr></table></center><!-- there are no hidden comments in this webpage --></body></html>\n",r);
}

int
mod_cpp_call_handler( request_rec *r ) {


	std::string server = ap_get_server_version();
	server += " (";
	server += PACKAGE;
	server += " ";
	server += VERSION;
	server += ")";
	apr_table_setn(r->headers_out, "Server", server.c_str() );

// 	if ( r->content_type && strcmp(r->content_type, "text/html") && strcmp(r->content_type, "text/plain") ) {
// 				std::cout << "NO HANDLE " << r->content_type << std::endl;
// 				ap_rputs( r->content_type, r );
// 		return DECLINED;
// 	}

 	mod_cpp::request req(r);

	mod_cpp::users::user_proxy u ( req.user() );

	mod_cpp::values_proxy vp;


// 	if ( u ) {
		char *pi = r->uri;
		pi++;
		vp = mod_cpp::get_snippet( pi );
// 	} else {
// 		vp = mod_cpp::get_snippet( "login" );
// 	}
	if ( vp ) {
		mod_cpp::page_snippet *snip = dynamic_cast<mod_cpp::page_snippet*>( &(*vp) );
		if ( snip ) {
			ap_set_content_type( r , "text/html" );
			try {
				req << *snip;
			}
			catch ( boost::bad_lexical_cast ) {
				handle_exception("bad lexical_cast", r );
			}
			catch ( mod_cpp::bad_dref ) {
				handle_exception("Bad Pointer Dereference", r );
			}
			catch ( std::logic_error ) {
				handle_exception("logic error",r );
			}
			catch ( std::exception ) {
				handle_exception("std exception",r );
			}
			catch ( ... ) {
				handle_exception("Unkown Exception!",r);
			}
		}
	} else {
		ap_set_content_type( r , "text/html" );
		req << "404 - NOT FOUND MATEY!";
		req << "Content Type: " << r->content_type;
		req.dump_node( mod_cpp::site_root() );
		return OK; //HTTP_NOT_FOUND;
	}

	return OK;
}

