#!/usr/bin/awk -f
#
# This awk script takes the output of md5sum as input, and outputs only the
# check-sum part of it, sorted in by ascending value. The input may be that of a
# single or of multiple files. The output will always use the UNIX new-line
# separators "\n". There will NOT be a new-line after the last checksum.
#
# input:
# 	99cff10c5a0462d59aa3de02bcf6ff3d  AISCommands.h
# 	862a1c5590f5c3231f08dce22c98dde3  AISEvents.h
# 	686ed23118c8bf7ad8b9b76d138f6d00  ELevelOfSupport.h
# 	26d599f78881f2c3a33131d39cad82c6  SAIInterfaceCallback.h
# 	92e2d85cc39a57cc7ba1b08e5ca7f8c2  SAIInterfaceLibrary.h
# 	c7f047c99265963affbdce39e2f577dc  SSkirmishAICallback.h
# 	82bc5c17fb84111fd8c3f7dcb35d6622  SSkirmishAILibrary.h
# 	1967276d8b527c8addffff3bc480646b  aidefines.h
#
# output:
#	1967276d8b527c8addffff3bc480646b
#	26d599f78881f2c3a33131d39cad82c6
#	686ed23118c8bf7ad8b9b76d138f6d00
#	82bc5c17fb84111fd8c3f7dcb35d6622
#	862a1c5590f5c3231f08dce22c98dde3
#	92e2d85cc39a57cc7ba1b08e5ca7f8c2
#	99cff10c5a0462d59aa3de02bcf6ff3d
#	c7f047c99265963affbdce39e2f577dc
#

BEGIN {
	# initialize things

	# define the field splitter(-regex)
	FS = "[ \t\r]+";

	# output record separator
	ORS="";

	ind_checkSum[0] = 0;
	checkSum_size = 0;
}


function printCheckSums() {

	for (i = 0 ; i < checkSum_size; i++) {
		if (i > 0) {
			print("\n");
		}
		print(ind_checkSum[i]);
	}
}


function sortCheckSums() {

	checkSum_temp = "";
	for (i = 1; i < checkSum_size; ++i) {
		for (j = i; ind_checkSum[j-1] > ind_checkSum[j]; --j) {
			checkSum_temp = ind_checkSum[j];
			ind_checkSum[j] = ind_checkSum[j-1];
			ind_checkSum[j-1] = checkSum_temp;
		}
	}
}


function saveCheckSum(sc_checkSum) {

	ind_checkSum[checkSum_size] = sc_checkSum;
	checkSum_size += 1;
}


# process each line
{
	if ($1 != "") {
		saveCheckSum($1);
	}
}


END {
	# finalize things
	sortCheckSums();
	printCheckSums();
}
