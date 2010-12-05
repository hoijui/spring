/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _CHECKSUM_UTIL_H
#define _CHECKSUM_UTIL_H

#include <string>

/**
 * Utilities to classify and compare checksums.
 */
class ChecksumUtil {
public:
	/**
	 * Evaluate if two checksums fit.
	 * @return true if they are equal or at least one of them is a blanco one
	 */
	static bool Validate(std::string checksumA, std::string checksumB);

	/**
	 * Returns true if a checksum is a blanco one.
	 * @return true if the checksum is not empty and consists only of '0' chars
	 */
	static bool IsBlanco(const std::string& checksum);

	/**
	 * Returns the standard blanco checksum.
	 */
	static const std::string& GetBlanco();
};

#endif // _CHECKSUM_UTIL_H
