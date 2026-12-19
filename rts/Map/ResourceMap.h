/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _RESOURCE_MAP_H
#define _RESOURCE_MAP_H

#include <vector>

#include "creg/creg_cond.h"
#include "Sim/Misc/GlobalConstants.h"

// Each square on resource map is a 2x2 square on normal map.
const float RESOURCE_MAP_SQUARE_SIZE = SQUARE_SIZE * 2;


class CResourceMap
{
	CR_DECLARE(CResourceMap);

public:
	/** Receiving a map over all resource, and creating a map over extraction. */
	CResourceMap(unsigned char* map, int sizeX, int sizeZ, float resourceScale);
	virtual ~CResourceMap(void);

	float GetResourceAmount(int x1, int z1, int x2, int z2);
	float GetResourceAmount(int x, int z);
	float GetMaxResourceAmount() const { return resourceScale; }
	float RequestExtraction(int x, int z, float toDepth);
	void  RemoveExtraction(int x, int z, float depth);

	unsigned char* resourceMap;
	unsigned char  resourcePal[768];
	std::vector<float> extractionMap;

	int GetSizeX() const { return sizeX; }
	int GetSizeZ() const { return sizeZ; }
	/// Scale in one axis (x and z) compared to the full resolution map
	int GetScale() const { return 16; }

protected:
	float resourceScale;
	int sizeX;
	int sizeZ;
};

#endif /* _RESOURCE_MAP_H */
