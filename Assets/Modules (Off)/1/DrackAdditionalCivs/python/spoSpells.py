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

PyInfo			  = PyHelpers.PyInfo
PyPlayer			= PyHelpers.PyPlayer
gc				  = CyGlobalContext()
localText		   = CyTranslator()
cf				  = CustomFunctions.CustomFunctions()
git					= gc.getInfoTypeForString

def reqEatMana(caster):
	pPlot		= caster.plot()
	iTeam 		= caster.getTeam()
	iBonus 		= pPlot.getBonusType(iTeam)
 
	if iBonus == -1:
		return False
 
	spoManaCore = git("PROMOTION_SPO_MANA_CORE")
 
	if caster.isHasPromotion(spoManaCore):
		return False
	
	bonusClassTypeMana  = git("BONUSCLASS_MANA")
	bonusClassRawMana 	= git("BONUSCLASS_RAWMANA")
	
	iBonusInfo 	= gc.getBonusInfo(iBonus)
	iBonusClass = iBonusInfo.getBonusClassType()
 
	if iBonusClass == bonusClassTypeMana:
		return True
	
	if iBonusClass == bonusClassRawMana:
		return True
	
	return False

def spellEatMana(pCaster):
	pPlot		= pCaster.plot()
	manaCore 	= git("PROMOTION_SPO_MANA_CORE")
	
	pCaster.setHasPromotion(manaCore,True)
	pPlot.setBonusType(-1)
	
def reqDropManaCore(caster):
	manaCore 	= git("PROMOTION_SPO_MANA_CORE")
	spoInfected 	= git("PROMOTION_SPO_INFECTED")
	pPlot		= caster.plot()
	iTeam 		= caster.getTeam()
	iBonus 		= pPlot.getBonusType(iTeam)
	 
	if iBonus != -1:
		return False

	if pPlot.isCity():
		return False

	if not caster.isHasPromotion(manaCore):
		return False

	if caster.isHasPromotion(spoInfected):
		return False
	
	return True

def spellDropManaCore(pCaster):
	manaCore 		= git("PROMOTION_SPO_MANA_CORE")
	rawManaBonus 	= git("BONUS_MANA")
	pPlot			= pCaster.plot()
	
	pCaster.setHasPromotion(manaCore,False)
	pPlot.setBonusType(rawManaBonus)

def spreadSpoMushrooms(pUnit):
	map 	= CyMap()
	pPlot 	= map.plot(pUnit.getX(), pUnit.getY())
	
	featureShroomwood 				= git("FEATURE_MUSHROOM_FOREST")
	featureShroomwoodAncient 		= git("FEATURE_DARK_MUSHROOMS")
	
	iFeature = pPlot.getFeatureType()
 
	if iFeature == featureShroomwoodAncient:
		return

	if iFeature == featureShroomwood:
		return

	pPlot.setFeatureType(featureShroomwood, 0)
	
def postCombatSporeExplode(pCaster, pOpponent):
	spreadSpoMushrooms(pCaster)
	spreadSpoMushrooms(pOpponent)

	pOpponent.doDamage(20, 100, pCaster, git('DAMAGE_POISON'), False)
