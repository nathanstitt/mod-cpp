CLEANFILES = .libs/libmod_cpp.so *~

libmod_cpp_la_SOURCES = \
apache_interface.c \
req_handler.cc \
functions.cc \
parameter.cc \
output_buffer.cc \
request.cc \
page_snippet.cc \
modules.cc \
env_values.cc \
html_snippet.cc

libmod_cpp_la_LDFLAGS = -rdynamic -ltmplsql -lomnithread -lstdc++ -lcppunit

INCLUDES = -I@top_srcdir@

lib_LTLIBRARIES = libmod_cpp.la

make_so:
	@if test ! -L libmod_cpp.so ; then ln -s .libs/libmod_cpp.so . ; fi


