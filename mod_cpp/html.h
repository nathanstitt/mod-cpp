/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * $Id$ 
 * Copyright (C) 2002 Nathan Stitt  
 * See file COPYING for use and distribution permission.
 */

#ifndef _MOD_CPP_HTML_H_
#define _MOD_CPP_HTML_H_

namespace mod_cpp {
	struct style { 
		style( const char* str ) : str_(str) { }
		friend std::ostream &operator<<(std::ostream &str, style const &x) {    
			return str << x.str_;
		}
		const char* str_;
	};

	struct def : style {	def() : style("default") { } };

	struct admin : style { admin() : style("admin") { } };

	struct element {
		element( const char* str ) :
			str_(str)			
		{}
		friend std::ostream &operator<<(std::ostream &str, element const &x) {    
			return str << "<" << x.str_  << "\">";
		}
		const char *str_;
	};

	struct styled_element : element {
		styled_element( const char* str, style value=def() ) :
			element(str),
			style_(value)	
		{}
		friend std::ostream &operator<<(std::ostream &str, styled_element const &x) {    
			return str << "<" << x.str_ << " style=\"" <<  x.style_ <<  "\">";
		}
		style style_;
	};

	struct para : public styled_element { para( style value=def() ) : styled_element("para", value ) { } };
	struct hr : public styled_element { hr( style value=def() ) : styled_element("hr", value ) { } };
	struct div: public styled_element { div( style value=def() ) : styled_element("div", value ) { } };
	inline std::ostream &end_div(std::ostream &str) { return str << "</div>"; }
	struct tr: public styled_element { tr( style value=def() ) : styled_element("tr", value ) { } };
	inline std::ostream &end_tr(std::ostream &str) { return str << "</tr>"; }
	struct td: public styled_element { td( style value=def() ) : styled_element("td", value ) { } };
	inline std::ostream &end_td(std::ostream &str) { return str << "</td>"; }
	struct strong: public styled_element { strong( style value=def() ) : styled_element("strong", value ) { } };
	inline std::ostream &end_strong(std::ostream &str) { return str << "</strong>"; }

	struct table: public styled_element {
		table( int border=0,int cellpadding=0,int cellspacing=0, style value=def() ) : 
			styled_element("table", value ), 
			border_(border),
			cellpadding_(cellpadding),
			cellspacing_(cellspacing)
		{ }
	private:
		int border_;
		int cellpadding_;
		int cellspacing_;
		friend std::ostream &operator<< (std::ostream &str, table const &x) {
			return str << "<" 
				   << x.str_ 
				   << " style=\"" 
				   <<  x.style_ 
				   << "border=\"" 
				   << x.border_ 
				   << "\" cellspacing=\"" 
				   << x.cellpadding_
				   << "\" cellpadding=\"" 
				   << x.cellspacing_
				   << "\">";
		}
	};

	inline std::ostream &begin_title(std::ostream &str) { return str << "<title>"; }
	inline std::ostream &end_title(std::ostream &str) { return str << "</title>"; }
	inline std::ostream &br(std::ostream &str) { return str << "<br>"; }



}

#endif // _MOD_CPP_HTML_H_

// 	':html2'=>['h1'..'h6',qw/p br hr ol ul li dl dt dd menu code var strong em
// 			   tt u i b blockquote pre img a address cite samp dfn html head
// 			   base body Link nextid title meta kbd start_html end_html
// 			   input Select option comment charset escapeHTML/],
// 		':html3'=>[qw/div table caption th td TR Tr sup Sub strike applet Param 
// 			   embed basefont style span layer ilayer font frameset frame script small big/],
//                 ':html4'=>[qw/abbr acronym bdo col colgroup del fieldset iframe
//                             ins label legend noframes noscript object optgroup Q 
//                             thead tbody tfoot/], 
// 		':netscape'=>[qw/blink fontsize center/],
// 		':form'=>[qw/textfield textarea filefield password_field hidden checkbox checkbox_group 
// 			  submit reset defaults radio_group popup_menu button autoEscape
// 			  scrolling_list image_button start_form end_form startform endform
// 			  start_multipart_form end_multipart_form isindex tmpFileName uploadInfo URL_ENCODED MULTIPART/],
// 		':cgi'=>[qw/param upload path_info path_translated url self_url script_name cookie Dump
// 			 raw_cookie request_method query_string Accept user_agent remote_host content_type
// 			 remote_addr referer server_name server_software server_port server_protocol
// 			 virtual_host remote_ident auth_type http
// 			 save_parameters restore_parameters param_fetch
// 			 remote_user user_name header redirect import_names put 
// 			 Delete Delete_all url_param cgi_error/],
