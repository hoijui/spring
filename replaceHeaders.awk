#!/bin/awk
#
# This awk script contains supports:
# * checking header consistency
# * enforceing header consistency
# The wanted header is read from a file
#
# use like this:
# 	awk -f headers.awk [additional-params]
# this should work with all flavours of AWK (eg. gawk, mawk, nawk, ...)
#

BEGIN {
	# initialize things
}


################################################################################
### BEGIN: Trim functions

# left trim: removes leading white spaces (at the beginning of a string)
function ltrim(str__common) { sub(/^[ \t]+/, "", str__common); return str__common; }

# right trim: removes trailing white spaces (at the end of a string)
function rtrim(str__common) { sub(/[ \t]+$/, "", str__common); return str__common; }

# trim: removes leading and trailing white spaces
# (at the beginning and the end of a string)
function trim(str__common) { return rtrim(ltrim(str__common)); }

# removes all white spaces from a string
function noSpaces(str__common) { gsub(/[ \t]/, "", str__common); return str__common; }

### END: Trim functions
################################################################################



################################################################################
### BEGIN: Misc functions

function printHeader(outFile__p) {
	print("/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */\n\n") >> outFile__p;
}

### END: Misc functions
################################################################################






END {
	# finalize things
}

