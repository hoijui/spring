/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "StdAfx.h"
#include "mmgr.h"

#include "Team.h"
#include "TeamHandler.h"

#include "GlobalSynced.h"
#include "LogOutput.h"
#include "Game/PlayerHandler.h"
#include "Game/GameSetup.h"
#include "Game/Messages.h"
#include "GlobalUnsynced.h"
#include "Game/UI/LuaUI.h"
#include "Lua/LuaRules.h"
#include "Sim/Units/Unit.h"
#include "Sim/Units/UnitHandler.h"
#include "Sim/Units/UnitDef.h"
#include "ExternalAI/SkirmishAIHandler.h"
#include "EventHandler.h"
#include "GlobalUnsynced.h"
#include "creg/STL_List.h"
#include "creg/STL_Map.h"
#include "creg/STL_Set.h"
#include "NetProtocol.h"

CR_BIND(CTeam,);
CR_REG_METADATA(CTeam, (
// from CTeamBase
				CR_MEMBER(leader),
				CR_MEMBER(color),
				CR_MEMBER(handicap),
				CR_MEMBER(side),
				CR_MEMBER(startPos),
				CR_MEMBER(teamStartNum),
				CR_MEMBER(teamAllyteam),
//				CR_MEMBER(customValues),
// from CTeam
				CR_MEMBER(teamNum),
				CR_MEMBER(isDead),
				CR_MEMBER(gaia),
				CR_MEMBER(lineageRoot),
				CR_MEMBER(origColor),
				CR_MEMBER(units),
				CR_MEMBER(resource),
				CR_MEMBER(resourcePull),
				CR_MEMBER(prevResourcePull),
				CR_MEMBER(resourceIncome),
				CR_MEMBER(prevResourceIncome),
				CR_MEMBER(resourceExpense),
				CR_MEMBER(prevResourceExpense),
				CR_MEMBER(resourceUpkeep),
				CR_MEMBER(prevResourceUpkeep),
				CR_MEMBER(resourceStorage),
				CR_MEMBER(resourceShare),
				CR_MEMBER(delayedResourceShare),
				CR_MEMBER(resourceSent),
				CR_MEMBER(resourceReceived),
				//CR_MEMBER(currentStats),
				CR_MEMBER(nextHistoryEntry),
				CR_MEMBER(numCommanders),
				//CR_MEMBER(statHistory),
				CR_MEMBER(modParams),
				CR_MEMBER(modParamsMap),
				CR_RESERVED(64)
				));


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTeam::CTeam()
: isDead(false),
  gaia(false),
  lineageRoot(-1),
  resource(0),
  resourcePull(0),     prevResourcePull(0),
  resourceIncome(0),   prevResourceIncome(0),
  resourceExpense(0),  prevResourceExpense(0),
  resourceUpkeep(0),   prevResourceUpkeep(0),
  resourceStorage(1000000),
  resourceShare(0.99f),
  delayedResourceShare(0),
  resourceSent(0),
  resourceReceived(0),
  nextHistoryEntry(0),
  numCommanders(0)
{
	statHistory.push_back(TeamStatistics());
	currentStats = &statHistory.back();
}


CTeam::~CTeam()
{
}


bool CTeam::UseResource(int resourceId, float amount)
{
	if ((resource[resourceId] - (prevResourceUpkeep[resourceId] * 10)) >= amount) {
		resource[resourceId]        -= amount;
		resourceExpense[resourceId] += amount;
		return true;
	}
	return false;
}


bool CTeam::UseResourceUpkeep(int resourceId, float amount)
{
	if (resource[resourceId] >= amount) {
		resource[resourceId]        -= amount;
		resourceExpense[resourceId] += amount;
		resourceUpkeep[resourceId]  += amount;
		return true;
	}
	return false;
}


void CTeam::AddResource(int resourceId, float amount, bool hc)
{
	if (hc) { amount *= handicap; }
	resource[resourceId] += amount;
	resourceIncome[resourceId] += amount;
	if (resource[resourceId] > resourceStorage[resourceId]) {
		delayedResourceShare[resourceId] += resource[resourceId] - resourceStorage[resourceId];
		resource[resourceId] = resourceStorage[resourceId];
	}
}

void CTeam::GiveEverythingTo(const unsigned toTeam)
{
	CTeam* target = teamHandler->Team(toTeam);

	if (!target) {
		logOutput.Print("Team %i does not exist, can't give units", toTeam);
		return;
	}

	if (!luaRules || luaRules->AllowResourceTransfer(teamNum, toTeam, "m", metal)) {
		target->metal += metal;
		metal = 0;
	}
	if (!luaRules || luaRules->AllowResourceTransfer(teamNum, toTeam, "e", energy)) {
		target->energy += energy;
		energy = 0;
	}

	for (CUnitSet::iterator ui = units.begin(); ui != units.end(); ) {
		// must pass the normal checks, isDead, unit count restrictions, luaRules, etc...
		CUnitSet::iterator next = ui; ++next;
		(*ui)->ChangeTeam(toTeam, CUnit::ChangeGiven);
		ui = next;
	}

	Died();
}


void CTeam::Died()
{
	if (isDead)
		return;

	if (leader >= 0) {
		logOutput.Print(CMessages::Tr("Team%i(%s) is no more").c_str(),
		                teamNum, playerHandler->Player(leader)->name.c_str());
	} else {
		logOutput.Print(CMessages::Tr("Team%i is no more").c_str(), teamNum);
	}
	isDead = true;

	CSkirmishAIHandler::ids_t localTeamAIs = skirmishAIHandler.GetSkirmishAIsInTeam(teamNum, gu->myPlayerNum);
	for (CSkirmishAIHandler::ids_t::const_iterator ai = localTeamAIs.begin(); ai != localTeamAIs.end(); ++ai) {
		skirmishAIHandler.SetLocalSkirmishAIDieing(*ai, 2 /* = team died */);
	}

	// this message is not relayed to clients, it's only for the server
	net->Send(CBaseNetProtocol::Get().SendTeamDied(gu->myPlayerNum, teamNum));

	for (int a = 0; a < playerHandler->ActivePlayers(); ++a) {
		if (playerHandler->Player(a)->active && (playerHandler->Player(a)->team == teamNum)) {
			playerHandler->Player(a)->StartSpectating();
		}
	}

	CLuaUI::UpdateTeams();
	CPlayer::UpdateControlledTeams();
	eventHandler.TeamDied(teamNum);
}

void CTeam::StartposMessage(const float3& pos)
{
	startPos = pos;
}

void CTeam::operator=(const TeamBase& base)
{
	TeamBase::operator=(base);
}

void CTeam::ResetFrameVariables()
{
	for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
		prevResourcePull[r]     = resourcePull[r];
		prevResourceIncome[r]   = resourceIncome[r];
		prevResourceExpense[r]  = resourceExpense[r];
		prevResourceUpkeep[r]   = resourceUpkeep[r];

		resourcePull[r] = 0;
		resourceIncome[r] = 0;
		resourceExpense[r] = 0;
		resourceUpkeep[r] = 0;

		resourceSent[r] = 0;
		resourceReceived[r] = 0;
	}
}

void CTeam::SlowUpdate()
{
	currentStats->resourceProduced  += prevResourceIncome;
	currentStats->energyProduced += prevEnergyIncome;
	currentStats->resourceUsed  += prevResourceUpkeep + prevResourceExpense;
	currentStats->energyUsed += prevEnergyUpkeep + prevEnergyExpense;

	float eShare = 0.0f, mShare = 0.0f;
	for (int a = 0; a < teamHandler->ActiveTeams(); ++a) {
		if ((a != teamNum) && (teamHandler->AllyTeam(teamNum) == teamHandler->AllyTeam(a))) {
			CTeam* team = teamHandler->Team(a);
			eShare += std::max(0.0f, (team->energyStorage * 0.99f) - team->energy);
			mShare += std::max(0.0f, (team->resourceStorage  * 0.99f) - team->resource);
		}
	}

	resource += delayedResourceShare;
	energy += delayedEnergyShare;
	delayedResourceShare = 0;
	delayedEnergyShare = 0;

	const float eExcess = std::max(0.0f, energy - (energyStorage * energyShare));
	const float mExcess = std::max(0.0f, resource  - (resourceStorage  * resourceShare));

	float de = 0.0f, dm = 0.0f;
	if (eShare > 0.0f) {
		de = std::min(1.0f, eExcess/eShare);
	}
	if (mShare > 0.0f) {
		dm = std::min(1.0f, mExcess/mShare);
	}
	for (int a = 0; a < teamHandler->ActiveTeams(); ++a) {
		if ((a != teamNum) && (teamHandler->AllyTeam(teamNum) == teamHandler->AllyTeam(a))) {
			CTeam* team = teamHandler->Team(a);

			const float edif = std::max(0.0f, (team->energyStorage * 0.99f) - team->energy) * de;
			energy -= edif;
			energySent += edif;
			currentStats->energySent += edif;
			team->energy += edif;
			team->energyReceived += edif;
			team->currentStats->energyReceived += edif;

			const float mdif = std::max(0.0f, (team->metalStorage * 0.99f) - team->metal) * dm;
			metal -= mdif;
			metalSent += mdif;
			currentStats->metalSent += mdif;
			team->metal += mdif;
			team->metalReceived += mdif;
			team->currentStats->metalReceived += mdif;
		}
	}

	if (metal > metalStorage) {
		currentStats->metalExcess += (metal - metalStorage);
		metal = metalStorage;
	}
	if (energy > energyStorage) {
		currentStats->energyExcess += (energy - energyStorage);
		energy = energyStorage;
	}

	//! make sure the stats update is always in a SlowUpdate
	assert(((statsPeriod * GAME_SPEED) % TEAM_SLOWUPDATE_RATE) == 0);

	const int statsFrames = statsPeriod * GAME_SPEED;
	if (nextHistoryEntry <= gs->frameNum) {
		currentStats->frame = gs->frameNum;
		statHistory.push_back(*currentStats);
		currentStats = &statHistory.back();

		nextHistoryEntry = gs->frameNum + statsFrames;
		currentStats->frame = nextHistoryEntry;
	}

	/* Kill the player on 'com dies = game ends' games.  This can't be done in
	CTeam::CommanderDied anymore, because that function is called in
	CUnit::ChangeTeam(), hence it'd cause a random amount of the shared units
	to be killed if the commander is among them. Also, ".take" would kill all
	units once it transfered the commander. */
	if (gameSetup->gameMode == GameMode::ComEnd && numCommanders<=0 && !gaia){
		for(std::list<CUnit*>::iterator ui=uh->activeUnits.begin();ui!=uh->activeUnits.end();++ui){
			if ((*ui)->team==teamNum && !(*ui)->unitDef->isCommander) {
				(*ui)->KillUnit(true, false, NULL);
			}
		}
		// Set to 1 to prevent above loop from being done every update.
		numCommanders = 1;
	}
}


void CTeam::AddUnit(CUnit* unit,AddType type)
{
	units.insert(unit);
	switch (type) {
		case AddBuilt: {
			currentStats->unitsProduced++;
			break;
		}
		case AddGiven: {
			currentStats->unitsReceived++;
			break;
		}
		case AddCaptured: {
			currentStats->unitsCaptured++;
			break;
		}
	}
	if (unit->unitDef->isCommander) {
		numCommanders++;
	}
}


void CTeam::RemoveUnit(CUnit* unit,RemoveType type)
{
	units.erase(unit);
	switch (type) {
		case RemoveDied: {
			currentStats->unitsDied++;
			break;
		}
		case RemoveGiven: {
			currentStats->unitsSent++;
			break;
		}
		case RemoveCaptured: {
			currentStats->unitsOutCaptured++;
			break;
		}
	}

	if (units.empty() && !gaia) {
		Died();
	}
}


void CTeam::CommanderDied(CUnit* commander)
{
	assert(commander->unitDef->isCommander);
	--numCommanders;
}


void CTeam::LeftLineage(CUnit* unit)
{
	if (gameSetup->gameMode == GameMode::Lineage && unit->id == this->lineageRoot) {
		for (std::list<CUnit*>::iterator ui = uh->activeUnits.begin(); ui != uh->activeUnits.end(); ++ui) {
			if ((*ui)->lineage == this->teamNum) {
				(*ui)->KillUnit(true, false, NULL);
			}
		}
	}
}



std::string CTeam::GetControllerName() const {
	std::string s;

	// "Joe, AI: ABCAI 0.1 (nick: Killer), AI: DEFAI 1.2 (nick: Slayer), ..."
	if (this->leader >= 0) {
		const CPlayer* leadPlayer = playerHandler->Player(this->leader);

		if (leadPlayer->team != this->teamNum) {
			const CTeam*   realLeadPlayerTeam = teamHandler->Team(leadPlayer->team);
			const CPlayer* realLeadPlayer     = NULL;

			if (realLeadPlayerTeam->leader >= 0) {
				realLeadPlayer = playerHandler->Player(realLeadPlayerTeam->leader);
				s = realLeadPlayer->name;
			} else {
				s = "N/A"; // weird
			}
		} else {
			s = leadPlayer->name;
		}

		const CSkirmishAIHandler::ids_t& teamAIs = skirmishAIHandler.GetSkirmishAIsInTeam(this->teamNum);
		const int numTeamAIs = teamAIs.size();

		if (numTeamAIs > 0) {
			s += ", ";
		}

		int i = 0;
		for (CSkirmishAIHandler::ids_t::const_iterator ai = teamAIs.begin(); ai != teamAIs.end(); ++ai) {
			const SkirmishAIData* aiData = skirmishAIHandler.GetSkirmishAI(*ai);
			const std::string prefix = "AI: " + aiData->shortName + " " + aiData->version + " ";
			const std::string pstfix = "(nick: " + aiData->name + ")";

			s += (prefix + pstfix);
			i += 1;

			if (i < numTeamAIs) {
				s += ", ";
			}
		}
	} else {
		s = "Uncontrolled";
	}

	return s;
}
