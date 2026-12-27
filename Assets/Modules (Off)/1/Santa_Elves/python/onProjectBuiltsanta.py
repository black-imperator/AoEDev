# Sid Meier's Civilization 4
# Frozen originally created by TC01
# Updated by Derf for Ashes of Erebus compatibility
# python amended to line up with modular format by LPlate

from CvPythonExtensions import *
import CvUtil
import CvScreensInterface
import CvDebugTools
import CvWBPopups
import PyHelpers
import Popup as PyPopup
import CvCameraControls
import CvTopCivs
import sys
import CvWorldBuilderScreen
import CvAdvisorUtils
import CvTechChooser
import pickle

import random

import CvIntroMovieScreen
import CustomFunctions
import ScenarioFunctions

#FfH: Card Game: begin
import CvSomniumInterface
import CvCorporationScreen
#FfH: Card Game: end

#FfH: Added by Kael 10/15/2008 for OOS Logging
import OOSLogger
#FfH: End Add

import Blizzards		#Added in Frozen: Blizzards: TC01

## *******************
## Modular Python: ANW 16-feb-2010
##                     29-may-2010
##                     20-aug-2010
## ArcticNightWolf on CivFanatics
## ArcticNightWolf@gmail.com

# For dynamic plugin loading
import imp    # dynamic importing of libraries
#import glob   # Unix style pathname pattern expansion
import os     # Windows style pathname
import CvPath # path to current assets
import inspect

# Maps modules to the function name
# Syntax: {'functionName': [module1, module2]}
command = {}
# globals
cf = CustomFunctions.CustomFunctions()
gc = CyGlobalContext()
localText = CyTranslator()
PyPlayer = PyHelpers.PyPlayer
PyInfo = PyHelpers.PyInfo
sf = ScenarioFunctions.ScenarioFunctions()

#import GreyFoxCustom
import FoxDebug
import FoxTools
import time
from BasicFunctions import *

FoxGlobals = {
	"USE_DEBUG_WINDOW" 		: False,
	"USE_AIAUTOPLAY_SOUND" 	: True,
}
SoundSettings = {
	"SOUND_MASTER_VOLUME" 	: 0,
	"SOUND_SPEECH_VOLUME" 	: 0,
	"SOUND_MASTER_NO_SOUND" : False,
}


def onProjectBuilt(self, argsList):
	'Project Completed'
	pCity, iProjectType = argsList
		
	gc = CyGlobalContext() 
	cf				= self.cf
	getInfoType		= gc.getInfoTypeForString
	getPlayer 		= gc.getPlayer
	game 			= CyGame()
	map 			= CyMap()
	iNumPlots 		= map.numPlots()
	plotByIndex	 	= map.plotByIndex
	iPlayer 		= pCity.getOwner()
	pPlayer 		= getPlayer(iPlayer)
	iMaxPlayer 		= gc.getMAX_PLAYERS()
	Civ				= self.Civilizations
	eCiv			= pPlayer.getCivilizationType()
	isOption 		= game.isOption
	iTeam 			= pPlayer.getTeam()
	iOrcPlayer 		= gc.getORC_PLAYER()
	iAnimalPlayer 	= gc.getANIMAL_PLAYER()
	getTeam	 		= gc.getTeam
	iDemonPlayer 	= gc.getDEMON_PLAYER()
	randNum 		= game.getSorenRandNum
	Religion		= self.Religions
	Terrain 		= self.Terrain
	Unit			= self.Units["Generic"]
	Animal 			= self.Units["Animal"]
	Frozen 			= self.Units["Frozen"]
	Promo			= self.Promotions["Effects"]
	Tech			= self.Techs
	Generic 		= self.Promotions["Generic"]
	Race  			= self.Promotions["Race"]
	UnitClass		= self.UnitClasses
	Project			= self.Projects
	initUnit		= pPlayer.initUnit
	iNoPlayer 		= PlayerTypes.NO_PLAYER
	iNoAI			= UnitAITypes.NO_UNITAI
	iNorth 			= DirectionTypes.DIRECTION_NORTH
	iSouth 			= DirectionTypes.DIRECTION_SOUTH
	iRel			= pPlayer.getStateReligion()
	iX = pCity.getX(); iY = pCity.getY()

	if iProjectType == Project["Ascension"]:

		if eCiv == gc.getInfoTypeForString('CIVILIZATION_SANTA_ELVES'):
			initUnit( getInfoType('UNIT_SANTA_ASCENDED'), iX, iY, iNoAI, iSouth)
			for iPlot in xrange(iNumPlots):
				pSantaPlot = plotByIndex(iPlot)
				for iUnit in xrange(pSantaPlot.getNumUnits()):
					pSanta = pSantaPlot.getUnit(iUnit)
					if pSanta.getUnitType() == getInfoType('UNIT_SANTA'):
						pSanta.kill(False, -1)