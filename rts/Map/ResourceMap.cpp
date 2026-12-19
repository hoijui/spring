/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "StdAfx.h"
#include "mmgr.h"

#include "ResourceMap.h"
#include "ReadMap.h"
#include "ConfigHandler.h"

#include <vector>

CR_BIND(CResourceMap,(NULL, 0, 0, 0.0f));

CR_REG_METADATA(CResourceMap,(
				CR_MEMBER(extractionMap)
				));

CResourceMap::CResourceMap(unsigned char* map,
                     int _sizeX, int _sizeZ, float _resourceScale):
	resourceMap(map),
	resourceScale(_resourceScale),
	sizeX(_sizeX),
	sizeZ(_sizeZ)
{
	// Creating an empty map over extraction.
//	extractionMap = new float[sizeX * sizeZ];
	extractionMap.resize(sizeX * sizeZ, 0.0f);
//	int i;
//	for(i = 0; i < (sizeX * sizeZ); i++) {
//		extractionMap[i] = 0.0f;
//	}

	int whichPalette = configHandler->Get("ResourceMapPalette", 0);

	if (whichPalette == 1){
		/* Swap the green and blue channels. making resource go
		   black -> blue -> cyan,
		   rather than the usual black -> green -> cyan. */
		for (int a = 0; a < 256; ++a) {
			resourcePal[a * 3 + 0] = a;
			resourcePal[a * 3 + 1] = std::max(0, a * 2 - 255);
			resourcePal[a * 3 + 2] = std::min(255, a * 2);
		}
	}
	else {
		for(int a = 0; a < 256; ++a) {
			resourcePal[a * 3 + 0] = a;
			resourcePal[a * 3 + 1] = std::min(255, a * 2);
			resourcePal[a * 3 + 2] = std::max(0, a * 2 - 255);
		}
	}

}


/** Frees the memory used by maps. */
CResourceMap::~CResourceMap(void)
{
	delete[] resourceMap;
//	delete[] extractionMap;
}


static inline void ClampInt(int& var, int min, int maxPlusOne)
{
	if (var < min) {
		var = min;
	} else if (var >= maxPlusOne) {
		var = maxPlusOne - 1;
	}
}


/** Gives the amount of resource over an area. */
float CResourceMap::GetResourceAmount(int x1, int z1, int x2, int z2)
{
	ClampInt(x1, 0, sizeX);
	ClampInt(x2, 0, sizeX);
	ClampInt(z1, 0, sizeZ);
	ClampInt(z2, 0, sizeZ);

	float resource = 0.0f;
	int x, z;
	for (x = x1; x < x2; x++) {
		for (z = z1; z < z2; z++) {
			resource += resourceMap[(z * sizeX) + x];
		}
	}
	return resource * resourceScale;
}


/** Gives the amount of resource on a single square. */
float CResourceMap::GetResourceAmount(int x, int z)
{
	ClampInt(x, 0, sizeX);
	ClampInt(z, 0, sizeZ);

	return resourceMap[(z * sizeX) + x] * resourceScale;
}


/**
 * Makes a request for extracting resource from a given square.
 * If there is resource left to extract to the requested depth,
 * the amount available will be returned and the requested
 * depth will be sat as new extraction-depth on the extraction-map.
 * If the requested depth is greater than the current
 * extraction-depth 0.0 will be returned and nothing changed.
*/
float CResourceMap::RequestExtraction(int x, int z, float toDepth)
{
	ClampInt(x, 0, sizeX);
	ClampInt(z, 0, sizeZ);

	const float current = extractionMap[(z * sizeX) + x];

	if (toDepth <= current) {
		return 0.0f;
	}

	const float available = toDepth - current;

	extractionMap[(z * sizeX) + x] = toDepth;

	return available;
}


/**
 * When a extraction ends, the digged depth should be left
 * back to the extraction-map. To be available for other
 * extractors to use.
 */
void CResourceMap::RemoveExtraction(int x, int z, float depth)
{
	ClampInt(x, 0, sizeX);
	ClampInt(z, 0, sizeZ);

	extractionMap[(z * sizeX) + x] -= depth;
}

