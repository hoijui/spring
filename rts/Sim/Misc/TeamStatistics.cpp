/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "TeamStatistics.h"

#include "Platform/byteorder.h"

#include <vector>

void TeamStatistics::swab()
{
	for (int r = 0; r < resourceUsed.size(); ++r) {
		resourceUsed[r]     = swabfloat(resourceUsed[r]);
		resourceProduced[r] = swabfloat(resourceProduced[r]);
		resourceExcess[r]   = swabfloat(resourceExcess[r]);
		resourceReceived[r] = swabfloat(resourceReceived[r]);
		resourceSent[r]     = swabfloat(resourceSent[r]);
	}
	damageDealt      = swabfloat(damageDealt);
	damageReceived   = swabfloat(damageReceived);
	unitsProduced    = swabdword(unitsProduced);
	unitsDied        = swabdword(unitsDied);
	unitsReceived    = swabdword(unitsReceived);
	unitsSent        = swabdword(unitsSent);
	unitsCaptured    = swabdword(unitsCaptured);
	unitsOutCaptured = swabdword(unitsOutCaptured);
	unitsKilled      = swabdword(unitsKilled);
}
