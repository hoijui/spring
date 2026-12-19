/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef TEAM_H
#define TEAM_H

#include <string>
#include <vector>
#include <map>
#include <list>

#include "TeamBase.h"
#include "TeamStatistics.h"
#include "Sim/Units/UnitSet.h"
#include "ExternalAI/SkirmishAIKey.h"
#include "Lua/LuaRulesParams.h"

class CTeam : public TeamBase
{
	CR_DECLARE(CTeam);
public:
	CTeam();
	~CTeam();
private: //! cannot allow shallow copying of Teams, contains pointers
	CTeam(const CTeam &team) {}
	CTeam& operator=(const CTeam& team) { return *((CTeam*)NULL); }
public:

	/**
	 * This has to be called for every team before SlowUpdates start,
	 * otherwise values get overwritten.
	 */
	void ResetFrameVariables();
	void SlowUpdate();

	void AddResource(int resourceId, float amount, bool handicap = true);
	bool UseResource(int resourceId, float amount);
	bool UseResourceUpkeep(int resourceId, float amount);

	void GiveEverythingTo(const unsigned toTeam);

	void Died();

	void StartposMessage(const float3& pos);

	void operator=(const TeamBase& base);

	std::string GetControllerName() const;

	enum AddType {
		AddBuilt,
		AddCaptured,
		AddGiven
	};

	enum RemoveType {
		RemoveDied,
		RemoveCaptured,
		RemoveGiven
	};

	void AddUnit(CUnit* unit, AddType type);
	void RemoveUnit(CUnit* unit, RemoveType type);

	int teamNum;
	bool isDead;
	bool gaia;
	int lineageRoot;

	/// color info is unsynced
	unsigned char origColor[4];

	CUnitSet units;

	std::vector<SyncedFloat> resource;

	std::vector<float> resourcePull,    prevResourcePull;
	std::vector<float> resourceIncome,  prevResourceIncome;
	std::vector<float> resourceExpense, prevResourceExpense;
	std::vector<float> resourceUpkeep,  prevResourceUpkeep;

	std::vector<SyncedFloat> resourceStorage;

	std::vector<float> resourceShare;
	std::vector<SyncedFloat> delayedResourceShare; ///< excess that might be shared next SlowUpdate

	std::vector<float> resourceSent;
	std::vector<float> resourceReceived;

	/// in intervalls of this many seconds, statistics are updated
	static const int statsPeriod = 16;
	int nextHistoryEntry;
	TeamStatistics* currentStats;
	std::list<TeamStatistics> statHistory;
	typedef TeamStatistics Statistics; //! for easier access via CTeam::Statistics

	/// number of units with commander tag in team, if it reaches zero with cmd ends the team dies
	int numCommanders;

	void CommanderDied(CUnit* commander);
	void LeftLineage(CUnit* unit);

	/// mod controlled parameters
	LuaRulesParams::Params  modParams;
	LuaRulesParams::HashMap modParamsMap; /// name map for mod parameters
};

#endif /* TEAM_H */
