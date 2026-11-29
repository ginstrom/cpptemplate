
#include "cpptempl.h"

#ifdef UNIT_TEST

#include <boost/test/unit_test.hpp>

#ifndef BOOST_TEST_MODULE
#define BOOST_TEST_MODULE cpptemplTests
#endif

#pragma warning( disable : 4996 ) // doesn't like wcstombs

#include "unit_testing.h"

using namespace std ;

BOOST_AUTO_TEST_SUITE( TestCppData )

	using namespace cpptempl ;
	
	// DataMap
	BOOST_AUTO_TEST_CASE(test_DataMap_getvalue)
	{
		data_map items ;
		data_ptr data(new DataMap(items)) ;
		BOOST_CHECK_THROW( data->getvalue(), TemplateException ) ;
	}
	BOOST_AUTO_TEST_CASE(test_DataMap_getlist_throws)
	{
		data_map items ;
		data_ptr data(new DataMap(items)) ;

		BOOST_CHECK_THROW( data->getlist(), TemplateException ) ;
	}
	BOOST_AUTO_TEST_CASE(test_DataMap_getitem_throws)
	{
		data_map items ;
		items["key"] = data_ptr(new DataValue("foo")) ;
		data_ptr data(new DataMap(items)) ;

		BOOST_CHECK_EQUAL( data->getmap()["key"]->getvalue(), "foo" ) ;
	}
	// DataList
	BOOST_AUTO_TEST_CASE(test_DataList_getvalue)
	{
		data_list items ;
		data_ptr data(new DataList(items)) ;

		BOOST_CHECK_THROW( data->getvalue(), TemplateException ) ;
	}
	BOOST_AUTO_TEST_CASE(test_DataList_getlist_throws)
	{
		data_list items ;
		items.push_back(make_data("bar")) ;
		data_ptr data(new DataList(items)) ;

		BOOST_CHECK_EQUAL( data->getlist().size(), 1u ) ;
	}
	BOOST_AUTO_TEST_CASE(test_DataList_getitem_throws)
	{
		data_list items ;
		data_ptr data(new DataList(items)) ;

		BOOST_CHECK_THROW( data->getmap(), TemplateException ) ;
	}
	// DataValue
	BOOST_AUTO_TEST_CASE(test_DataValue_getvalue)
	{
		data_ptr data(new DataValue("foo")) ;

		BOOST_CHECK_EQUAL( data->getvalue(), "foo" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_DataValue_getlist_throws)
	{
		data_ptr data(new DataValue("foo")) ;

		BOOST_CHECK_THROW( data->getlist(), TemplateException ) ;
	}
	BOOST_AUTO_TEST_CASE(test_DataValue_getitem_throws)
	{
		data_ptr data(new DataValue("foo")) ;

		BOOST_CHECK_THROW( data->getmap(), TemplateException ) ;
	}
BOOST_AUTO_TEST_SUITE_END()


BOOST_AUTO_TEST_SUITE( TestCppParseVal )

	using namespace cpptempl ;
	BOOST_AUTO_TEST_CASE(test_quoted)
	{
		data_map data ;
		data["foo"] = make_data("bar") ;
		data_ptr value = parse_val("\"foo\"", data) ;

		BOOST_CHECK_EQUAL( value->getvalue(), "foo" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_value)
	{
		data_map data ;
		data["foo"] = make_data("bar") ;
		data_ptr value = parse_val("foo", data) ;

		BOOST_CHECK_EQUAL( value->getvalue(), "bar" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_not_found)
	{
		data_map data ;
		data["foo"] = make_data("bar") ;
		data_ptr value = parse_val("kettle", data) ;

		BOOST_CHECK_EQUAL( value->getvalue(), "{$kettle}" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_not_found_dotted)
	{
		data_map data ;
		data["foo"] = make_data("bar") ;
		data_ptr value = parse_val("kettle.black", data) ;

		BOOST_CHECK_EQUAL( value->getvalue(), "{$kettle.black}" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_my_ax)
	{
		data_map data ;
		data["item"] = make_data("my ax") ;
		BOOST_CHECK_EQUAL( parse_val("item", data)->getvalue(), "my ax" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_list)
	{
		data_map data ;
		data_list items ;
		items.push_back(make_data("bar")) ;
		data["foo"] = data_ptr(new DataList(items)) ;
		data_ptr value = parse_val("foo", data) ;

		BOOST_CHECK_EQUAL( value->getlist().size(), 1u ) ;
	}
	BOOST_AUTO_TEST_CASE(test_dotted)
	{
		data_map data ;
		data_map subdata ;
		subdata["b"] = data_ptr(new DataValue("c")) ;
		data["a"] = data_ptr(new DataMap(subdata)) ;
		data_ptr value = parse_val("a.b", data) ;

		BOOST_CHECK_EQUAL( value->getvalue(), "c" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_double_dotted)
	{
		data_map data ;
		data_map sub_data ;
		data_map sub_sub_data ;
		sub_sub_data["c"] = data_ptr(new DataValue("d")) ;
		sub_data["b"] = data_ptr(new DataMap(sub_sub_data)) ;
		data["a"] = data_ptr(new DataMap(sub_data)) ;
		data_ptr value = parse_val("a.b.c", data) ;

		BOOST_CHECK_EQUAL( value->getvalue(), "d" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_dotted_to_list)
	{
		data_list friends ;
		friends.push_back(make_data("Bob")) ;
		data_map person ;
		person["friends"] = make_data(friends) ;
		data_map data ;
		data["person"] = make_data(person) ;
		data_ptr value = parse_val("person.friends", data) ;

		BOOST_CHECK_EQUAL( value->getlist().size(), 1u ) ;
	}
	BOOST_AUTO_TEST_CASE(test_dotted_to_dict_list)
	{
		data_map bob ;
		bob["name"] = make_data("Bob") ;
		data_map betty ;
		betty["name"] = make_data("Betty") ;
		data_list friends ;
		friends.push_back(make_data(bob)) ;
		friends.push_back(make_data(betty)) ;
		data_map person ;
		person["friends"] = make_data(friends) ;
		data_map data ;
		data["person"] = make_data(person) ;
		data_ptr value = parse_val("person.friends", data) ;

		BOOST_CHECK_EQUAL( value->getlist()[0]->getmap()["name"]->getvalue(), "Bob" ) ;
	}
BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE( TestCppToken )

	using namespace cpptempl ;

	// TokenVar
	BOOST_AUTO_TEST_CASE(TestTokenVarType)
	{
		TokenVar token("foo") ;
		BOOST_CHECK_EQUAL( token.gettype(), TOKEN_TYPE_VAR ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenVar)
	{
		token_ptr token(new TokenVar("foo")) ;
		data_map data ;
		data["foo"] = make_data("bar") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "bar" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenVarCantHaveChildren)
	{
		TokenVar token("foo") ;
		token_vector children ;
		BOOST_CHECK_THROW(token.set_children(children), TemplateException) ;
	}
	// TokenText
	BOOST_AUTO_TEST_CASE(TestTokenTextType)
	{
		TokenText token("foo") ;
		BOOST_CHECK_EQUAL( token.gettype(), TOKEN_TYPE_TEXT ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenText)
	{
		token_ptr token(new TokenText("foo")) ;
		data_map data ;
		data["foo"] = make_data("bar") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "foo" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenTextCantHaveChildrenSet)
	{
		TokenText token("foo") ;
		token_vector children ;
		BOOST_CHECK_THROW(token.set_children(children), TemplateException) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenTextCantHaveChildrenGet)
	{
		TokenText token("foo") ;
		token_vector children ;
		BOOST_CHECK_THROW(token.get_children(), TemplateException) ;
	}
	// TokenFor
	BOOST_AUTO_TEST_CASE(TestTokenForBadSyntax)
	{
		BOOST_CHECK_THROW(TokenFor token("foo"), TemplateException ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForType)
	{
		TokenFor token("for item in items") ;
		BOOST_CHECK_EQUAL( token.gettype(), TOKEN_TYPE_FOR ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForTextEmpty)
	{
		token_ptr token(new TokenFor("for item in items")) ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("first")); 
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( gettext(token, data), "" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForTextOneVar)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenFor("for item in items")) ;
		token->set_children(children) ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("first ")); 
		items.push_back(make_data("second ")); 
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( gettext(token, data), "first second " ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForTextOneVarLoop)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("loop.index"))) ;
		token_ptr token(new TokenFor("for item in items")) ;
		token->set_children(children) ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("first ")); 
		items.push_back(make_data("second ")); 
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( gettext(token, data), "12" ) ;
	}	
	BOOST_AUTO_TEST_CASE(TestTokenForLoopLength)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("loop.index"))) ;
		children.push_back(token_ptr(new TokenText("/"))) ;
		children.push_back(token_ptr(new TokenVar("loop.length"))) ;
		children.push_back(token_ptr(new TokenText(" "))) ;
		token_ptr token(new TokenFor("for item in items")) ;
		token->set_children(children) ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("a"));
		items.push_back(make_data("b"));
		items.push_back(make_data("c"));
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( gettext(token, data), "1/3 2/3 3/3 " ) ;
	}
	BOOST_AUTO_TEST_CASE(test_syntax_loop_length)
	{
		string text = "{% for item in items %}{% if loop.index == loop.length %}last:{% endif %}{$item} {% endfor %}" ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("a"));
		items.push_back(make_data("b"));
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( cpptempl::parse(text, data), "a last:b " ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForLoopTextVar)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("loop.index"))) ;
		children.push_back(token_ptr(new TokenText(". "))) ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		children.push_back(token_ptr(new TokenText(" "))) ;
		token_ptr token(new TokenFor("for item in items")) ;
		token->set_children(children) ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("first")); 
		items.push_back(make_data("second")); 
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( gettext(token, data), "1. first 2. second " ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForLoopTextVarDottedKeyAndVal)
	{
		TokenFor token("for friend in person.friends") ;
		BOOST_CHECK_EQUAL( token.m_key, "person.friends" ) ;
		BOOST_CHECK_EQUAL( token.m_val, "friend" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForLoopTextVarDotted)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("loop.index"))) ;
		children.push_back(token_ptr(new TokenText(". "))) ;
		children.push_back(token_ptr(new TokenVar("friend.name"))) ;
		children.push_back(token_ptr(new TokenText(" "))) ;
		token_ptr token(new TokenFor("for friend in person.friends")) ;
		token->set_children(children) ;

		data_map bob ;
		bob["name"] = make_data("Bob") ;
		data_map betty ;
		betty["name"] = make_data("Betty") ;
		data_list friends ;
		friends.push_back(make_data(bob)) ;
		friends.push_back(make_data(betty)) ;
		data_map person ;
		person["friends"] = make_data(friends) ;
		data_map data ;
		data["person"] = make_data(person) ;

		BOOST_CHECK_EQUAL( gettext(token, data), "1. Bob 2. Betty " ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenForTextOneText)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenText("{--}"))) ;
		token_ptr token(new TokenFor("for item in items")) ;
		token->set_children(children) ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("first ")); 
		items.push_back(make_data("second ")); 
		data["items"] = make_data(items) ;
		BOOST_CHECK_EQUAL( gettext(token, data), "{--}{--}" ) ;
	}

	//////////////////////////////////////////////////////////////////////////
	// TokenIf
	//////////////////////////////////////////////////////////////////////////

	BOOST_AUTO_TEST_CASE(TestTokenIfType)
	{
		TokenIf token("if items") ;
		BOOST_CHECK_EQUAL( token.gettype(), TOKEN_TYPE_IF ) ;
	}
	// if not empty
	BOOST_AUTO_TEST_CASE(TestTokenIfTrueText)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenText("{--}"))) ;
		token_ptr token(new TokenIf("if item")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "{--}" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenIfTrueVar)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenIf("if item")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "foo" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenIfFalse)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenText("{--}"))) ;
		token_ptr token(new TokenIf("if item")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "") ;
	}

	

	// ==
	BOOST_AUTO_TEST_CASE(TestTokenIfEqualsTrue)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenIf("if item == \"foo\"")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "foo" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenIfEqualsFalse)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenIf("if item == \"bar\"")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenIfEqualsTwoVarsTrue)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenIf("if item == foo")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("x") ;
		data["foo"] = make_data("x") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "x" ) ;
	}

	// !=
	BOOST_AUTO_TEST_CASE(TestTokenIfNotEqualsTrue)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenIf("if item != \"foo\"")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "" ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenIfNotEqualsFalse)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenVar("item"))) ;
		token_ptr token(new TokenIf("if item != \"bar\"")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "foo" ) ;
	}

	// not
	BOOST_AUTO_TEST_CASE(TestTokenIfNotTrueText)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenText("{--}"))) ;
		token_ptr token(new TokenIf("if not item")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("foo") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "") ;
	}

	BOOST_AUTO_TEST_CASE(TestTokenIfNotFalseText)
	{
		token_vector children ;
		children.push_back(token_ptr(new TokenText("{--}"))) ;
		token_ptr token(new TokenIf("if not item")) ;
		token->set_children(children) ;
		data_map data ;
		data["item"] = make_data("") ;
		BOOST_CHECK_EQUAL( gettext(token, data), "{--}") ;
	}

	// TokenEnd
	BOOST_AUTO_TEST_CASE(TestTokenEndFor)
	{
		TokenEnd token("endfor") ;
		BOOST_CHECK_EQUAL( token.gettype(), TOKEN_TYPE_ENDFOR ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenEndIf)
	{
		TokenEnd token("endif") ;
		BOOST_CHECK_EQUAL( token.gettype(), TOKEN_TYPE_ENDIF ) ;
	}
	BOOST_AUTO_TEST_CASE(TestTokenEndIfCantHaveChildren)
	{
		TokenEnd token("endif") ;
		token_vector children ;
		BOOST_CHECK_THROW(token.set_children(children), TemplateException) ;
	}
	BOOST_AUTO_TEST_CASE(test_throws_on_gettext)
	{
		data_map data ;
		token_ptr token(new TokenEnd("endif")) ;

		BOOST_CHECK_THROW(gettext(token, data), TemplateException) ;
	}
BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE( TestCppTokenize )

	using namespace cpptempl ;

	BOOST_AUTO_TEST_CASE(test_empty)
	{
		string text = "" ;
		token_vector tokens ;
		tokenize(text, tokens) ;

		BOOST_CHECK_EQUAL( 0u, tokens.size() ) ;
	}
	BOOST_AUTO_TEST_CASE(test_text_only)
	{
		string text = "blah blah blah" ;
		token_vector tokens ;
		tokenize(text, tokens) ;
		data_map data ;

		BOOST_CHECK_EQUAL( 1u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[0], data), "blah blah blah" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_brackets_no_var)
	{
		string text = "{foo}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;
		data_map data ;

		BOOST_CHECK_EQUAL( 2u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[0], data), "{" ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[1], data), "foo}" ) ;
	}
	BOOST_AUTO_TEST_CASE(test_ends_with_bracket)
	{
		string text = "blah blah blah{" ;
		token_vector tokens ;
		tokenize(text, tokens) ;
		data_map data ;

		BOOST_CHECK_EQUAL( 2u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[0], data), "blah blah blah" ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[1], data), "{" ) ;
	}
	// var
	BOOST_AUTO_TEST_CASE(test_var)
	{
		string text = "{$foo}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;
		data_map data ;
		data["foo"] = make_data("bar") ;

		BOOST_CHECK_EQUAL( 1u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[0], data), "bar" ) ;
	}
	// for
	BOOST_AUTO_TEST_CASE(test_for)
	{
		string text = "{% for item in items %}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;

		BOOST_CHECK_EQUAL( 1u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( tokens[0]->gettype(), TOKEN_TYPE_FOR ) ;
	}
	BOOST_AUTO_TEST_CASE(test_for_full)
	{
		string text = "{% for item in items %}{$item}{% endfor %}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;

		BOOST_CHECK_EQUAL( 3u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( tokens[0]->gettype(), TOKEN_TYPE_FOR ) ;
		BOOST_CHECK_EQUAL( tokens[1]->gettype(), TOKEN_TYPE_VAR ) ;
		BOOST_CHECK_EQUAL( tokens[2]->gettype(), TOKEN_TYPE_ENDFOR ) ;
	}
	BOOST_AUTO_TEST_CASE(test_for_full_with_text)
	{
		string text = "{% for item in items %}*{$item}*{% endfor %}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;
		data_map data ;
		data["item"] = make_data("my ax") ;

		BOOST_CHECK_EQUAL( 5u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( tokens[0]->gettype(), TOKEN_TYPE_FOR ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[1], data), "*" ) ;
		BOOST_CHECK_EQUAL( tokens[2]->gettype(), TOKEN_TYPE_VAR ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[2], data), "my ax" ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[3], data), "*" ) ;
		BOOST_CHECK_EQUAL( tokens[4]->gettype(), TOKEN_TYPE_ENDFOR ) ;
	}
	// if
	BOOST_AUTO_TEST_CASE(test_if)
	{
		string text = "{% if foo %}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;

		BOOST_CHECK_EQUAL( 1u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( tokens[0]->gettype(), TOKEN_TYPE_IF ) ;
	}
	BOOST_AUTO_TEST_CASE(test_if_full)
	{
		string text = "{% if item %}{$item}{% endif %}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;

		BOOST_CHECK_EQUAL( 3u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( tokens[0]->gettype(), TOKEN_TYPE_IF ) ;
		BOOST_CHECK_EQUAL( tokens[1]->gettype(), TOKEN_TYPE_VAR ) ;
		BOOST_CHECK_EQUAL( tokens[2]->gettype(), TOKEN_TYPE_ENDIF ) ;
	}
	BOOST_AUTO_TEST_CASE(test_if_full_with_text)
	{
		string text = "{% if item %}{{$item}}{% endif %}" ;
		token_vector tokens ;
		tokenize(text, tokens) ;
		data_map data ;
		data["item"] = make_data("my ax") ;

		BOOST_CHECK_EQUAL( 5u, tokens.size() ) ;
		BOOST_CHECK_EQUAL( tokens[0]->gettype(), TOKEN_TYPE_IF ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[1], data), "{" ) ;
		BOOST_CHECK_EQUAL( tokens[2]->gettype(), TOKEN_TYPE_VAR ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[2], data), "my ax" ) ;
		BOOST_CHECK_EQUAL( gettext(tokens[3], data), "}" ) ;
		BOOST_CHECK_EQUAL( tokens[4]->gettype(), TOKEN_TYPE_ENDIF ) ;
	}

BOOST_AUTO_TEST_SUITE_END()


BOOST_AUTO_TEST_SUITE( test_parse_tree )

	using namespace cpptempl ;

	token_ptr make_tt(string text)
	{
		return token_ptr(new TokenText(text)) ;
	}
	token_ptr make_for(string text)
	{
		return token_ptr(new TokenFor(text)) ;
	}
	token_ptr make_if(string text)
	{
		return token_ptr(new TokenIf(text)) ;
	}
	token_ptr make_endfor()
	{
		return token_ptr(new TokenEnd("endfor")) ;
	}
	token_ptr make_endif()
	{
		return token_ptr(new TokenEnd("endif")) ;
	}
	BOOST_AUTO_TEST_CASE(test_empty)
	{
		token_vector tokens ;
		token_vector tree ;
		parse_tree(tokens, tree) ;
		BOOST_CHECK_EQUAL( 0u, tree.size() ) ;
	}
	BOOST_AUTO_TEST_CASE(test_one)
	{
		token_vector tokens ;
		tokens.push_back(make_tt("foo")) ;
		token_vector tree ;
		parse_tree(tokens, tree) ;
		BOOST_CHECK_EQUAL( 1u, tree.size() ) ;
	}
	BOOST_AUTO_TEST_CASE(test_for)
	{
		token_vector tokens ;
		tokens.push_back(make_for("for item in items")) ;
		tokens.push_back(make_tt("foo")) ;
		tokens.push_back(make_endfor()) ;
		token_vector tree ;
		parse_tree(tokens, tree) ;
		BOOST_CHECK_EQUAL( 1u, tree.size() ) ;
		BOOST_CHECK_EQUAL( 1u, tree[0]->get_children().size()) ;
	}
	BOOST_AUTO_TEST_CASE(test_if)
	{
		token_vector tokens ;
		tokens.push_back(make_if("if insane")) ;
		tokens.push_back(make_tt("foo")) ;
		tokens.push_back(make_endif()) ;
		token_vector tree ;
		parse_tree(tokens, tree) ;
		BOOST_CHECK_EQUAL( 1u, tree.size() ) ;
		BOOST_CHECK_EQUAL( 1u, tree[0]->get_children().size()) ;
	}
BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(TestCppParse)

	using namespace cpptempl ;

	BOOST_AUTO_TEST_CASE(test_empty)
	{
		string text = "" ;
		data_map data ;
		string actual = parse(text, data) ;
		string expected = "" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_no_vars)
	{
		string text = "foo" ;
		data_map data ;
		string actual = parse(text, data) ;
		string expected = "foo" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_var)
	{
		string text = "{$foo}" ;
		data_map data ;
		data["foo"] = make_data("bar") ;
		string actual = parse(text, data) ;
		string expected = "bar" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_var_surrounded)
	{
		string text = "aaa{$foo}bbb" ;
		data_map data ;
		data["foo"] = make_data("---") ;
		string actual = parse(text, data) ;
		string expected = "aaa---bbb" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_for)
	{
		string text = "{% for item in items %}{$item}{% endfor %}" ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("0")) ;
		items.push_back(make_data("1")) ;
		data["items"] = make_data(items) ;
		string actual = parse(text, data) ;
		string expected = "01" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_if_false)
	{
		string text = "{% if item %}{$item}{% endif %}" ;
		data_map data ;
		data["item"] = make_data("") ;
		string actual = parse(text, data) ;
		string expected = "" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_if_true)
	{
		string text = "{% if item %}{$item}{% endif %}" ;
		data_map data ;
		data["item"] = make_data("foo") ;
		string actual = parse(text, data) ;
		string expected = "foo" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_nested_for)
	{
		string text = "{% for item in items %}{% for thing in things %}{$item}{$thing}{% endfor %}{% endfor %}" ;
		data_map data ;
		data_list items ;
		items.push_back(make_data("0")) ;
		items.push_back(make_data("1")) ;
		data["items"] = make_data(items) ;
		data_list things ;
		things.push_back(make_data("a")) ;
		things.push_back(make_data("b")) ;
		data["things"] = make_data(things) ;
		string actual = parse(text, data) ;
		string expected = "0a0b1a1b" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_nested_if_false)
	{
		string text = "{% if item %}{% if thing %}{$item}{$thing}{% endif %}{% endif %}" ;
		data_map data ;
		data["item"] = make_data("aaa") ;
		data["thing"] = make_data("") ;
		string actual = parse(text, data) ;
		string expected = "" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_nested_if_true)
	{
		string text = "{% if item %}{% if thing %}{$item}{$thing}{% endif %}{% endif %}" ;
		data_map data ;
		data["item"] = make_data("aaa") ;
		data["thing"] = make_data("bbb") ;
		string actual = parse(text, data) ;
		string expected = "aaabbb" ;
		BOOST_CHECK_EQUAL( expected, actual ) ;
	}
	BOOST_AUTO_TEST_CASE(test_usage_example)
	{
		string text = "{% if item %}{$item}{% endif %}\n"
			"{% if thing %}{$thing}{% endif %}" ;
		cpptempl::data_map data ;
		data["item"] = cpptempl::make_data("aaa") ;
		data["thing"] = cpptempl::make_data("bbb") ;

		string result = cpptempl::parse(text, data) ;

		string expected = "aaa\nbbb" ;
		BOOST_CHECK_EQUAL( result, expected ) ;
	}
	BOOST_AUTO_TEST_CASE(test_syntax_if)
	{
		string text = "{% if person.name == \"Bob\" %}Full name: Robert{% endif %}" ;
		data_map person ;
		person["name"] = make_data("Bob") ;
		person["occupation"] = make_data("Plumber") ;
		data_map data ;
		data["person"] = make_data(person) ;

		string result = cpptempl::parse(text, data) ;

		string expected = "Full name: Robert" ;
		BOOST_CHECK_EQUAL( result, expected ) ;
	}
	BOOST_AUTO_TEST_CASE(test_syntax_dotted)
	{
		string text = "{% for friend in person.friends %}"
			"{$loop.index}. {$friend.name} "
			"{% endfor %}" ;

		data_map bob ;
		bob["name"] = make_data("Bob") ;
		data_map betty ;
		betty["name"] = make_data("Betty") ;
		data_list friends ;
		friends.push_back(make_data(bob)) ;
		friends.push_back(make_data(betty)) ;
		data_map person ;
		person["friends"] = make_data(friends) ;
		data_map data ;
		data["person"] = make_data(person) ;

		string result = cpptempl::parse(text, data) ;

		string expected = "1. Bob 2. Betty " ;
		BOOST_CHECK_EQUAL( result, expected ) ;
	}
	BOOST_AUTO_TEST_CASE(test_example_okinawa)
	{
		// The text template
		string text = "I heart {$place}!" ;
		// Data to feed the template engine
		cpptempl::data_map data ;
		// {$place} => Okinawa
		data["place"] = cpptempl::make_data("Okinawa");
		// parse the template with the supplied data dictionary
		string result = cpptempl::parse(text, data) ;

		string expected = "I heart Okinawa!" ;
		BOOST_CHECK_EQUAL( result, expected ) ;
	}
	BOOST_AUTO_TEST_CASE(test_example_ul)
	{
		string text = "<h3>Locations</h3><ul>"
			"{% for place in places %}"
			"<li>{$place}</li>"
			"{% endfor %}"
			"</ul>" ;

		// Create the list of items
		cpptempl::data_list places;
		places.push_back(cpptempl::make_data("Okinawa"));
		places.push_back(cpptempl::make_data("San Francisco"));
		// Now set this in the data map
		cpptempl::data_map data ;
		data["places"] = cpptempl::make_data(places);
		// parse the template with the supplied data dictionary
		string result = cpptempl::parse(text, data) ;
		string expected = "<h3>Locations</h3><ul>"
			"<li>Okinawa</li>"
			"<li>San Francisco</li>"
			"</ul>" ;
		BOOST_CHECK_EQUAL(result, expected) ;
	}
BOOST_AUTO_TEST_SUITE_END()

#endif