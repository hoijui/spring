/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "ChecksumUtil.h"

#include "Util.h"

#include <string>


bool ChecksumUtil::Validate(std::string checksumA, std::string checksumB) {

	bool accepted = false;

	StringToLowerInPlace(checksumA);
	StringToLowerInPlace(checksumB);

	if (checksumA.empty() || checksumB.empty()) {
		// checksum is empty or not defined
		accepted = false;
	} else if (IsBlanco(checksumA) || IsBlanco(checksumB)) {
		// perform no check for a match, just assume "ok"
		accepted = true;
	} else if (checksumA == checksumB) {
		// checksums match
		accepted = true;
	}

	return accepted;
}

bool ChecksumUtil::IsBlanco(const std::string& checksum) {
	return (!checksum.empty() &&
			(checksum.find_first_not_of("0") == std::string::npos));
}

const std::string& ChecksumUtil::GetBlanco() {

	static std::string BLANCO_CHECKSUM = "0";
	return BLANCO_CHECKSUM;
}

