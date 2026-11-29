cpptempl
=================
This is a template engine for C++.

Copyright
==================
Author: Ryan Ginstrom
MIT License

Syntax
=================

Variables::

	{$variable_name}

Loops::

	{% for person in people %}Name: {$person.name}{% endfor %}

Inside a loop, the special ``loop`` variable has these attributes:

- ``loop.index``: the item number, counting from 1
- ``loop.index0``: the item number, counting from 0
- ``loop.length``: the number of items in the collection

Example::

	{% for person in people %}{$loop.index} of {$loop.length}: {$person.name}
	{% endfor %}

If::

	{% if person.name == "Bob" %}Full name: Robert{% endif %}


Usage
=======================

Define a template::

	string text = "{% if item %}{$item}{% endif %}\n"
		"{% if thing %}{$thing}{% endif %}" ;

Set up data::

	cpptempl::data_map data ;
	data["item"] = "aaa" ;
	data["thing"] = "bbb" ;

Parse the template and data::

	string result = cpptempl::parse(text, data) ;

Lists, nested maps
========================

Example::

	cpptempl::data_map person_data ;
	person_data["name"] = "Bob" ;
	person_data["occupation"] = "Plumber" ;

	cpptempl::data_map content ;
	content["person"] = person_data ;
	content["friends"].push_back("Alice") ;
	content["friends"].push_back("Bob") ;


Branches
========================

- ``master``: UTF-8 ``std::string`` throughout (since 5b1dd29).
- ``wide-string``: the last ``std::wstring`` version (4c5980c), plus later
  fixes. This is the version `Felix <https://github.com/ginstrom/felix-cat>`_ uses.

Building the tests
========================

The tests use Boost.Test. Compile ``cpptempl.cpp`` and ``cpptempl_test.cpp``
with ``UNIT_TEST`` defined, plus a file that defines ``BOOST_TEST_MODULE``
and includes ``<boost/test/included/unit_test.hpp>``. On Windows,
``cpptempl.cpp`` includes ``stdafx.h``; an empty one is fine.

History
========================

cpptempl started on Bitbucket (bitbucket.org/ginstrom/cpptemplate) in 2010.
That repository is gone; the code lived on in Martinho Fernandes's GitHub
mirror,
`rmartinho/cpptemplate <https://github.com/rmartinho/cpptemplate>`_, which
also contributed the switch to UTF-8. This repository continues from that
mirror, with its full history.
