CLEANFILES = .libs/libmod_cpp.so *~

libmod_cpp_la_SOURCES = condition.cpp  exceptions.cpp  mutex.cpp  once.cpp  recursive_mutex.cpp  thread.cpp  threadmon.cpp  tss.cpp  xtime.cpp \
apache_interface.c \
decode_query_args.cc \
value_map.cc \
req_handler.cc \
functions.cc \
parameter.cc \
output_buffer.cc \
request.cc \
cookie.cc \
page_snippet.cc \
modules.cc \
values_proxy.cc \
request_values.cc \
html_snippet.cc \
parse_html_snippet.cc \
chunks_base.cc \
chunks_text.cc \
chunks_setvalues.cc \
chunks_print.cc \
chunks_debug.cc \
chunks_ifstmt.cc \
chunks_eq_ifstmt.cc \
chunks_ne_ifstmt.cc \
chunks_gt_ifstmt.cc \
chunks_lt_ifstmt.cc \
chunks_exists_ifstmt.cc \
chunks_not_exists_ifstmt.cc \
chunks_loop.cc \
chunks_endloop.cc \
chunks_endif.cc \
chunks_include.cc \
user.cc \
group.cc \
user_groups.cc \
permission.cc \
login.cc \
encode_decode.cc

libmod_cpp_la_LDFLAGS = -rdynamic -ltmplsql -lomnithread  -lstdc++ -lcppunit $(TMPLSQL_LIBS)

INCLUDES = -I@top_srcdir@

lib_LTLIBRARIES = libmod_cpp.la

make_so:
	@if test ! -L libmod_cpp.so ; then ln -s .libs/libmod_cpp.so . ; fi


