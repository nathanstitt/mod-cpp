
#ifndef __USER_COOKIE_H__
#define __USER_COOKIE_H__

#include <string>

#include "mod_cpp/user.h"
#include "mod_cpp/request.h"

#include "boost/shared_ptr.hpp"

namespace mod_cpp {
	namespace  users{
		class user;
		typedef boost::shared_ptr<user> user_proxy;

		extern user_proxy get_current_user(  request_rec *r );
		extern bool login_user( request_rec *r, const user_proxy &user );
		extern std::string get_cookie( request_rec *r );
	}
}


#endif //  __USER_COOKIE_H__
