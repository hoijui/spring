/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _TEAM_STATISTICS_H_
#define _TEAM_STATISTICS_H_

#include "Platform/byteorder.h"

#include <vector>

#pragma pack(push, 1)

struct TeamStatistics
{
	TeamStatistics() {
		/*resourceUsed     = energyUsed     = 0.0f;
		resourceProduced = energyProduced = 0.0f;
		resourceExcess   = energyExcess   = 0.0f;
		resourceReceived = energyReceived = 0.0f;
		resourceSent     = energySent     = 0.0f;
		damageDealt   = damageReceived = 0.0f;
		unitsProduced    = 0;
		unitsDied        = 0;
		unitsReceived    = 0;
		unitsSent        = 0;
		unitsCaptured    = 0;
		unitsOutCaptured = 0;
		unitsKilled      = 0;
		frame            = 0;*/
		
		memset(this,0,sizeof(TeamStatistics));
	};

	int frame;

	std::vector<float> resourceUsed;
	std::vector<float> resourceProduced;
	std::vector<float> resourceExcess;
	std::vector<float> resourceReceived; ///< received from allies
	std::vector<float> resourceSent;     ///< sent to allies

	float damageDealt,   damageReceived; ///< Damage taken and dealt to enemy units

	int unitsProduced;
	int unitsDied;
	int unitsReceived;
	int unitsSent;
	/// units captured from enemy by us
	int unitsCaptured;
	/// units captured from us by enemy
	int unitsOutCaptured;
	/// how many enemy units have been killed by this teams units
	int unitsKilled;

	/// Change structure from host endian to little endian or vice versa.
	void swab();
};

#pragma pack(pop)

#endif // _TEAM_STATISTICS_H_
