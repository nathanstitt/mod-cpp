/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */


#include "mod_cpp/apache_interface.h"


extern const char* load_module( const char* name, const char* path_to_so );

int set_tmpl_dir( const char* );
int set_tmpl_cache_minutes( const char * );
void child_init();
void set_sql_username( const char* );
void set_sql_database( const char* );
void disable_caching( int value );
void cleanup_mess();
/*
 * This routine is called before the server processes the configuration
 * files.  There is no return value.
 */


static apr_status_t x_child_exit(void *data) {
	printf("Exiting\n");
	cleanup_mess();
	printf("Finis\n");

	return APR_SUCCESS;
}

static void x_child_init(apr_pool_t *p, server_rec *s) {
	printf("Child Init\n");
	child_init();
	printf("Child Init\n");
	apr_pool_cleanup_register(p, s, x_child_exit, x_child_exit);
	printf("Child Init\n");
}



static
void
mod_cpp_register_hooks( apr_pool_t * p) {
	printf("reg hooks\n");
	ap_hook_handler( mod_cpp_call_handler, NULL, NULL, APR_HOOK_MIDDLE );
	ap_hook_child_init( x_child_init, NULL, NULL, APR_HOOK_MIDDLE );
}


static
const char*
set_template_dir ( cmd_parms *parms, void *mconfig, const char *arg ) {
	printf("set tmpl dir\n");
	if ( set_tmpl_dir( arg ) ) {
		return NULL;
	} else {
		return "Unable to set template directory.  Are you sure the account the webserver runs under has read permission to the directory?";
	}
}

static
const char*
x_set_sql_username ( cmd_parms *parms, void *mconfig, const char *arg ) {
	printf("sql username\n");
	set_sql_username( arg );
	return NULL;
}


static
const char*
x_set_sql_database ( cmd_parms *parms, void *mconfig, const char *arg ) {
	printf("sql d\n");
	set_sql_database( arg );
	printf("sql d\n");
	return NULL;
}

static
const char *
x_disable_caching(cmd_parms *cmd, void *mconfig){
	printf("disable cache");
	disable_caching( 1 );
	return NULL;
}


static
const char*
set_tmpl_cache_time( cmd_parms *parms, void *mconfig, const char *arg ) {
	printf("cache time\n");
	if ( set_tmpl_cache_minutes( arg ) ) {
		return NULL;
	} else {
		return "Unable to set template cache time.  Are you sure you passed a numeric value?";
	}
}

static
const char*
add_handler(cmd_parms *cmd, void *config,
                               const char *name,
                               const char *path_to_so)
{
        return load_module( name, path_to_so );
}


static const
command_rec mod_cpp_cmds[] = {
	AP_INIT_TAKE1("mod_cpp_template_dir", set_template_dir, NULL, RSRC_CONF,"Set location templates are stored"),
	AP_INIT_NO_ARGS("mod_cpp_disable_caching",x_disable_caching, NULL, RSRC_CONF,"Disable mod_cpp from caching values where appropriate"),
	AP_INIT_TAKE1("mod_cpp_sql_database", x_set_sql_database, NULL, RSRC_CONF,"Set database to connect to"),
	AP_INIT_TAKE1("mod_cpp_sql_username", x_set_sql_username, NULL, RSRC_CONF,"Set user name to connect to database as"),
	AP_INIT_TAKE1("mod_cpp_tmpl_cache_minutes", set_tmpl_cache_time, NULL, RSRC_CONF,"Set number of minutes that templates should be cached"),
	AP_INIT_TAKE2("load_mod_cpp_handler", add_handler, NULL, RSRC_CONF,"Load mod_cpp handler module"),
	{NULL}
};


module AP_MODULE_DECLARE_DATA mod_cpp_module = {
	STANDARD20_MODULE_STUFF, 
	NULL,             	/* dir config creater */ 
	NULL,              	/* dir merger --- default is to override */
	NULL,      		/* server config */ 
	NULL,                   /* merge server configs */ 
	mod_cpp_cmds,  	       	/* command apr_table_t */
	mod_cpp_register_hooks  /* register hooks */  
};
