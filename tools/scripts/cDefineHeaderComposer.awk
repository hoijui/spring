#!/usr/bin/awk -f
#
# This awk script prints out a C header, containign a define with custom name
# and value.
# The value can be specified either directly through the DEF_VALUE,
# or indirectly as the content of a file with DEF_VALUE_FILE.
#
# example:
#	awk -f thisFile.awk \
#		-v DEF_NAME=MY_DEFINE_NAME \
#		-v DEF_VALUE="foo bar" \
#		-v DEF_AS_STRING=1
#

BEGIN {
	# initialize things

	# These vars can be assigned externally, see the example in the file header.
	# Contains the name of the define to be replaced.
	if (!DEF_NAME) {
		DEF_NAME = "";
	}
	# Contains the absolute path to the file containing the value of the define.
	# @see DEF_VALUE
	if (!DEF_VALUE_FILE) {
		DEF_VALUE_FILE = "";
	}
	# Contains the value of the define.
	# Use either this or the above, DEF_VALUE_FILE has preceedence. 
	if (!DEF_VALUE) {
		DEF_VALUE = "";
	}
	# If true (!= 0), the value will be escaped as string.
	if (!DEF_AS_STRING) {
		DEF_AS_STRING = 0;
	}

	if (DEF_VALUE_FILE != "") {
		getline DEF_VALUE < DEF_VALUE_FILE
		close(DEF_VALUE_FILE);
	}

	printHeader();
	exit
}


# the next 3 functions are stolen from commons.awk

function printGPLHeader() {
	print("/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */");
}

function printGeneratedNoteHeader() {
	print("/* Note: This file is machine generated, do not edit directly! */");
}

function printCommentsHeader() {

	printGPLHeader();
	print("");
	printGeneratedNoteHeader();
}


function printHeader() {

	printCommentsHeader();
	print("");

	guardName = "_" DEF_NAME "_H";

	print("#ifndef   " guardName);
	print("#define   " guardName);
	print("");

	defValue = DEF_VALUE;
	if (DEF_AS_STRING) {
		defValue = "\"" defValue "\"";
	}

	print("#ifndef   " DEF_NAME);
	print("#define   " DEF_NAME " " defValue);
	print("#endif // ");

	print("");
	print("#endif // " guardName);
}

