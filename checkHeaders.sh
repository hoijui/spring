#!/bin/sh

#find ./ -name "*~" -type f -print | xargs rm

WANTED_HEADER="/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */"

for f in $(find ./rts -name "*.c*")
do
   headLine=$(head -q -n 1 "$f")
	if [ "${headLine}" != "${WANTED_HEADER}" ]; then
		echo "${f}"
	fi
done

