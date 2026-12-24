## Sid Meier's Civilization 4
## Copyright Firaxis Games 2005

from CvPythonExtensions import *
from BasicFunctions import *
import CvUtil
import Popup as PyPopup
import PyHelpers
import CvScreenEnums
import CvCameraControls
import CvEventInterface


# globals
#gc = CyGlobalContext()
PyPlayer = PyHelpers.PyPlayer

from collections import deque

def onBeginPlayerTurn(self, argsList):
	'Called at the beginning of a players turn'
	iGameTurn, iPlayer	= argsList
	gc 			= CyGlobalContext()
	game 		= CyGame()
	Civ		 	= gc.getInfoTypeForString('CIVILIZATION_DRACKA_SPO')
	git			= gc.getInfoTypeForString
	getRandNum	= game.getSorenRandNum
	pPlayer		= gc.getPlayer(iPlayer)
	iCiv		= pPlayer.getCivilizationType()
 
	if(iCiv != Civ):
		return
 
	map 			= CyMap()
 
	featureShroomwood 				= git("FEATURE_MUSHROOM_FOREST")
	featureShroomwoodAncient 		= git("FEATURE_DARK_MUSHROOMS")
	featureVulcano 					= git("FEATURE_VOLCANO")
	featureFlames 					= git("FEATURE_FLAMES")
	
	featuresToNotOverride = [featureVulcano, featureFlames]
 
	terrainOcean 		= git("TERRAIN_OCEAN")
	terrainCoast		= git("TERRAIN_COAST")
	terrainDeepOcean 	= git("TERRAIN_OCEAN_DEEP")
	terrainMarsh		= git("TERRAIN_MARSH")
 
	bSpoMyceliumI	= git("BUILDING_SPO_MYCELIUM_I")
	bSpoMyceliumII	= git("BUILDING_SPO_MYCELIUM_II")
	bSpoMyceliumIII	= git("BUILDING_SPO_MYCELIUM_III")
 
	(pCity, iter) = pPlayer.firstCity(False)
 
	while(pCity):
		# Decide Range of City
		if pCity.isHasBuilding(bSpoMyceliumIII):
			iRange = 3
			iIsAllowedAncientShrooms = True
		elif pCity.isHasBuilding(bSpoMyceliumII):
			iRange = 2
			iIsAllowedAncientShrooms = False
		elif pCity.isHasBuilding(bSpoMyceliumI):
			iRange = 1
			iIsAllowedAncientShrooms = False
		else:
			iRange = 0
			iIsAllowedAncientShrooms = False
	 
		# Get City Plot
		pCityPlot = pCity.plot()

		# Fallback if invalid Plot
		if pCityPlot == None: 
			(pCity, iter) = pPlayer.nextCity(iter, False)
			continue
  
		# Collect Plots
		lPlots = []
		lPlots.append(pCityPlot)
		for x, y in plotsInRange(pCityPlot.getX(), pCityPlot.getY(), iRange):
			iPlot = map.plot(x, y)
			if iPlot == None: continue
			lPlots.append(iPlot)
  
		# Go over all Plots
		for iPlot in lPlots:
			# Check if Plot is not owned by User
			iOwner 	= iPlot.getOwner()
			if (iPlot.isOwned() & iOwner != iPlayer):
				continue
			
			iFeature 			= iPlot.getFeatureType()
			iTerrain 			= iPlot.getTerrainType()
			bPeak				= iPlot.isPeak()
   
			# Peaks and Oceans are not Terraformed
			if bPeak: continue
			if iTerrain == terrainOcean: continue
			if iTerrain == terrainCoast: continue
			if iTerrain == terrainDeepOcean: continue
      
			# Check if Plot has invalid Feature
			if iFeature in featuresToNotOverride:
				continue
      
			# Maybe Transform Terrain to Marsh
			if iTerrain != terrainMarsh:
				if getRandNum(100, "Spo Marsh Terraform") < 25:
					iPlot.setTerrainType(terrainMarsh, True, True )
				continue	

			# Check if Plot has Ancient Mushrooms already
			if iFeature == featureShroomwoodAncient:
				continue

			if iIsAllowedAncientShrooms == True:
				if getRandNum(100, "Spo Ancient Shroom Terraform") < 25:
					iPlot.setFeatureType(featureShroomwoodAncient, 0)
			else:
				if iFeature == featureShroomwood:
					continue
				else:
					if getRandNum(100, "Spo Shroom Terraform") < 20:
						iPlot.setFeatureType(featureShroomwood, 0)
	 
		# Set Next City
		(pCity, iter) = pPlayer.nextCity(iter, False)
