#!/usr/bin/awk -f
#
# This awk script replaces a variable in the input text.
# The replacing value can be specified either directly through the VAR_VALUE,
# or indirectly as the content of a file with VAR_VALUE_FILE.
#
# input:
#	echo "My name is @@NAME@@." | \
#		awk -f thisFile.awk \
#			-v VAR_SEPARATOR=@@ \
#			-v VAR_NAME=NAME \
#			-v VAR_VALUE=FooBar
#
# output:
#	"My name is FooBar."
#

BEGIN {
	# initialize things

	# These vars can be assigned externally, see the example in the file header.
	# Variables are marked with this string before and after them, for example:
	# "My name is @@NAME@@."
	if (!VAR_SEPARATOR) {
		VAR_SEPARATOR = "@@";
	}
	# Contains the name of the variable to be replaced.
	if (!VAR_NAME) {
		VAR_NAME = "";
	}
	# Contains the absolute path to the file containing the value of the
	# variable to be replaced.
	# @see VAR_VALUE
	if (!VAR_VALUE_FILE) {
		VAR_VALUE_FILE = "";
	}
	# Contains the value of the variable to be replaced.
	# Use either this or the above, VAR_VALUE_FILE has preceedence. 
	if (!VAR_VALUE) {
		VAR_VALUE = "";
	}

	if (VAR_VALUE_FILE != "") {
		getline VAR_VALUE < VAR_VALUE_FILE
		close(VAR_VALUE_FILE);
	}

	# define the field splitter(-regex)
	FS = VAR_SEPARATOR;
}


# process each line
{
	line = "";

	if (VAR_NAME != "") {
		f = 0
		for (f = 1; f+1 <= NF; f++) {
			line = line $f;
			f++;
			varName = $f;
			if (varName == VAR_NAME) {
				line = line VAR_VALUE;
			} else {
				line = line VAR_SEPARATOR varName VAR_SEPARATOR;
			}
		}
		if (f == NF) {
			line = line $f;
		}
	} else {
		line = $0;
	}

	print(line);
}


END {
	# finalize things
}
