/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "StdAfx.h"
#include "mmgr.h"

#include "TooltipConsole.h"
#include "MouseHandler.h"
#include "Rendering/GL/myGL.h"
#include "Rendering/glFont.h"
#include "Game/PlayerHandler.h"
#include "Map/Ground.h"
#include "Map/MapDamage.h"
#include "Map/MapInfo.h"
#include "Map/ResourceMap.h"
#include "Map/ReadMap.h"
#include "Sim/Features/Feature.h"
#include "Sim/Features/FeatureDef.h"
#include "Sim/Misc/LosHandler.h"
#include "Sim/Misc/TeamHandler.h"
#include "Sim/Misc/ResourceHandler.h"
#include "Sim/Misc/Wind.h"
#include "Sim/Units/Unit.h"
#include "Sim/Units/UnitHandler.h"
#include "EventHandler.h"
#include "ConfigHandler.h"
#include "Util.h"

#include <vector>

CTooltipConsole* tooltip = 0;


CTooltipConsole::CTooltipConsole(void) : disabled(false)
{
	const std::string geo = configHandler->GetString("TooltipGeometry",
	                                                "0.0 0.0 0.41 0.1");
	const int vars = sscanf(geo.c_str(), "%f %f %f %f", &x, &y, &w, &h);
	if (vars != 4) {
		x = 0.00f;
		y = 0.00f;
		w = 0.41f;
		h = 0.10f;
	}

	outFont = !!configHandler->Get("TooltipOutlineFont", 1);
}


CTooltipConsole::~CTooltipConsole(void)
{
}


void CTooltipConsole::Draw(void)
{
	if (disabled) {
		return;
	}

	const std::string& s = mouse->GetCurrentTooltip();

	glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	if (!outFont) {
		glColor4f(0.2f, 0.2f, 0.2f, CInputReceiver::guiAlpha);
		glRectf(x, y, (x + w), (y + h));
	}

	const float fontSize   = (h * gu->viewSizeY) * (smallFont->GetLineHeight() / 5.75f);

	float curX = x + 0.01f;
	float curY = y + h - 0.5f * fontSize * smallFont->GetLineHeight() / gu->viewSizeY;
	glColor4f(1.0f, 1.0f, 1.0f, 0.8f);

	smallFont->Begin();
	smallFont->SetColors(); //default

	if (outFont) {
		smallFont->glPrint(curX, curY, fontSize, FONT_ASCENDER | FONT_OUTLINE | FONT_NORM, s);
	} else {
		smallFont->glPrint(curX, curY, fontSize, FONT_ASCENDER | FONT_NORM, s);
	}

	smallFont->End();
}


bool CTooltipConsole::IsAbove(int x,int y)
{
	if (disabled) {
		return false;
	}

	const float mx = MouseX(x);
	const float my = MouseY(y);

	return ((mx > (x + 0.01f)) && (mx < (x + w)) &&
	        (my > (y + 0.01f)) && (my < (y + h)));
}


/******************************************************************************/

#define RED       "\xff\xff\x50\x01"
#define BLUE      "\xff\xd3\xdb\xff"
#define GREEN     "\xff\x50\xff\x50"
#define GREY      "\xff\x90\x90\x90"
#define DARKBLUE  "\xff\xc0\xc0\xff"


static void GetDecoyResources(const CUnit* unit,
                              std::vector<float>& rMake,
                              std::vector<float>& rUse)
{
	for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
		rMake[r] = rUse[r] = 0.0f;
	}
	const UnitDef* rd = unit->unitDef;;
	const UnitDef* ud = rd->decoyDef;
	if (ud == NULL) {
		return;
	}

	for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
		rMake[r] += ud->makeResource[r];
		if (ud->tidalGenerator[r] > 0.0f) {
			rMake[r] += (ud->tidalGenerator[r] * mapInfo->map.tidalStrength);
		}
	}

	bool active;
	if (rd->onoffable && ud->onoffable) {
		active = unit->activated;
	} else {
		active = ud->activateWhenBuilt;
	}

	if (active) {
		for (size_t rFrom = 0; rFrom < resourceHandler->GetNumResources(); ++rFrom) {
			for (size_t rTo = 0; rTo < resourceHandler->GetNumResources(); ++rTo) {
				rMake[rTo] += ud->convertResource[rFrom][rTo];
			}
		}
		for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
			if (ud->extractsResource[r] > 0.0f) {
				if (rd->extractsResource[r] > 0.0f) {
					rMake[r] += unit->resourceExtract[r] * (ud->extractsResource[r] / rd->extractsResource[r]);
				}
			}
			rUse[r] += ud->resourceUpkeep[r];

			if (ud->windGenerator[r] > 0.0f) {
				if (wind.GetCurrentStrength() > ud->windGenerator[r]) {
					rMake[r] += ud->windGenerator[r];
				} else {
					rMake[r] += wind.GetCurrentStrength();
				}
			}
			rUse[r] += ud->resourceUpkeep[r];
		}
	}
}


float CTooltipConsole::CalculateCost(const UnitDef* unitDef) {

	float cost;

	for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
		cost += unitDef->resourceCost[r] * resourceHandler->GetResource(r)->normalizationFactor;
	}

	return cost;
}

std::string CTooltipConsole::MakeUnitString(const CUnit* unit)
{
	string custom = eventHandler.WorldTooltip(unit, NULL, NULL);
	if (!custom.empty()) {
		return custom;
	}

	std::string s;

	const bool enemyUnit = (teamHandler->AllyTeam(unit->team) != gu->myAllyTeam) &&
	                       !gu->spectatingFullView;

	const UnitDef* unitDef = unit->unitDef;
	const UnitDef* decoyDef = enemyUnit ? unitDef->decoyDef : NULL;
	const UnitDef* effectiveDef =
		!enemyUnit ? unitDef : (decoyDef ? decoyDef : unitDef);
	const CTeam* team = NULL;

	// don't show the unit type if it is not known
	const unsigned short losStatus = unit->losStatus[gu->myAllyTeam];
	const unsigned short prevMask = (LOS_PREVLOS | LOS_CONTRADAR);
	if (enemyUnit &&
	    !(losStatus & LOS_INLOS) &&
	    ((losStatus & prevMask) != prevMask)) {
		return "Enemy unit";
	}


	// show the player name instead of unit name if it has FBI tag showPlayerName
	if (effectiveDef->showPlayerName) {
		team = teamHandler->Team(unit->team);
		s = team->GetControllerName();
	} else {
		if (!decoyDef) {
			s = unit->tooltip;
		} else {
			s = decoyDef->humanName + " - " + decoyDef->tooltip;
		}
	}


	// don't show the unit health and other info if it has
	// the FBI tag hideDamage and is not on our ally team or
	// is not in LOS
	if (!enemyUnit || (!effectiveDef->hideDamage && (losStatus & LOS_INLOS))) {
		if (!decoyDef) {
			const float cost = CalculateCost(unitDef);
			s += MakeUnitStatsString(
						 unit->health, unit->maxHealth,
						 unit->currentFuel, unitDef->maxFuel,
						 unit->experience, cost, unit->maxRange,
						 unit->resourceMake,  unit->resourceUse);
		} else {
			// display adjusted decoy stats
			const float cost = CalculateCost(decoyDef);
			const float healthScale = (decoyDef->health / unitDef->health);
			float fuelScale;
			if (unitDef->maxFuel > 0.0f) {
				fuelScale = (decoyDef->maxFuel / unitDef->maxFuel);
			} else {
				fuelScale = 0.0f;
			}

			// get the adjusted resource stats
			std::vector<float> resourceMake, resourceUse;
			GetDecoyResources(unit, resourceMake, resourceUse);

			s += MakeUnitStatsString(
						 unit->health * healthScale, unit->maxHealth * healthScale,
						 unit->currentFuel * fuelScale, decoyDef->maxFuel,
						 unit->experience, cost, decoyDef->maxWeaponRange,
						 resourceMake, resourceUse);
		}
	}

	if (gs->cheatEnabled) {
		char buf[32];
		SNPRINTF(buf, 32, DARKBLUE "  [TechLevel %i]", unit->unitDef->techLevel);
		s += buf;
	}

	return s;
}


std::string CTooltipConsole::MakeUnitStatsString(
	float health, float maxHealth,
	float currentFuel, float maxFuel,
	float experience, float cost, float maxRange,
	std::vector<float> resourceMake,
	std::vector<float> resourceUse)
{
	string s;

	char tmp[512];
	sprintf(tmp, "\nHealth %.0f/%.0f", health, maxHealth);
	s += tmp;

	if (maxFuel > 0.0f) {
		sprintf(tmp, " Fuel %.0f/%.0f", currentFuel, maxFuel);
		s += tmp;
	}

	sprintf(tmp, "\nExperience %.2f Cost %.0f Range %.0f\n",
			experience, cost, maxRange);
	s += tmp;

	for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
		sprintf(tmp, BLUE "%s: "  GREEN "%.1f" GREY "/" RED "-%.1f ",
				resourceHandler->GetResource(r)->name.c_str(),
				resourceMake[r], resourceUse[r]);
		s += tmp;
	}

	return s;
}


std::string CTooltipConsole::MakeFeatureString(const CFeature* feature)
{
	string custom = eventHandler.WorldTooltip(NULL, feature, NULL);
	if (!custom.empty()) {
		return custom;
	}

	std::string s;

	if (feature->def->description == "") {
		s = "Feature";
	} else {
		s = feature->def->description;
	}

	if (resourceHandler->GetNumResources() > 0) {
		s += "\n";
	}

	char tmp[512];
	std::string ws_sep = "";
	for (size_t r = 0; r < resourceHandler->GetNumResources(); ++r) {
		const float remainingResAmmount  = feature->RemainingResource(r);
		const std::string resourceColor  = (remainingResAmmount  > 0) ? GREEN : RED;

		sprintf(tmp, "%s" BLUE "%s: %s%.0f",
			    ws_sep.c_str(), resourceHandler->GetResource(r)->name.c_str(),
		        resourceColor.c_str(), remainingResAmmount);
		s += tmp;
		ws_sep = "  ";
	}

	return s;
}


std::string CTooltipConsole::MakeGroundString(const float3& pos)
{
	std::string toolTipText = eventHandler.WorldTooltip(NULL, NULL, &pos);
	if (!toolTipText.empty()) {
		return toolTipText;
	}

	char tmp[512];
	const CMapInfo::TerrainType* tt = &mapInfo->terrainTypes[readmap->typemap[std::min(gs->hmapx*gs->hmapy-1, std::max(0,((int)pos.z/16)*gs->hmapx+((int)pos.x/16)))]];
	string ttype = tt->name;
	sprintf(tmp, "Pos %.0f %.0f Elevation %.0f\nTerrain type: %s\n"
	             "Speeds T/K/H/S %.2f %.2f %.2f %.2f\nHardness %.0f",
	        pos.x, pos.z, pos.y, ttype.c_str(),
	        tt->tankSpeed, tt->kbotSpeed, tt->hoverSpeed, tt->shipSpeed,
	        tt->hardness * mapDamage->mapHardness);
	toolTipText = tmp;

	int resourceId = resourceHandler->GetMetalId();
	{
		CResourceMap* resMap = readmap->resourceMaps[resourceId];
		sprintf(tmp, " %s %.1f",
		        resourceHandler->GetResource(resourceId)->name.c_str(),
			    resMap->GetResourceAmount((int)(pos.x/resMap->GetScale()), (int)(pos.z/resMap->GetScale())));
		toolTipText += tmp;
	}

	return toolTipText;
}
