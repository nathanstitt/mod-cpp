CLEANFILES = .libs/libmod_cpp.so *~

libmod_cpp_la_SOURCES = \
apache_interface.c \
values.cc \
req_handler.cc \
functions.cc \
parameter.cc \
output_buffer.cc \
request.cc \
page_snippet.cc \
modules.cc \
values_proxy.cc \
request_values.cc \
html_snippet.cc \
chunks_base.cc \
chunks_setvalues.cc \
chunks_print.cc \
chunks_ifstmt.cc \
chunks_eq_ifstmt.cc \
chunks_ne_ifstmt.cc \
chunks_exec.cc

libmod_cpp_la_LDFLAGS = -rdynamic -ltmplsql -lomnithread -lstdc++ -lcppunit

INCLUDES = -I@top_srcdir@

lib_LTLIBRARIES = libmod_cpp.la

make_so:
	@if test ! -L libmod_cpp.so ; then ln -s .libs/libmod_cpp.so . ; fi


