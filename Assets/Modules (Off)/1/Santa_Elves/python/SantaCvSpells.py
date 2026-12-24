import CvUtil
from CvPythonExtensions import *
import PyHelpers
PyPlayer = PyHelpers.PyPlayer

gc = CyGlobalContext()

import CustomFunctions
cf = CustomFunctions.CustomFunctions()

def spellPresents(pCaster):
	git 		= gc.getInfoTypeForString
	pPlayer		= gc.getPlayer(pCaster.getOwner())
	game		= CyGame()

	lWeapons = [

		git("EQUIPMENT_TREASURE"),
	]
	(loopCity, iter) = pPlayer.firstCity(False)

	while(loopCity):
		pPlot = loopCity.plot()
		if not pPlot.isNone():
			for i in range(loopCity.getPopulation()):
				iUnit = lWeapons[game.getSorenRandNum(len(lWeapons), "Presents")]
				pPlayer.initUnit(iUnit, pPlot.getX(), pPlot.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
		(loopCity, iter) = pPlayer.nextCity(iter, False)


