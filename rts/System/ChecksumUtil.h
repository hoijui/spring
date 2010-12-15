/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _CHECKSUM_UTIL_H
#define _CHECKSUM_UTIL_H

/*
 * Utilities to classify and compare checksums.
 */

/**
 * Evaluate if two checksums fit.
 * @return true if they are equal or at least one of them is a blanco one
 */
bool checksumUtil_Validate(const char* checksumA, const char* checksumB);

/**
 * Returns true if a checksum is a blanco one.
 * @return true if the checksum is not empty and consists only of '0' chars
 */
bool checksumUtil_IsBlanco(const char* checksum);

/**
 * Returns the standard blanco checksum.
 */
const char* checksumUtil_GetBlanco();

#endif // _CHECKSUM_UTIL_H
