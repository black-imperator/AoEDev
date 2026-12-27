import PyHelpers

import FoxDebug
import FoxTools
import time
from BasicFunctions import *
import CustomFunctions

cf = CustomFunctions.CustomFunctions()
gc = CyGlobalContext()
localText = CyTranslator()
PyPlayer = PyHelpers.PyPlayer
getInfoType = gc.getInfoTypeForString

def doPopItinnu(argsList):
	kTriggeredData = argsList[0]
	pPlayer = gc.getPlayer(kTriggeredData.ePlayer)
	pTomb = pPlayer.getCapitalCity()
	if not CyGame().isUnitClassMaxedOut(getInfoType('UNITCLASS_STONEMAN_ITINNU'), 0):
		newUnit = pPlayer.initUnit(getInfoType('UNIT_STONEMAN_ITINNU'), pTomb.getX(), pTomb.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)

def canTriggerStonemen(argsList):
	kTriggeredData = argsList[0]
	iPlayer = kTriggeredData.ePlayer
	pPlayer = gc.getPlayer(iPlayer)
	return pPlayer.getCivilizationType() == getInfoType("CIVILIZATION_STONEMEN")