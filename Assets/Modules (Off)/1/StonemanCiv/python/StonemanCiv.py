## tribalLawElection.py
## This file applies the effects of each election choice.
## Created by Alsark, 2/3/2018
from CvPythonExtensions import *
from BasicFunctions import *
import CvUtil
import CvGameUtils
import CvGameInterfaceFile
from CvPythonExtensions import *
import PyHelpers
import CvEventInterface
import CustomFunctions
import CvPlatyBuilderScreen
import CvEventManager
import sys
import Popup as PyPopup
import CvScreensInterface
import cPickle as pickle
PyPlayer = PyHelpers.PyPlayer

cf = CustomFunctions.CustomFunctions()
gc = CyGlobalContext()
localText = CyTranslator()
PyPlayer = PyHelpers.PyPlayer
getInfoType = gc.getInfoTypeForString

from BasicFunctions import *

iMonumentLifespan = 15
iMajorLifespan = 30
dBasicProdtoFood = 0.1
dWonderProdtoFood = 0.3

def doStonemanWorldSpell(pCaster):
	iPlayer = pCaster.getOwner()
	pPlayer = gc.getPlayer(iPlayer)
	iTeam = pPlayer.getTeam()

	pPlayer.setFlagValue(gc.getInfoTypeForString("FLAG_STONEMAN_WORLDSPELL"), 1)

def onUnitBuilt(self, argsList):
	pCity, pUnit		= argsList
	pPlayer 			= gc.getPlayer(pUnit.getOwner())
	iCiv				= pPlayer.getCivilizationType()

	iUnhealthy = pCity.badHealth(False)
	iHealthy = pCity.goodHealth()
	iHappy = pCity.happyLevel()
	iUnhappy = pCity.unhappyLevel(0)

	if iCiv == getInfoType("CIVILIZATION_STONEMEN"):
		if pPlayer.hasTrait(getInfoType("TRAIT_STONEMEN_FALLOW")) and iHealthy >= iUnhealthy and iHappy >= iUnhappy and pUnit.getUnitType() != getInfoType("UNIT_STONEMAN_MAIDEN"):
			unitInfo = gc.getUnitInfo(pUnit.getUnitType())
			#iOverflow = (int)(unitInfo.getProductionCost() * dBasicProdtoFood)
			iOverflow = 1
			if iOverflow > 0:
				pCity.changeFood(iOverflow)
				if pCity.growthThreshold() <= pCity.getFood():
					iResult = (pCity.getFood() - pCity.growthThreshold())
					pCity.changePopulation(1)
					pCity.setFood(iResult)
			if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_KNOWLEDGE_OF_THE_ETHER')) and pUnit.getUnitType() == getInfoType("UNIT_STONEMAN_MAIDEN"):
				iPromotionType = gc.getInfoTypeForString("PROMOTION_CHANNELING1")
				if not pUnit.isHasPromotion(iPromotionType):
					pUnit.setHasPromotion(iPromotionType, True)

		if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_SORCERY')):
			iItinnu = gc.getInfoTypeForString("UNIT_STONEMAN_ITINNU")
			#iProphet = gc.getInfoTypeForString("UNIT_STONEMAN_PROPHET")
			iPromotionType = gc.getInfoTypeForString("PROMOTION_CHANNELING2")
	return

def onUnitCreated(self, argsList):
	'Unit Completed'
	pUnit = argsList[0]
	iPlayer = pUnit.getOwner()
	pPlayer		= gc.getPlayer(iPlayer)
	iCiv		= pPlayer.getCivilizationType()
	Civ			= gc.getInfoTypeForString('CIVILIZATION_STONEMEN')

	if(iCiv != Civ):
		return

	if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_KNOWLEDGE_OF_THE_ETHER')) and pUnit.getUnitType() == getInfoType("UNIT_STONEMAN_MAIDEN"):
		iPromotionType = gc.getInfoTypeForString("PROMOTION_CHANNELING1")
		if not pUnit.isHasPromotion(iPromotionType):
			pUnit.setHasPromotion(iPromotionType, True)

	##Have the starting Stone Maiden always start with the starter settler promo
	if pPlayer.getFlagValue(gc.getInfoTypeForString("FLAG_STONEMAN_STARTING_SETTLER")) == 0:
		iPromotionType = getInfoType("PROMOTION_STARTING_SETTLER")
		if pUnit.getUnitType() == gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN") and pUnit.countHasPromotion(iPromotionType) <= 0:
			pUnit.setHasPromotion(iPromotionType, True)
			convertSingleStoneMaiden(iPlayer, pUnit, gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN"), gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER"))
			pPlayer.setFlagValue(gc.getInfoTypeForString("FLAG_STONEMAN_STARTING_SETTLER"), 1)
			return

	##If the Stoneman player has the ritual active, then auto-convert the new guys into settlers too
	if pPlayer.getFlagValue(gc.getInfoTypeForString("TXT_KEY_FLAG_STONEMAN_SETTLEACTIVE")) == 1:
		if pUnit.getUnitType() == gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN"):
			convertSingleStoneMaiden(iPlayer, pUnit, gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN"), gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER"))
		if pUnit.getUnitType() == gc.getInfoTypeForString("UNIT_STONEMAN_SAINT"):
			convertSingleStoneMaiden(iPlayer, pUnit, gc.getInfoTypeForString("UNIT_STONEMAN_SAINT"), gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER"))

	if pUnit.getUnitType() == gc.getInfoTypeForString("UNIT_WORKER"):
		pUnit.setUnitAIType(UnitAITypes.UNITAI_WORKER)

	return

def onBuildingBuilt(self, argsList):
	pCity, iBuildingType = argsList
	player = pCity.getOwner()

	gc 			= CyGlobalContext() 
	cf			= self.cf
	getInfoType	= gc.getInfoTypeForString
	game 		= CyGame()
	randNum 	= game.getSorenRandNum
	getPlayer 	= gc.getPlayer
	pPlayer 	= getPlayer(player)
	getTeam		= gc.getTeam
	hasTrait 	= pPlayer.hasTrait
	iStatus 	= pPlayer.getLeaderStatus()
	iNoAI		= UnitAITypes.NO_UNITAI
	iNorth 		= DirectionTypes.DIRECTION_NORTH
	iSouth 		= DirectionTypes.DIRECTION_SOUTH
	Building	= self.Buildings
	setNumRealBuilding = pCity.setNumRealBuilding
	iX			= pCity.getX()
	iY			= pCity.getY()
	Trait		= self.Traits
	Status		= self.LeaderStatus
	Event		= self.EventTriggers
	Civ			= self.Civilizations
	triggerData	= pPlayer.initTriggeredData
	iCiv		= pPlayer.getCivilizationType()

	iUnhealthy = pCity.badHealth(False)
	iHealthy = pCity.goodHealth()
	iHappy = pCity.happyLevel()
	iUnhappy = pCity.unhappyLevel(0)

	if iCiv == getInfoType("CIVILIZATION_STONEMEN"):

		iWeathering = gc.getInfoTypeForString("PROMOTION_STONEMAN_WEATHERING")
		iPristine = getInfoType("PROMOTION_STONEMAN_PRISTINE")
		
		iBuildingClass = gc.getBuildingInfo(iBuildingType).getBuildingClassType()

		#Check if the building grants a free pop growth building to the player's cities'
		iFreeClass = gc.getBuildingInfo(iBuildingType).getFreeBuildingClass()

		if iFreeClass != -1:
			iGrantedBuilding = gc.getCivilizationInfo(iCiv).getCivilizationBuildings(iFreeClass)
			if iGrantedBuilding in getPopGrowthBuildings():
				(pLoopCity, iterOut) = pPlayer.firstCity(False)
				while pLoopCity:
					if pLoopCity.getNumBuilding(iGrantedBuilding) > 0 and pLoopCity.getNumRealBuilding(iGrantedBuilding) == 0:
						pLoopCity.changePopulation(1)
						pass
					(pLoopCity, iterOut) = pPlayer.nextCity(iterOut, False)
    
		# Check if it is a World Wonder or National Wonder for Chorus trait
		if isWorldWonderClass(iBuildingClass) and pPlayer.hasTrait(getInfoType("TRAIT_STONEMEN_WONDERS")):
			pPlot = pCity.plot()
			for i in range(pPlot.getNumUnits()):
				pUnit = pPlot.getUnit(i)
				if pUnit and not pUnit.isNone():
					if pUnit.getOwner() == player and pUnit.isPromotionValid(iPristine):
						pUnit.setHasPromotion(iPristine, True)
						if pUnit.isPromotionValid(iWeathering):
							iCount = pUnit.countHasPromotion(iWeathering)
							if iCount > 0:
								for _ in range(iCount):
									if pUnit.isHasPromotion(iWeathering):
										pUnit.setHasPromotion(iWeathering, False)
									else:
										break # Stop looping early if they run out of stacks

		if isNationalWonderClass(iBuildingClass) and pPlayer.hasTrait(getInfoType("TRAIT_STONEMEN_WONDERS")):
			pPlot = pCity.plot()
			for i in range(pPlot.getNumUnits()):
				pUnit = pPlot.getUnit(i)
				if pUnit and not pUnit.isNone():
					if pUnit.getOwner() == player and pUnit.isPromotionValid(iWeathering):
						iCount = pUnit.countHasPromotion(iWeathering)
						if iCount > 0:
							for _ in range(iCount):
								if pUnit.isHasPromotion(iWeathering):
									pUnit.setHasPromotion(iWeathering, False)
								else:
									break # Stop looping early if they run out of stacks
	
		bCanGrowPop = False

		if iBuildingType in getPopGrowthBuildings():
			bCanGrowPop = True

		if bCanGrowPop:
			pCity.changePopulation(1)
			return

		#if iBuildingType == getInfoType("BUILDING_STONEMAN_ITINNU_SHRINE"):
			##pCity.changePopulation(-3)
			#(pLoopUnit, iter) = pPlayer.firstUnit(False)
			#while(pLoopUnit):
				#if pLoopUnit.getUnitType() == getInfoType("UNIT_STONEMAN_ITINNU"):
					#iPromotionType = getInfoType("PROMOTION_STONEMAN_ITINNU_STRENGTH")
					#pLoopUnit.setHasPromotion(iPromotionType, True)
				#(pLoopUnit, iter) = pPlayer.nextUnit(iter, False)

		if pPlayer.hasTrait(getInfoType("TRAIT_STONEMEN_FALLOW")):
			if iHealthy >= iUnhealthy and iHappy >= iUnhappy:
				buildingInfo = gc.getBuildingInfo(iBuildingType)
				iBuildingClass = buildingInfo.getBuildingClassType()
				classInfo = gc.getBuildingClassInfo(iBuildingClass)
				if classInfo.getMaxGlobalInstances() > 0:
					iOverflow = (int)(buildingInfo.getProductionCost() * dWonderProdtoFood)
				else:
					iOverflow = (int)(buildingInfo.getProductionCost() * dBasicProdtoFood)

				if iOverflow > 0:
					pCity.changeFood(iOverflow)
					if pCity.growthThreshold() <= pCity.getFood():
						iResult = (pCity.getFood() - pCity.growthThreshold())
						pCity.changePopulation(1)
						pCity.setFood(iResult)

	return

def onBeginGameTurn(self, argsList):
	iGameTurn	= argsList[0]
	gc			= CyGlobalContext() 
	iMonumentType = getInfoType("IMPROVEMENT_STONEMAN_MONUMENTS")
	iPyramidType = getInfoType("IMPROVEMENT_STONEMAN_PYRAMIDS")
	iSpireType = getInfoType("IMPROVEMENT_STONEMAN_SPIRES")
	iGardenType = getInfoType("IMPROVEMENT_STONEMAN_GARDEN")
	iIslandType = getInfoType("IMPROVEMENT_STONEMAN_FISHING_BOATS")
	iPalaceType = getInfoType("IMPROVEMENT_STONEMAN_PALACE_DISTRICT")
	iRuinType = getInfoType("IMPROVEMENT_STONEMAN_RUINS")
	iDustType = getInfoType("IMPROVEMENT_STONEMAN_DUST")
	iPyramidDistrictType = getInfoType("IMPROVEMENT_STONEMAN_PYRAMIDS_DISTRICT")
	iSpireDistrictType = getInfoType("IMPROVEMENT_STONEMAN_SPIRES_DISTRICT")
	iGardenDistrictType = getInfoType("IMPROVEMENT_STONEMAN_GARDEN_DISTRICT")
	iZigguratType = getInfoType("IMPROVEMENT_STONEMAN_ZIGGURAT")
	iGreatSpireType = getInfoType("IMPROVEMENT_STONEMAN_GREAT_SPIRE")
	iStoneForestType = getInfoType("IMPROVEMENT_STONEMAN_FOREST")
	iShrine1 = getInfoType("IMPROVEMENT_STONEMAN_ITINNU")
	iShrine2 = getInfoType("IMPROVEMENT_STONEMAN_HELL")
	lDust = cf.findImprovements(iDustType)
	iEffect = gc.getInfoTypeForString("EFFECT_PACK_UP")

	#Removes stonemen improvements outside of stonemen lands

	lImprovements = [iMonumentType, iPyramidType, iSpireType, iGardenType, iIslandType, iPyramidDistrictType, iSpireDistrictType, iGardenDistrictType, iPalaceType, iShrine1, iShrine2]

	for improv in lImprovements:
		lFind = cf.findImprovements(improv)
		if len(lFind) > 0:
			total_count = len(lFind)
			for i in xrange (total_count):
				pPlot = lFind[i]
				iAge = pPlot.getImprovementDuration()
				iProgress = pPlot.getUpgradeProgress()
				#iLimit = gc.getImprovementInfo(pPlot.getImprovementType()).getUpgradeTime()

				#if iProgress < iAge and not pPlot.isBeingWorked():
					#pPlot.setUpgradeProgress(iAge) #progress for improvements only go up if worked on, so this forces progress to match the age/drags the Improvement kicking and screaming into the future no matter what


				pPlayer	= gc.getPlayer(pPlot.getOwner())

				#if iAge >= iLimit or pPlayer.getCivilizationType() != getInfoType("CIVILIZATION_STONEMEN"):
				if pPlayer is None or pPlayer.getCivilizationType() != getInfoType("CIVILIZATION_STONEMEN"):
					iOwner		= pPlot.getOwner()
					if iOwner != -1:
						szText		= CyTranslator().getText("TXT_KEY_MESSAGE_STONEMAN_MONUMENT_DECAY",())
						szSound		= ''
						iMessage	= InterfaceMessageTypes.MESSAGE_TYPE_MINOR_EVENT
						szArt		= gc.getImprovementInfo(pPlot.getImprovementType()).getButton()
						iGreen		= gc.getInfoTypeForString("COLOR_RED")
						CyInterface().addMessage(iOwner, True, 25, szText, szSound, iMessage, szArt, iGreen, pPlot.getX(), pPlot.getY(), True, True)
					CyEngine().triggerEffect(iEffect, pPlot.getPoint())
					pPlot.setImprovementType(-1)
					pPlot.setFlagDirty(True) ##refreshes the tile's graphic so resources won't turn invisible'
					pPlot.resetFeatureModel()

	lImprovementstoDecay = [iRuinType]

	#decays ruins over time
	lFind = cf.findImprovements(iRuinType)
	if len(lFind) > 0:
		total_count = len(lFind)
		for i in xrange (total_count):
			pPlot = lFind[i]
			iAge = pPlot.getImprovementDuration()
			iProgress = pPlot.getUpgradeProgress()
			iLimit = gc.getImprovementInfo(pPlot.getImprovementType()).getUpgradeTime()

			if iProgress < iAge and not pPlot.isBeingWorked():
				pPlot.setUpgradeProgress(iAge) #progress for improvements only go up if worked on, so this forces progress to match the age/drags the Improvement kicking and screaming into the future no matter what

			if iAge >= iLimit:
				iOwner		= pPlot.getOwner() 
				if iOwner != -1:
					szText		= CyTranslator().getText("TXT_KEY_MESSAGE_STONEMAN_MONUMENT_DECAY",())
					szSound		= ''
					iMessage	= InterfaceMessageTypes.MESSAGE_TYPE_MINOR_EVENT
					szArt		= gc.getImprovementInfo(pPlot.getImprovementType()).getButton()
					iGreen		= gc.getInfoTypeForString("COLOR_RED")
					CyInterface().addMessage(iOwner, True, 25, szText, szSound, iMessage, szArt, iGreen, pPlot.getX(), pPlot.getY(), True, True)
				CyEngine().triggerEffect(iEffect, pPlot.getPoint())
				pPlot.setImprovementType(-1)
				pPlot.setFlagDirty(True) ##refreshes the tile's graphic so resources won't turn invisible'
				pPlot.resetFeatureModel()

	##Loops each dust and removes it
	if len(lDust) > 0:
		total_count = len(lDust)
		for i in xrange (total_count):
			pPlot = lDust[i]
			CyEngine().triggerEffect(iEffect, pPlot.getPoint())
			pPlot.setImprovementType(-1)
			pPlot.setFlagDirty(True)
			pPlot.resetFeatureModel()

	#Loops super improvements and makes them ruins that spawn babr stonemen
	lGreatImprovements = [iZigguratType, iGreatSpireType, iStoneForestType]


	for improv in lGreatImprovements:
		lFind = cf.findImprovements(improv)
		if len(lFind) > 0:
			total_count = len(lFind)
			for i in xrange (total_count):
				pPlot = lFind[i]

				pPlayer	= gc.getPlayer(pPlot.getOwner())
				if pPlayer is None or pPlayer.getCivilizationType() != getInfoType("CIVILIZATION_STONEMEN"):
					iOwner		= pPlot.getOwner() 
					if iOwner != -1:
						szText		= CyTranslator().getText("TXT_KEY_MESSAGE_STONEMAN_MONUMENT_DECAY",())
						szSound		= ''
						iMessage	= InterfaceMessageTypes.MESSAGE_TYPE_MINOR_EVENT
						szArt		= gc.getImprovementInfo(pPlot.getImprovementType()).getButton()
						iGreen		= gc.getInfoTypeForString("COLOR_RED")
						CyInterface().addMessage(iOwner, True, 25, szText, szSound, iMessage, szArt, iGreen, pPlot.getX(), pPlot.getY(), True, True)
					CyEngine().triggerEffect(iEffect, pPlot.getPoint())
					pPlot.setImprovementType(iRuinType)
					pPlot.setFlagDirty(True) ##refreshes the tile's graphic so resources won't turn invisible'
					pPlot.resetFeatureModel()

def onBeginPlayerTurn(self, argsList):
	'Called at the beginning of a players turn'
	iGameTurn, iPlayer	= argsList
	pPlayer		= gc.getPlayer(iPlayer)
	iCiv		= pPlayer.getCivilizationType()
	Civ			= gc.getInfoTypeForString('CIVILIZATION_STONEMEN')
 
	if(iCiv != Civ):
		return

	if pPlayer.getFlagValue(gc.getInfoTypeForString("TXT_KEY_FLAG_STONEMAN_SETTLEACTIVE")) == 1:
		iType1 = gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER")
		iType2 = gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER")

		bHasValidUnits = False

		(loopUnit, iterVal) = pPlayer.firstUnit(False)
		while loopUnit:
			if not loopUnit.isNone() and not loopUnit.isDead():
				if loopUnit.getUnitType() == iType1 or loopUnit.getUnitType() == iType2:
					bHasValidUnits = True
					break
			(loopUnit, iterVal) = pPlayer.nextUnit(iterVal, False)

		if not bHasValidUnits:
			pPlayer.setFlagValue(gc.getInfoTypeForString("TXT_KEY_FLAG_STONEMAN_SETTLEACTIVE"), 0)

	##Adds Channeling promo to Itinnu and Stonemen prohpets
	if pPlayer.isAlive():

		if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_KNOWLEDGE_OF_THE_ETHER')):
			iMaiden= gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN")
			iMaiden2= gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER")
			iPromotionType = gc.getInfoTypeForString("PROMOTION_CHANNELING1")

			(pLoopUnit, iter) = pPlayer.firstUnit(False)
			while(pLoopUnit):
				if pLoopUnit.getUnitType() == iMaiden or  pLoopUnit.getUnitType() == iMaiden2:
					if not pLoopUnit.isHasPromotion(iPromotionType):
						pLoopUnit.setHasPromotion(iPromotionType, True)
				(pLoopUnit, iter) = pPlayer.nextUnit(iter, False)

		if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_SORCERY')):
			iItinnu = gc.getInfoTypeForString("UNIT_STONEMAN_ITINNU")
			#iProphet = gc.getInfoTypeForString("UNIT_STONEMAN_PROPHET")
			iPromotionType = gc.getInfoTypeForString("PROMOTION_CHANNELING2")

			(pLoopUnit, iter) = pPlayer.firstUnit(False)
			while(pLoopUnit):
				if pLoopUnit.getUnitType() == iItinnu: #or pLoopUnit.getUnitType() == iProphet:
					if not pLoopUnit.isHasPromotion(iPromotionType):
						pLoopUnit.setHasPromotion(iPromotionType, True)
				(pLoopUnit, iter) = pPlayer.nextUnit(iter, False)

		if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_STRENGTH_OF_WILL')):
			iItinnu = gc.getInfoTypeForString("UNIT_STONEMAN_ITINNU")
			iPromotionType = gc.getInfoTypeForString("PROMOTION_CHANNELING3")

			(pLoopUnit, iter) = pPlayer.firstUnit(False)
			while(pLoopUnit):
				if pLoopUnit.getUnitType() == iItinnu:
					if not pLoopUnit.isHasPromotion(iPromotionType):
						pLoopUnit.setHasPromotion(iPromotionType, True)
				(pLoopUnit, iter) = pPlayer.nextUnit(iter, False)

		##Forcing AI Stonemen to do the project before all their cities turn unhealthy or unhappy 
		if not pPlayer.isHuman():
			iProject = gc.getInfoTypeForString("PROJECT_STONEMAN_SETTLER")
			if iProject != -1:
				pBestCity = None
				iBestProd = -1

				(pLoopCity, iter) = pPlayer.firstCity(False)
				while pLoopCity:
					if pLoopCity.isProductionProject() and pLoopCity.getProductionProject() == iProject:
						return

					if not isCityAtGrowthCap(pLoopCity):
						break

                # Track the highest-production eligible city
					if pLoopCity.canCreate(iProject, False, False):
						iProd = pLoopCity.getYieldRate(YieldTypes.YIELD_PRODUCTION)
						if iProd > iBestProd or iBestProd == -1:
							iBestProd = iProd
							pBestCity = pLoopCity

					(pLoopCity, iter) = pPlayer.nextCity(iter, False)

				if pBestCity is not None:
                # bPop=True, bAppend=False, bForce=True replaces current production immediately
					pBestCity.pushOrder(OrderTypes.ORDER_CREATE, iProject, -1, False, True, False, True)

def onImprovementBuilt(self, argsList):
	'Improvement Built'
	iImprovement, iX, iY = argsList
	iMonumentType = getInfoType("IMPROVEMENT_STONEMAN_ZIGGURAT")
	iPyramidType = getInfoType("IMPROVEMENT_STONEMAN_GREAT_SPIRE")
	iForestType = getInfoType("IMPROVEMENT_STONEMAN_FOREST")
	#iPyramidDistrictType = getInfoType("IMPROVEMENT_STONEMAN_PYRAMIDS_DISTRICT")
	iDustType = getInfoType("IMPROVEMENT_STONEMAN_DUST")
	iDustType2 = getInfoType("IMPROVEMENT_STONEMAN_DUST_PYRAMID")
	iDustType3 = getInfoType("IMPROVEMENT_STONEMAN_DUST_SPIRE")
	iDustType4 = getInfoType("IMPROVEMENT_STONEMAN_DUST_GARDEN")
	iItinnuShrine = getInfoType("IMPROVEMENT_STONEMAN_ITINNU")
	iEffect = gc.getInfoTypeForString("EFFECT_PACK_UP")
	iEffectCreate = gc.getInfoTypeForString("EFFECT_CREATION")
	iEffectCreate2 = gc.getInfoTypeForString("EFFECT_SPELL2")
	pPlot	= CyMap().plot(iX, iY)
	iPlayer = pPlot.getOwner()
	pPlayer = gc.getPlayer(iPlayer)

	#if not pPlot.isBeingWorked():
		#if iImprovement == iMonumentType or iImprovement == iPyramidType or iImprovement == iCityType or iImprovement == iRuinType:
			#pPlot.changeUpgradeProgress(1)
			#pPlot.changeImprovementDuration(1)

	if pPlot.isNone():
		return

	if iImprovement == iMonumentType or iImprovement == iPyramidType or iImprovement == iForestType:
		if iEffectCreate != -1 and pPlot.isVisibleToWatchingHuman():
			CyEngine().triggerEffect(iEffectCreate, pPlot.getPoint())

	if iImprovement == iDustType or iImprovement == iDustType2 or iImprovement == iDustType3 or iImprovement == iDustType4:
		if iEffectCreate != -1 and pPlot.isVisibleToWatchingHuman():
			CyEngine().triggerEffect(iEffect, pPlot.getPoint())
		pPlot.setImprovementType(-1)

	if iPlayer != -1:
		if iImprovement == iItinnuShrine and pPlayer.getCivilizationType() == gc.getInfoTypeForString('CIVILIZATION_STONEMEN'):
			CyEngine().triggerEffect(iEffectCreate2, pPlot.getPoint())
			(pLoopUnit, iter) = pPlayer.firstUnit(False)
			while(pLoopUnit):
				if pLoopUnit.getUnitType() == getInfoType("UNIT_STONEMAN_ITINNU"):
					iPromotionType = getInfoType("PROMOTION_STONEMAN_ITINNU_STRENGTH")
					pLoopUnit.setHasPromotion(iPromotionType, True)
				(pLoopUnit, iter) = pPlayer.nextUnit(iter, False)

def onImprovementDestroyed(self, argsList):
	## Platy Builder ##
	if CyGame().GetWorldBuilderMode() and not CvPlatyBuilderScreen.bPython: return
	## Platy Builder ##
	'Improvement Destroyed'
	iImprovement, iOwner, iX, iY = argsList
	gc = CyGlobalContext()
	pPlot	= CyMap().plot(iX, iY)
	iPlayer = pPlot.getOwner()
	pPlayer = gc.getPlayer(iPlayer)
	iItinnuShrine = getInfoType("IMPROVEMENT_STONEMAN_ITINNU")

	if pPlot.isNone():
		return

	if iPlayer != -1:
		if iImprovement == iItinnuShrine and pPlayer.getCivilizationType() == gc.getInfoTypeForString('CIVILIZATION_STONEMEN'):
			(pLoopUnit, iter) = pPlayer.firstUnit(False)
			while(pLoopUnit):
				if pLoopUnit.getUnitType() == getInfoType("UNIT_STONEMAN_ITINNU"):
					iPromotionType = getInfoType("PROMOTION_STONEMAN_ITINNU_STRENGTH")
					pLoopUnit.setHasPromotion(iPromotionType, False)
				(pLoopUnit, iter) = pPlayer.nextUnit(iter, False)

def canBuild(self, argsList):
	iX, iY, iBuild, iPlayer = argsList
	gc			= CyGlobalContext()
	pPlayer		= gc.getPlayer(iPlayer)
	iTeam		= pPlayer.getTeam()
	eCiv 		= pPlayer.getCivilizationType()
	Manager		= CvEventInterface.getEventManager()
	pPlot		= CyMap().plot(iX, iY)
	iImprovement = pPlot.getImprovementType()
	Civ			= gc.getInfoTypeForString('CIVILIZATION_STONEMEN')

	iMonument = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_MONUMENTS")
	iSpires = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_SPIRES")
	iPyramids = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_PYRAMIDS")
	iGarden = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_GARDEN")

	iDistPyramids = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_PYRAMIDS_DISTRICT")
	iDistSpires = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_SPIRES_DISTRICT")
	iDistGardens = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_GARDENS_DISTRICT")
	iDistPalace = gc.getInfoTypeForString("IMPROVEMENT_STONEMAN_PALACE_DISTRICT")

	iZiggurat = getInfoType("IMPROVEMENT_STONEMAN_ZIGGURAT")
	iGreatSpire = getInfoType("IMPROVEMENT_STONEMAN_GREAT_SPIRE")
	iStoneForest = getInfoType("IMPROVEMENT_STONEMAN_FOREST")

	iShrine1 = getInfoType("IMPROVEMENT_STONEMAN_ITINNU")
	iShrine2 = getInfoType("IMPROVEMENT_STONEMAN_HELL")

	lStonemenImprovements = [iMonument, iSpires, iPyramids, iGarden, iDistGardens, iDistPyramids, iDistSpires, iZiggurat, iGreatSpire, iStoneForest, iShrine1, iShrine2, iDistPalace]

	lBasicImprovements = [iMonument, iPyramids, iSpires, iGarden]

	lDistrictImprovements = [iDistGardens, iDistPyramids, iDistSpires, iDistPalace]

	lSpecialImprovements = [iZiggurat, iGreatSpire, iStoneForest]

	lTraitImprovements = [iShrine1, iShrine2]

	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_MONUMENTS"):
		if pPlot.isCity():
			return 0

		if iImprovement != -1:
			if iImprovement in lStonemenImprovements:
				return 0

	## Regular improvements require a Face
	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_PYRAMIDS") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_GARDENS") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_SPIRES") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_ITINNU"):

		if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_ITINNU"):
			if not pPlayer.hasTrait(gc.getInfoTypeForString("TRAIT_STONEMEN_COMBAT")):
				return 0

		if pPlot.isCity():
			return 0

		if iImprovement == -1:
			return 0

		if iImprovement in lSpecialImprovements:
			return 0

		if iImprovement not in lBasicImprovements:
			return 0

		if iImprovement == -1:
			return 0

	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_ITINNU"):
		if pPlot.isCity():
			return 0

		if iImprovement in lSpecialImprovements:
			return 0

		if not pPlayer.hasTrait(gc.getInfoTypeForString("TRAIT_STONEMEN_COMBAT")):
			return 0

		if iImprovement not in lStonemenImprovements:
			return 0

	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_HELL"):
		if pPlot.isCity():
			return 0

		if iImprovement in lSpecialImprovements:
			return 0

		if not pPlayer.hasTrait(gc.getInfoTypeForString("TRAIT_STONEMEN_AC")):
			return 0

		if iImprovement == -1:
			return 0

		if iImprovement not in lStonemenImprovements:
			return 0

	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_PALACE_DISTRICT"):
		if pPlot.isCity():
			return 0

		if iImprovement in lSpecialImprovements:
			return 0

		if not pPlayer.hasTrait(gc.getInfoTypeForString("TRAIT_STONEMEN_WONDERS")):
			return 0

		if iImprovement == -1:
			return 0

		if iImprovement not in lStonemenImprovements:
			return 0

	## Districts can only be built neighboring a city on existing Improvement
	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_PYRAMIDS_DISTRICT") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_GARDENS_DISTRICT") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_SPIRES_DISTRICT") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_PALACE_DISTRICT"):
		if pPlot.isCity():
			return 0

		if iImprovement == -1:
			return 0

		if iImprovement in lSpecialImprovements:
			return 0

		if iImprovement == iMonument:
			return 0

		if iImprovement not in lBasicImprovements and iImprovement not in lDistrictImprovements:
			return 0

		bNearCity = False
		bNearDistrict = False
		for iiX, iiY in plotsInRange(pPlot.getX(), pPlot.getY(), 1):
			pLoopPlot = CyMap().plot(iiX, iiY)
			if not pLoopPlot or pLoopPlot.isNone(): 
				continue
			if pLoopPlot == pPlot:
				continue
			if pLoopPlot.getOwner() != iPlayer:
				continue
			if pLoopPlot.isCity():
				bNearCity = True
				break
			if pPlayer.isHasTech(gc.getInfoTypeForString('TECH_ENGINEERING')):
				if pLoopPlot.getImprovementType() in lDistrictImprovements or pLoopPlot.getImprovementType() in lSpecialImprovements:
					bNearDistrict = True

		if not bNearCity and not bNearDistrict:
			return 0

	##Great Person improvements requires a district
	if iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_ZIGGURAT") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_GREAT_SPIRE") or iBuild == gc.getInfoTypeForString("BUILD_STONEMAN_FOREST"):
		if pPlot.isCity():
			return 0

		if iImprovement == -1:
			return 0

		if iImprovement not in lDistrictImprovements and iImprovement not in lSpecialImprovements:
			return 0

	return -1

def onCityAcquired(self, argsList): # triggered whenever a city is captured (before the player chooses to keep or raze)
	'City Acquired'
	iPreviousOwner,iNewOwner,pCity,bConquest,bTrade = argsList
	gc 			= CyGlobalContext()
	cf			= self.cf
	game 		= CyGame()
	getPlayer 	= gc.getPlayer
	pPlayer 	= getPlayer(iNewOwner)
	hasTrait 	= pPlayer.hasTrait
	pPlot 		= pCity.plot()
	setBuilding = pCity.setNumRealBuilding
	changePop	= pCity.changePopulation
	iCiv		= pPlayer.getCivilizationType()
	iCityOwner 	= pCity.getOwner()
	pCityOwner	= getPlayer(iCityOwner)
	Civ	 		= self.Civilizations
	Trait 		= self.Traits
	Leader 		= self.Leaders
	Civic 		= self.Civics
	Rel	 		= self.Religions
	Building 	= self.Buildings
	Unit		= self.Units
	iPop		= pCity.getPopulation()
	pPrevious	= getPlayer(iPreviousOwner)
	iNoAI 		= UnitAITypes.NO_UNITAI
	iSouth		= DirectionTypes.DIRECTION_SOUTH
	iPrevCiv	= pPrevious.getCivilizationType()

	iWeathering = gc.getInfoTypeForString("PROMOTION_STONEMAN_WEATHERING")
	iPristine = getInfoType("PROMOTION_STONEMAN_PRISTINE")

	if iPrevCiv == gc.getInfoTypeForString("CIVILIZATION_STONEMEN") and iCiv != gc.getInfoTypeForString("CIVILIZATION_STONEMEN"):	
		pCity.setPopulation(1)
		#loop through city plots to destroy improvements
		iNumPlots = gc.getNUM_CITY_PLOTS()
		for i in range(iNumPlots):
			pPlot = pCity.getCityIndexPlot(i)
			if pPlot and not pPlot.isNone():
				if pPlot.getOwner() != iPreviousOwner:
					iLoopOwner = pPlot.getOwner()
					if iLoopOwner != -1:
						pLoopOwner = getPlayer(iLoopOwner)
						iLoopCiv = pLoopOwner.getCivilizationType()
						if iLoopCiv == iPrevCiv:
							continue

					iMonumentType = getInfoType("IMPROVEMENT_STONEMAN_MONUMENTS")
					iPyramidType = getInfoType("IMPROVEMENT_STONEMAN_PYRAMIDS")
					iSpireType = getInfoType("IMPROVEMENT_STONEMAN_SPIRES")
					iGardenType = getInfoType("IMPROVEMENT_STONEMAN_GARDEN")
					iIslandType = getInfoType("IMPROVEMENT_STONEMAN_FISHING_BOATS")
					iPalaceType = getInfoType("IMPROVEMENT_STONEMAN_PALACE_DISTRICT")
					iRuinType = getInfoType("IMPROVEMENT_STONEMAN_RUINS")
					iDustType = getInfoType("IMPROVEMENT_STONEMAN_DUST")
					iPyramidDistrictType = getInfoType("IMPROVEMENT_STONEMAN_PYRAMIDS_DISTRICT")
					iSpireDistrictType = getInfoType("IMPROVEMENT_STONEMAN_SPIRES_DISTRICT")
					iGardenDistrictType = getInfoType("IMPROVEMENT_STONEMAN_GARDEN_DISTRICT")
					iZigguratType = getInfoType("IMPROVEMENT_STONEMAN_ZIGGURAT")
					iGreatSpireType = getInfoType("IMPROVEMENT_STONEMAN_GREAT_SPIRE")
					iStoneForestType = getInfoType("IMPROVEMENT_STONEMAN_FOREST")
					iShrine1 = getInfoType("IMPROVEMENT_STONEMAN_ITINNU")
					iShrine2 = getInfoType("IMPROVEMENT_STONEMAN_HELL")
					lDust = cf.findImprovements(iDustType)
					iEffect = gc.getInfoTypeForString("EFFECT_PACK_UP")

					#Removes stonemen improvements outside of stonemen lands

					lImprovements = [iMonumentType, iPyramidType, iSpireType, iGardenType, iIslandType, iPyramidDistrictType, iSpireDistrictType, iGardenDistrictType, iPalaceType, iShrine1, iShrine2]

					lSpecialImprovements = [iZigguratType, iGreatSpireType, iStoneForestType]

					if pPlot.getImprovementType() in lImprovements:
						CyEngine().triggerEffect(iEffect, pPlot.getPoint())
						pPlot.setImprovementType(-1)
						pPlot.setFlagDirty(True) ##refreshes the tile's graphic so resources won't turn invisible'
						pPlot.resetFeatureModel()
						pass

					if pPlot.getImprovementType() in lSpecialImprovements:
						CyEngine().triggerEffect(iEffect, pPlot.getPoint())
						pPlot.setImprovementType(iRuinType)
						pPlot.setFlagDirty(True) ##refreshes the tile's graphic so resources won't turn invisible'
						pPlot.resetFeatureModel()


	if iPrevCiv != gc.getInfoTypeForString("CIVILIZATION_STONEMEN") and iCiv == gc.getInfoTypeForString("CIVILIZATION_STONEMEN"):	
		pCity.setPopulation(1)

	#Itinnu trait gives Pristine to stonemen units in a captured city
	if iCiv == gc.getInfoTypeForString("CIVILIZATION_STONEMEN") and pPlayer.hasTrait(getInfoType("TRAIT_STONEMEN_COMBAT")):
		CvUtil.pyPrint("DEBUG STONEMEN: giving pristine to Stonemen for capturing a city")
		for i in range(pPlot.getNumUnits()):
			pUnit = pPlot.getUnit(i)
			if pUnit and not pUnit.isNone():
				if pUnit.getOwner() == iNewOwner and pUnit.isPromotionValid(iPristine):
					pUnit.setHasPromotion(iPristine, True)
					if pUnit.isPromotionValid(iWeathering):
						iCount = pUnit.countHasPromotion(iWeathering)
						if iCount > 0:
							for _ in range(iCount):
								if pUnit.isHasPromotion(iWeathering):
									pUnit.setHasPromotion(iWeathering, False)
								else:
									break # Stop looping early if they run out of stacks

	return

def onCityAcquiredAndKept(self, argsList):
	iPlayer, pCity = argsList
	for iBuilding in getPopGrowthBuildings():
		if pCity.getNumBuilding(iBuilding) > 0:
			pCity.changePopulation(1)

def cannotCreate(self,argsList):
		pCity			= argsList[0]
		eProject		= argsList[1]
		bContinue		= argsList[2]
		bTestVisible	= argsList[3]
		gc				= CyGlobalContext()
		pPlayer			= gc.getPlayer(pCity.getOwner())
		pTeam			= gc.getTeam(pPlayer.getTeam())
		bAI				= not pPlayer.isHuman()
		eCiv			= pPlayer.getCivilizationType()
		iReligion		= pPlayer.getStateReligion()
		Manager			= CvEventInterface.getEventManager()


		##Stonemen cannot do Stone Dance if the city's population is equal to the current number of cities'
		if eProject == gc.getInfoTypeForString("PROJECT_STONEMAN_SETTLER"):
			iNumCities = pPlayer.getNumCities()
			iUnhealthy = pCity.badHealth(False)
			iHealthy = pCity.goodHealth()
			iHappy = pCity.happyLevel()
			iUnhappy = pCity.unhappyLevel(0)

			if iNumCities > 1:
				if iUnhealthy > iHealthy or iUnhappy > iHappy:
					return True

			#if pCity.getPopulation() <= iNumCities:
				#return True

			#AI is blocked from the project if they don't have at least 2 maidens that are below level 4, with the exception of them having only 1 city'

			iType1 = gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER")
			iType2 = gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER")

			bHasValidUnits = False
			iType3 = gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN")
			iType4 = gc.getInfoTypeForString("UNIT_STONEMAN_SAINT")
			#iType5 = gc.getInfoTypeForString("UNIT_STONEMAN_HEALER")

			iCount = -1 
			iTrueCount = 0

			(loopUnit, iterVal) = pPlayer.firstUnit(False)
			while loopUnit:
				if not loopUnit.isNone() and not loopUnit.isDead():
					if loopUnit.getUnitType() == iType1 or loopUnit.getUnitType() == iType2:
						return True
					if loopUnit.getUnitType() == iType3 or loopUnit.getUnitType() == iType4:
						bHasValidUnits = True
						if loopUnit.getLevel() < 5:
							iCount += 1 #AI won't sacrifice maiden that is level 5 or have been around for a while
				(loopUnit, iterVal) = pPlayer.nextUnit(iterVal, False)
				
			if not bHasValidUnits:
				return True

			if not pPlayer.isHuman() and iCount < 1 and iNumCities > 1:
				return True

def onCityBuilt(self, argsList):
	'City Built'
	pCity 		= argsList[0]
	pPlot		= pCity.plot()
	gc 			= CyGlobalContext()
	iOwner		= pCity.getOwner()
	pPlayer		= gc.getPlayer(iOwner)
	eCiv 		= pPlayer.getCivilizationType()

	for iBuilding in getPopGrowthBuildings():
		if pCity.getNumBuilding(iBuilding) > 0:
			pCity.changePopulation(1)

	##Converts all maidens back into their non-settler forms
	if eCiv == gc.getInfoTypeForString('CIVILIZATION_STONEMEN'):
		CvUtil.pyPrint("DEBUG STONEMEN: converting settlers back, should ignore plot at (" + str(pPlot.getX()) + "," + str(pPlot.getY()) + ")")
		pPlayer.setFlagValue(gc.getInfoTypeForString("TXT_KEY_FLAG_STONEMAN_SETTLEACTIVE"), 0)
		convertManyStoneMaidens(iOwner, gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER"), gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN"), pPlot)
		convertManyStoneMaidens(iOwner, gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER"), gc.getInfoTypeForString("UNIT_STONEMAN_SAINT"), pPlot)
		#convertManyStoneMaidens(iOwner, gc.getInfoTypeForString("UNIT_STONEMAN_HEALER_SETTLER"), gc.getInfoTypeForString("UNIT_STONEMAN_HEALER"))

def onProjectBuilt(self, argsList):
	'Project Completed'
	pCity, iProjectType = argsList

	gc				= CyGlobalContext()
	cf				= self.cf
	iPlayer 		= pCity.getOwner()
	pPlayer			= gc.getPlayer(iPlayer)

	##Converts all maidens into their settler forms
	if iProjectType == gc.getInfoTypeForString("PROJECT_STONEMAN_SETTLER"):
		pPlayer.setFlagValue(gc.getInfoTypeForString("TXT_KEY_FLAG_STONEMAN_SETTLEACTIVE"), 1)
		convertManyStoneMaidens(iPlayer, gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN"), gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER"))
		convertManyStoneMaidens(iPlayer, gc.getInfoTypeForString("UNIT_STONEMAN_SAINT"), gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER"))
		#convertManyStoneMaidens(iPlayer, gc.getInfoTypeForString("UNIT_STONEMAN_HEALER"), gc.getInfoTypeForString("UNIT_STONEMAN_HEALER_SETTLER"))

def convertSingleStoneMaiden(iPlayer, pUnit, iUnitTypeOld, iUnitTypeNew):
	iEffect = gc.getInfoTypeForString("EFFECT_SPELL1")
	pPlayer = gc.getPlayer(iPlayer)
	if pPlayer.isNone() or not pPlayer.isAlive():
		return

	if pUnit.isNone() or pUnit.getUnitType() == iUnitTypeNew:
		return

	if iUnitTypeOld == -1 or iUnitTypeNew == -1:
		return

	iX = pUnit.getX()
	iY = pUnit.getY()

    # Spawn the new unit on the exact same tile
	iUnitAi = UnitAITypes.NO_UNITAI
	if iUnitTypeNew == gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER") or iUnitTypeNew == gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER"):
		iUnitAi = UnitAITypes.UNITAI_SETTLE

	pNewUnit = pPlayer.initUnit(iUnitTypeNew, iX, iY, iUnitAi, DirectionTypes.DIRECTION_SOUTH)
        
    # Automatically copies XP, Level, Promotions, Damage, Name, and kills pOldUnit
	pNewUnit.convert(pUnit)
						
def convertManyStoneMaidens(iPlayer, iUnitTypeOld, iUnitTypeNew, pPlot = None):
	iEffect = gc.getInfoTypeForString("EFFECT_SPELL1")
	pPlayer = gc.getPlayer(iPlayer)
	if pPlayer.isNone() or not pPlayer.isAlive():
		return

	if iUnitTypeOld == -1 or iUnitTypeNew == -1:
		return

	lUnitsToConvert = []
	(loopUnit, iterVal) = pPlayer.firstUnit(False)
	while loopUnit:
		if not loopUnit.isNone() and not loopUnit.isDead():
			if loopUnit.getUnitType() == iUnitTypeOld:
				if pPlot is None:
					if loopUnit.getLevel() >= 5 and (iUnitTypeNew == gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER") or iUnitTypeNew == gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER")):
						continue #AI won't sacrifice maiden that is level 5 or have been around for a while
				lUnitsToConvert.append(loopUnit)
		(loopUnit, iterVal) = pPlayer.nextUnit(iterVal, False)

	bSkippedUnit = False
	for pOldUnit in lUnitsToConvert:
		iX = pOldUnit.getX()
		iY = pOldUnit.getY()
		CvUtil.pyPrint("DEBUG STONEMEN: found candidate at (" + str(iX) + "," + str(iY) + ")")

		if pPlot is not None:
			if iX == pPlot.getX() and iY == pPlot.getY() and not bSkippedUnit:
				if isFoundingUnit(pOldUnit, pPlot, iX, iY):
					CvUtil.pyPrint("DEBUG STONEMEN: this one should be ignored")
					bSkippedUnit = True
					continue

		pNewUnit = pPlayer.initUnit(iUnitTypeNew, iX, iY, UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
		pNewUnit.convert(pOldUnit)
		if pPlot is None:
			CyEngine().triggerEffect(iEffect, pOldUnit.plot().getPoint())

def isFoundingUnit(pUnit, pPlot, iX, iY):
	CvUtil.pyPrint("DEBUG STONEMEN: checking if founding unit at (" + str(pPlot.getX()) + "," + str(pPlot.getY()) + ")")
	if iX != pPlot.getX() or iY != pPlot.getY():
		return False

	CvUtil.pyPrint("DEBUG STONEMEN: checking mission type for unit at (" + str(pPlot.getX()) + "," + str(pPlot.getY()) + ")")
	# 1. Check if the unit's selection group still explicitly holds MISSION_FOUND
	pGroup = pUnit.getGroup()
	if not pGroup.isNone() and pGroup.getLengthMissionQueue() > 0:
		pMissionData = pGroup.getMissionFromQueue(0)
		CvUtil.pyPrint("DEBUG STONEMEN: unit mission at (" + str(pPlot.getX()) + "," + str(pPlot.getY()) + ") is " + str(pMissionData.eMissionType)+ "")
		if pMissionData is not None and pMissionData.eMissionType == MissionTypes.MISSION_FOUND:
			return True

	CvUtil.pyPrint("DEBUG STONEMEN: checking moves left for unit at (" + str(pPlot.getX()) + "," + str(pPlot.getY()) + ")")
	# 2. CvUnit::found() calls finishMoves() on the founding unit right before onCityBuilt fires
	if not pUnit.canMove():
		return True

	return False

def onSelectionGroupPushMission(self, argsList):
	'selection group mission'
	eOwner		= argsList[0]
	eMission	= argsList[1]
	iNumUnits	= argsList[2]
	listUnitIds	= argsList[3]

	pPlayer = gc.getPlayer(eOwner)
	iCiv  = pPlayer.getCivilizationType()

	if iCiv == getInfoType("CIVILIZATION_STONEMEN") and listUnitIds:
		pUnit = pPlayer.getUnit(listUnitIds[0])
		if pUnit and not pUnit.isNone():
			pPlot = pUnit.plot()
			if pPlot and pPlot.isCity():
				pCity = pPlot.getPlotCity()
				if eMission == MissionTypes.MISSION_GREAT_WORK:
					#pCity.changePopulation(1)
					pCity.changeExtraHappiness(5)

				if eMission == MissionTypes.MISSION_HURRY:
					pCity.changeExtraHealth(5)

			if eMission == MissionTypes.MISSION_DISCOVER:
				for i in range(pPlot.getNumUnits()):
					pLoopUnit = pPlot.getUnit(i)
					if not pLoopUnit.isNone():
						if pLoopUnit.getOwner() == eOwner:
							pLoopUnit.changeExperience(3, -1, False, False, False)
				
	return

def getPopGrowthBuildings():
	szTargetHelp = CyTranslator().getText("TXT_KEY_BUILDING_STONEMAN_POPGROWTH_HELP", ())
	lBuildings = []

	if szTargetHelp:
		for iBuilding in range(gc.getNumBuildingInfos()):
			if szTargetHelp in gc.getBuildingInfo(iBuilding).getHelp():
				lBuildings.append(iBuilding)

	return lBuildings

##Forcing AI Stonemen to do the project before all their cities turn unhealthy or unhappy 
def AI_chooseProduction(self, argsList):
	pCity = argsList[0]
	gc = CyGlobalContext()
	pPlayer = gc.getPlayer(pCity.getOwner())
	eCiv = pPlayer.getCivilizationType()

	if eCiv == gc.getInfoTypeForString('CIVILIZATION_STONEMEN') and not pPlayer.isHuman():
		iProject = gc.getInfoTypeForString("PROJECT_STONEMAN_SETTLER")
		if iProject != -1 and pCity.canCreate(iProject, False, False):
            # Check if every city the player owns is at or over the happy/health cap
			bForceProject = True
			(pLoopCity, iter) = pPlayer.firstCity(False)
			while pLoopCity:
				if pLoopCity:
					if not isCityAtGrowthCap(pLoopCity) or (pLoopCity.isProductionProject() and pLoopCity.getProductionProject() == iProject):
						bForceProject = False
						break
				(pLoopCity, iter) = pPlayer.nextCity(iter, False)

			if bForceProject:
				pCity.pushOrder(OrderTypes.ORDER_CREATE, iProject, -1, False, False, False, False)
				return True

	return False

def isCityAtGrowthCap(pCity):
	iNetHappy = pCity.happyLevel() - pCity.unhappyLevel(0)
	iNetHealth = pCity.goodHealth() - pCity.badHealth(False)
	return (iNetHappy <= 1) or (iNetHealth <= 1)

#If a Settler unit is destroyed, deactivate ritual
def onUnitKilled(self, argsList):
	'Unit Killed'
	pUnit, iKillerPlayer = argsList

	iPlayer = pUnit.getOwner()
	pPlayer = gc.getPlayer(iPlayer)

	iType1 = gc.getInfoTypeForString("UNIT_STONEMAN_MAIDEN_SETTLER")
	iType2 = gc.getInfoTypeForString("UNIT_STONEMAN_SAINT_SETTLER")

	if pUnit.getUnitType() == iType1 or pUnit.getUnitType() == iType2:

		bHasValidUnits = False

		(loopUnit, iterVal) = pPlayer.firstUnit(False)
		while loopUnit:
			if loopUnit != pUnit and not loopUnit.isNone() and not loopUnit.isDead():
				if loopUnit.getUnitType() == iType1 or loopUnit.getUnitType() == iType2:
					bHasValidUnits = True
					break
			(loopUnit, iterVal) = pPlayer.nextUnit(iterVal, False)

		if not bHasValidUnits:
			pPlayer.setFlagValue(gc.getInfoTypeForString("TXT_KEY_FLAG_STONEMAN_SETTLEACTIVE"), 0)