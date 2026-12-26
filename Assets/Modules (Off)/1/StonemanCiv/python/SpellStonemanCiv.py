## tribalLawElection.py
## This file applies the effects of each election choice.
## Created by Alsark, 2/3/2018
from CvPythonExtensions import *
from BasicFunctions import *
import CvUtil
import Popup as PyPopup
import CvScreensInterface
import sys
import PyHelpers
import CustomFunctions
import ScenarioFunctions
import CvEventInterface
import Blizzards # Added in Frozen: Blizzards: TC01
import random # needed for shuffle(list)

#Global
PyInfo              = PyHelpers.PyInfo
PyPlayer            = PyHelpers.PyPlayer
gc                  = CyGlobalContext()
localText           = CyTranslator()
cf                  = CustomFunctions.CustomFunctions()
sf                  = ScenarioFunctions.ScenarioFunctions()

Manager             = CvEventInterface.getEventManager()
Bonus               = Manager.Resources
Civ                 = Manager.Civilizations
Race                = Manager.Promotions["Race"]
GenericPromo               = Manager.Promotions["Generic"]
Effect              = Manager.Promotions["Effects"]
Feature             = Manager.Feature
Terrain             = Manager.Terrain
Event               = Manager.EventTriggers
Goody               = Manager.Goodies
Mana                = Manager.Mana
UniqueImprovement   = Manager.UniqueImprovements
Improvement         = Manager.Improvements
Lair                = Manager.Lairs
Trait               = Manager.Traits
Animal              = Manager.Units["Animal"]
UnitCombat          = Manager.UnitCombats

getInfoType         = gc.getInfoTypeForString

def perTurnStoneman(pCaster):
	iBirth = pCaster.getGameTurnCreated()
	iAge = CyGame().getGameTurn() - iBirth
	iWeathering = gc.getInfoTypeForString("PROMOTION_STONEMAN_WEATHERING")
	iPristine = gc.getInfoTypeForString("PROMOTION_STONEMAN_PRISTINE")
	pPlayer = gc.getPlayer(pCaster.getOwner())

	iLimit = 10 #age limit
	iSpeed	= CyGame().getGameSpeedType()

	if iSpeed == (gc.getInfoTypeForString('GAMESPEED_QUICK')):
		iLimit = 5
	if iSpeed == (gc.getInfoTypeForString('GAMESPEED_EPIC')):
		iLimit = 15
	if iSpeed == (gc.getInfoTypeForString('GAMESPEED_MARATHON')):
		iLimit = 20

	iCount = pCaster.countHasPromotion(iWeathering)	
	iCountLimit = 10

	#if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_CONSTRUCTION')):
		#iCountLimit -= 2

	#if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_ENGINEERING')):
		#iCountLimit -= 2

	#if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_ALTERATION')):
		#iCountLimit -= 2

	#if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_SORCERY')):
		#iCountLimit -= 2
	iGreatGeneral = gc.getInfoTypeForString("UNIT_STONEMAN_COMMANDER")
	if pCaster.getLeaderUnitType() == iGreatGeneral:
		iCountLimit = iCount


	if pCaster.countHasPromotion(iPristine) > 0:
		iCountLimit = 0

	if pPlayer.hasTrait(gc.getInfoTypeForString('TRAIT_STONEMEN_WONDERS')):
		pPlot = pCaster.plot()
		if pPlot.isCity():
			pCity = pPlot.getPlotCity()
			if pCity.getNumWorldWonders() > 0 or pCity.getNumNationalWonders() > 0:
				iCountLimit = 0

	if pPlayer.hasTrait(gc.getInfoTypeForString('TRAIT_STONEMEN_AC')):
		iAC = CyGame().getGlobalCounter()
		iDiff = int(iLimit - (iAC / 10))
		if iDiff < 0:
			iDiff = 0

		iLimit = iDiff

	#if pPlayer.getFlagValue(gc.getInfoTypeForString("FLAG_STONEMAN_WORLDSPELL")) == 1:
		##iCountLimit = 0

	if iCount > iCountLimit:
		CvUtil.pyPrint("DEBUG STONEMEN: removing Weathering from a unit: ("+str(iCount)+"/"+str(iCountLimit)+"")
		for _ in range(iCount - iCountLimit):
			if pCaster.isHasPromotion(iWeathering):
				pCaster.setHasPromotion(iWeathering, False)
			else:
				break # Stop looping early if they run out of stacks
	else:
		if iAge % iLimit == 0  and iCount < iCountLimit:
			pCaster.setHasPromotion(iWeathering, True)

	return

def reqStonemanRepair(pCaster):
	pPlot = pCaster.plot()
	iStrength = pCaster.baseCombatStr()
	if pPlot.getImprovementType() != -1:
		iImprovement = pPlot.getImprovementType()
		iImprovementAge = pPlot.getImprovementDuration()
		iLimit = gc.getImprovementInfo(pPlot.getImprovementType()).getUpgradeTime()

		if iLimit > 0 and iImprovementAge > 0:
			return True
	return False

def spellStonemanRepair(pCaster):
	pPlot = pCaster.plot()
	iStrength = pCaster.baseCombatStr()
	iImprovement = pPlot.getImprovementType()
	iImprovementAge = pPlot.getImprovementDuration()
	iLimit = gc.getImprovementInfo(pPlot.getImprovementType()).getUpgradeTime()

	if pCaster.getUnitType() == gc.getInfoTypeForString('UNIT_WORKER') or pCaster.getUnitType() == gc.getInfoTypeForString('UNIT_SLAVE'):
		iStrength = 5

	iNewAge = iImprovementAge - (iStrength * 3)

	if iNewAge < 1:
		iNewAge = 1

	pPlot.setUpgradeProgress(iNewAge)
	pPlot.setImprovementDuration(iNewAge)

	return

def reqStonemanStoneDance(pCaster):
	pPlot = pCaster.plot()
	iImprovement = pPlot.getImprovementType()

	if iImprovement == gc.getInfoTypeForString('IMPROVEMENT_CITY_RUINS') or iImprovement == gc.getInfoTypeForString('IMPROVEMENT_CITY_RUINS_ANCIENT'):
		return True
	return False

def spellStonemanStoneDance(pCaster):
	pPlot = pCaster.plot()
	pPlayer = gc.getPlayer(pUnit.getOwner())
	iImprovement = pPlot.getImprovementType()
	iEffect = gc.getInfoTypeForString("EFFECT_PACK_UP")

	iNumber = CyGame().getSorenRandNum(5, "Spawn Stonemen")
	if iNumber < 2:
		iNumber = 2

	iUnitType = gc.getInfoType('UNIT_WARRIOR')

	#if iImprovement == gc.getInfoTypeForString('IMPROVEMENT_CITY_RUINS_ANCIENT'):
		#for i in range(iNumber):
			#newUnit = pPlayer.initUnit(iUnitType), pPlot.getX(), pPlot.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
			#if pPlayer.getFlagValue(gc.getInfoTypeForString("FLAG_STONEMAN_WORLDSPELL")) != 1:
				#newUnit.setHasPromotion(getInfoType('PROMOTION_STONEMAN_WEATHERING'),True)
	#else:
		#for i in range(iNumber):
			#iUnitNum = CyGame().getSorenRandNum(5, "Spawn Specific Stoneman")
			#get axemen and spearmen
			#if pNewPlayer.isHasTech(gc.getInfoTypeForString('TECH_IRON_WORKING')):
				#iUnitType = gc.getInfoType('UNIT_AXEMAN')
				#if iUnitNum < 4:
					#if iUnitNum % 2 == 0:
						#iUnitType = gc.getInfoType('UNIT_SPEARMAN')
			#for archers
			#if pNewPlayer.isHasTech(gc.getInfoTypeForString('TECH_ARCHERY')):
				#if iUnitNum >= 4:
					#iUnitType = gc.getInfoType('UNIT_ARCHER')

			#newUnit = pPlayer.initUnit(iUnitType), pPlot.getX(), pPlot.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
			#if pPlayer.getFlagValue(gc.getInfoTypeForString("FLAG_STONEMAN_WORLDSPELL")) != 1:
				#newUnit.setHasPromotion(getInfoType('PROMOTION_STONEMAN_WEATHERING'),True)

	#CyEngine().triggerEffect(iEffect, pPlot.getPoint())
	#pPlot.setImprovementType(-1)

	return

def spellStonemanHeal(pCaster):
	pPlot = pCaster.plot()
	pPlayer = gc.getPlayer(pCaster.getOwner())
	iWeathering = gc.getInfoTypeForString("PROMOTION_STONEMAN_WEATHERING")

	numUnits = pPlot.getNumUnits()

	if pCaster.getUnitType() == gc.getInfoTypeForString('UNIT_STONEMAN_HEALER'):
		pCity = pPlot.getPlotCity()
		if pCity is not None:
			pCity.changeExtraHealth(5)

	# Loop through all units on the plot
	for i in range(numUnits):
		pUnit = pPlot.getUnit(i)
		if pUnit is not None:
		# Check if the unit actually has the promotion before removing
			if pUnit.isHasPromotion(iWeathering):
				iCount = pUnit.countHasPromotion(iWeathering)	
				for _ in range(iCount):
					if pUnit.isHasPromotion(iWeathering):
						pUnit.setHasPromotion(iWeathering, False)
					else:
						break # Stop looping early if they run out of stacks

	return

def spellStonemanMerchant(pCaster):
	pPlot = pCaster.plot()
	pPlayer = gc.getPlayer(pCaster.getOwner())
	pCity = pPlot.getPlotCity()

	if pCity is not None:
		iGold = pCity.getYieldRate(YieldTypes.YIELD_PRODUCTION)
		iConvertedHammers = iGold
		iGold *= 10
		pPlayer.changeGold(iGold)
		pCity.changeExtraHealth(5)

		if pPlayer.isHuman():
			szMessage = u"%s converted %d [ICON_PRODUCTION] into %d [ICON_GOLD]." % (
				pCity.getName(),
				iConvertedHammers,
				iGold
			)

			CyInterface().addMessage(
				pPlayer.getID(),
				False,
				20,
				szMessage,
				"AS2D_COINS",
				InterfaceMessageTypes.MESSAGE_TYPE_MINOR_EVENT,
				gc.getCommerceInfo(CommerceTypes.COMMERCE_GOLD).getButton(),
				ColorTypes(gc.getInfoTypeForString("COLOR_YELLOW")),
				pCity.getX(),
				pCity.getY(),
				True,
				True
			)

	return

def doStonemanWin(pCaster, pOpponent):
	gc				= CyGlobalContext()
	iWinner			= pCaster.getOwner()
	getPlayer 		= gc.getPlayer
	pPlayerWinner 	= getPlayer(iWinner)
	iCiv			= pPlayerWinner.getCivilizationType()
	iWeathering		= gc.getInfoTypeForString("PROMOTION_STONEMAN_WEATHERING")

	#Itinnu trait removes Weathering whenever a unit wins combat
	if iCiv == gc.getInfoTypeForString("CIVILIZATION_STONEMEN") and pPlayerWinner.hasTrait(getInfoType("TRAIT_STONEMEN_COMBAT")):
		if pCaster.isHasPromotion(iWeathering):
			CvUtil.pyPrint("DEBUG STONEMEN: unit with weathering won combat")
			iCount = pCaster.countHasPromotion(iWeathering)
			if iCount > 0:
				CvUtil.pyPrint("DEBUG STONEMEN: removing "+str(iCount)+" stacks of weathering from a unit winning combat")
				for _ in range(iCount):
					if pCaster.isHasPromotion(iWeathering):
						pCaster.setHasPromotion(iWeathering, False)
					else:
						break # Stop looping early if they run out of stacks
	return