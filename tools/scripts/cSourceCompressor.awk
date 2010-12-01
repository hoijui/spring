#!/usr/bin/awk -f
#
# This awk script simplifies C source files,
# for that they still look the same to a machine.
# It does:
# * remove comments
# * reduce multiple white-spaces to a single " "
# * leading and trailing white-spaces
# * remove empty lines
#
# The resulting files are suitable for comparing different versions
# of the same source file.
#
# Note: This simplification is far from perfect, but as it is now
#       It will not ever generate equal files for unequal code.
#       Though, the opposite is possible:
#       Different output files for logically equal files,
#       due to imperfect handling of comments, for example.
#

BEGIN {
	# initialize things

	# define the field splitter(-regex)
	FS = "[ \t\r]+";
}


function processLine() {

	removeComments();
	cleanWhiteSpaces();

	if (line != "") {
		print(line);
	}
}

function removeComments() {

	# look for end of multi-line comment "... */"
	if (insideMultiLineComment) {
		insideMultiLineComment = !sub(/^.*\*\//, "", line); # FIXME also too greedy
		if (insideMultiLineComment) {
			line = "";
		}
	}

	if (!insideMultiLineComment) {
		# look for in-line comments "/* ... */"
		gsub(/\/\*.*\*\//, "", line); # FIXME this is too greedy, will fail for muultiple of such comments in one row

		# remove end-of-line comment "// ..."
		sub(/\/\/.*$/, "", line);

		# remove multi-line comment start "/* ..."
		insideMultiLineComment = sub(/\/\*.*$/, "", line);
	}
}

function cleanWhiteSpaces() {

	# replace blocks of 1+ white-spaces (exluding new-line) with " "
	gsub(/[ \t\r]+/, " ", line); # FIXME this also replaces white space inside strings

	# remove leading white-space
	sub(/^[ \t\r]+/, "", line);

	# remove trailing white-space
	sub(/[ \t\r]+$/, "", line);
}


# process each line
{
	line = $0;

	processLine();
}


END {
	# finalize things
}
