dnl@synposis RSSH_CHECK_CORBA_ORB 
dnl
dnl set CORBA support for omniORB v3-pr2 or highter
dnl    ( http://www.uk.research.att.com/omniORB/omniORB.html)
dnl
dnl@author (C) Ruslan Shevchenko <Ruslan@Shevchenko.Kiev.UA>, 1999, 2000
dnl@id $Id$
dnl
AC_DEFUN([AM_CHECK_OMNITHREAD],[
AC_REQUIRE([AC_PROG_CXX])dnl
AC_REQUIRE([AC_PROG_CPP])dnl
AC_REQUIRE([AC_PROG_CXXCPP])dnl

AC_LANG_SAVE
AC_LANG_CPLUSPLUS

AC_CHECKING(for omnithread lib)

AC_CHECK_HEADER( omnithread.h, ,[ AC_MSG_ERROR( omnithread.h header file not found ) ] )


OMNI_LIBS="-lomnithread -lpthread"


LIBS="$OMNI_CFLAGS $OMNI_LIBS"

AC_CACHE_CHECK(for omnithread compilation,
    check_omnithreads,
    AC_TRY_LINK(
#include <omnithread.h>
,omni_mutex my_mutex,
                 check_omnithreads=yes,check_omnithreads=no)
)

AC_LANG_RESTORE

if  test  x$check_omnithreads != xyes
then
	AC_MSG_ERROR("unable to link with omnithreads - was omnthread lib created with the same compiler you are useing?")
	omni=no
fi



])dnl
