
#ifndef __USER_COOKIE_H__
#define __USER_COOKIE_H__

#include "apr.h"
#include "apr_lib.h"
#include "apr_strings.h"

#define APR_WANT_STRFUNC
#include "apr_want.h"

#include "httpd.h"
#include "http_config.h"
#include "http_core.h"
#include "http_request.h"
#include "http_log.h"

#include "dlfcn.h"

#include <string>
#include <vector>

#include "mod_cpp/user.h"
#include "mod_cpp/request.h"

namespace mod_cpp {
	namespace  users{
		extern user_proxy get_current_user(  request_rec *r );
		extern bool login_user( request_rec *r, const user_proxy &user );
	}
}


#endif //  __USER_COOKIE_H__
