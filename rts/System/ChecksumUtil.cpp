/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "ChecksumUtil.h"

#include <string.h>

bool checksumUtil_Validate(const char* checksumA, const char* checksumB) {

	bool accepted = false;

	if ((strlen(checksumA) == 0) || (strlen(checksumB) == 0)) {
		// checksum is empty or not defined
		accepted = false;
	} else if (checksumUtil_IsBlanco(checksumA)
			|| checksumUtil_IsBlanco(checksumB))
	{
		// perform no check for a match, just assume "ok"
		accepted = true;
	} else if (strcasecmp(checksumA, checksumB) == 0) {
		// checksums match
		accepted = true;
	}

	return accepted;
}

bool checksumUtil_IsBlanco(const char* checksum) {

	bool blanco;

	const size_t checksum_size = strlen(checksum);
	blanco = (checksum_size > 0);
	for (size_t c = 0; blanco && (c < checksum_size); ++c) {
		if (checksum[c] != '0') {
			blanco = false;
		}
	}

	return blanco;
}

const char* checksumUtil_GetBlanco() {
	return "0";
}

