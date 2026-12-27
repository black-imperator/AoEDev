#pragma once

// player.h

#ifndef CIV4_PLAYER_H
#define CIV4_PLAYER_H

#include "CvCityAI.h"
#include "CvUnitAI.h"
#include "CvSelectionGroupAI.h"
#include "CvPlotGroup.h"
#include "LinkedList.h"
#include "CvTalkingHeadMessage.h"

class CvDiploParameters;
class CvPopupInfo;
class CvEventTriggerInfo;

typedef std::list<CvTalkingHeadMessage> CvMessageQueue;
typedef std::list<CvPopupInfo*> CvPopupQueue;
typedef std::list<CvDiploParameters*> CvDiploQueue;
typedef stdext::hash_map<int, int> CvTurnScoreMap;
typedef stdext::hash_map<EventTypes, EventTriggeredData> CvEventMap;
typedef std::vector< std::pair<UnitCombatTypes, PromotionTypes> > UnitCombatPromotionArray;
typedef std::vector< std::pair<UnitClassTypes, PromotionTypes> > UnitClassPromotionArray;
typedef std::vector< std::pair<CivilizationTypes, LeaderHeadTypes> > CivLeaderArray;

class CvPlayer
{
public:
	CvPlayer();
	virtual ~CvPlayer();

	DllExport void init(PlayerTypes eID);
	DllExport void setupGraphical();
	DllExport void reset(PlayerTypes eID = NO_PLAYER, bool bConstructorCall = false);

protected:

	void uninit();

public:

	void initFreeState();
	void initFreeUnits();
	void addFreeUnitAI(UnitAITypes eUnitAI, int iCount);
	void addFreeUnit(UnitTypes eUnit, UnitAITypes eUnitAI = NO_UNITAI);

	int startingPlotRange() const;																																									// Exposed to Python
	bool startingPlotWithinRange(CvPlot* pPlot, PlayerTypes ePlayer, int iRange, int iPass) const;									// Exposed to Python
	int startingPlotDistanceFactor(CvPlot* pPlot, PlayerTypes ePlayer, int iRange) const;
	int findStartingArea() const;
	CvPlot* findStartingPlot(bool bRandomize = false);																																									// Exposed to Python

	CvPlotGroup* initPlotGroup(CvPlot* pPlot);

	CvCity* initCity(int iX, int iY, bool bBumpUnits, bool bUpdatePlotGroups);																																// Exposed to Python
	void acquireCity(CvCity* pCity, bool bConquest, bool bTrade, bool bUpdatePlotGroups);																							// Exposed to Python
	void killCities();																																												// Exposed to Python
	CvWString getNewCityName() const;																																								// Exposed to Python
	void getCivilizationCityName(CvWString& szBuffer, CivilizationTypes eCivilization) const;
	bool isCityNameValid(CvWString& szName, bool bTestDestroyed = true) const;

	CvUnit* initUnit(UnitTypes eUnit, int iX, int iY, UnitAITypes eUnitAI = NO_UNITAI, DirectionTypes eFacingDirection = NO_DIRECTION);							// Exposed to Python
	void disbandUnit(bool bAnnounce);																																					// Exposed to Python
	void killUnits();																																													// Exposed to Python

	CvSelectionGroup* cycleSelectionGroups(CvUnit* pUnit, bool bForward, bool bWorkers, bool* pbWrap);

	bool hasTrait(TraitTypes eTrait) const;	// Exposed to Python
	bool isHasMaxLevelTrait(TraitTypes eTrait) const;
	int getNextGainableTrait(TraitTypes eTrait) const;
	int getMaxOwnedTrait(TraitTypes eTrait) const;
	void initValidTraitTriggers(bool bFirstTime=true);
	void doTraitTriggers(TraitHookTypes eTraitHook, const TraitTriggeredData* kData);
	int getTraitPoints(TraitTypes eTrait) const;
	void setTraitPoints(TraitTypes eTrait, int iNewValue);
	void changeTraitPoints(TraitTypes eTrait, int iChange);
	int getMinRequiredPoints(TraitTypes eTrait) const;
	int getMinRequiredPointsNextTrait(TraitTypes eTrait) const;
	void handleTraitLevels(TraitTypes eTrait, int iChange);
	int getNumTraitPerClass(TraitClassTypes eClass) const;
	void setNumTraitPerClass(TraitClassTypes eClass, int iNewValue);
	void changeNumTraitPerClass(TraitClassTypes eClass, int iChange);
	int getNumMaxTraitPerClass(TraitClassTypes eClass) const;
	void setNumMaxTraitPerClass(TraitClassTypes eClass, int iNewValue);
	void changeNumMaxTraitPerClass(TraitClassTypes eClass, int iChange);
	bool isValidTraitTrigger(TraitTriggerTypes eTrigger) const;
	void setValidTraitTrigger(TraitTriggerTypes eTrigger,bool iChange);
	DllExport bool isHuman() const;																																							// Exposed to Python
	DllExport void updateHuman();
	DllExport bool isBarbarian() const;																																					// Exposed to Python

	DllExport const wchar* getName(uint uiForm = 0) const;																											// Exposed to Python
	DllExport const wchar* getNameKey() const;																																	// Exposed to Python
	DllExport const wchar* getCivilizationDescription(uint uiForm = 0) const;																		// Exposed to Python
	DllExport const wchar* getCivilizationDescriptionKey() const;																								// Exposed to Python
	DllExport const wchar* getCivilizationShortDescription(uint uiForm = 0) const;															// Exposed to Python
	DllExport const wchar* getCivilizationShortDescriptionKey() const;																					// Exposed to Python
	DllExport const wchar* getCivilizationAdjective(uint uiForm = 0) const;																			// Exposed to Python
	DllExport const wchar* getCivilizationAdjectiveKey() const;																									// Exposed to Python
	DllExport CvWString getFlagDecal() const;																																		// Exposed to Python
	DllExport bool isWhiteFlag() const;																																					// Exposed to Python
	DllExport const wchar* getStateReligionName(uint uiForm = 0) const;																					// Exposed to Python
	DllExport const wchar* getStateReligionKey() const;																													// Exposed to Python
	DllExport const CvWString getBestAttackUnitName(uint uiForm = 0) const;																								// Exposed to Python
	DllExport const CvWString getWorstEnemyName() const;																																	// Exposed to Python
	const wchar* getBestAttackUnitKey() const;																																	// Exposed to Python
	DllExport ArtStyleTypes getArtStyleType() const;																														// Exposed to Python
	DllExport const TCHAR* getUnitButton(UnitTypes eUnit) const;																														// Exposed to Python

	void doTurn();
	void doTurnUnits();

	void verifyCivics();

	void updatePlotGroups();

	void updateYield();
	void updateMaintenance();
	void updatePowerHealth();
	void updateExtraBuildingHappiness();
	void updateExtraBuildingHealth();
	void updateFeatureHappiness();
	void updateReligionHappiness();
	void updateExtraSpecialistClassYield();
	void updateExtraSpecialistClassCommerce();
	void updateCommerce(CommerceTypes eCommerce);
	void updateCommerce();
	void updateBuildingCommerce();
/*************************************************************************************************/
/**	Stasis									11/17/09								Valkrionn	**/
/**																								**/
/**			Adds new commerces to Religions			**/
/*************************************************************************************************/
	void updateReligion();
/*************************************************************************************************/
/**	Stasis									END													**/
/*************************************************************************************************/
	void updateCorporation();
	void updateCityPlotYield();
	void updateCitySight(bool bIncrement, bool bUpdatePlotGroups);
	void updateTradeRoutes();
	void updatePlunder(int iChange, bool bUpdatePlotGroups);

	void updateTimers();

	DllExport bool hasReadyUnit(bool bAny = false) const;
	DllExport bool hasAutoUnit() const;
	DllExport bool hasBusyUnit() const;

/************************************************************************************************/
/* UNOFFICIAL_PATCH                       12/07/09                             EmperorFool      */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	// Free Tech Popup Fix
	bool isChoosingFreeTech() const;
	void setChoosingFreeTech(bool bValue);
	bool isUpdatePlotGroups() const;
	void setUpdatePlotGroups(bool bValue);
	bool isRunningCityUpdate() const;
	void setRunningCityUpdate(bool bValue);
	/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/
	DllExport void chooseTech(int iDiscover = 0, CvWString szText = "", bool bFront = false);				// Exposed to Python

	int calculateScore(bool bFinal = false, bool bVictory = false);

	int findBestFoundValue() const;																																				// Exposed to Python

	int upgradeAllPrice(UnitTypes eUpgradeUnit, UnitTypes eFromUnit);

/************************************************************************************************/
/* BETTER_BTS_AI_MOD                      11/14/09                                jdog5000      */
/*                                                                                              */
/* General AI                                                                                   */
/************************************************************************************************/
	int countReligionSpreadUnits(CvArea* pArea, ReligionTypes eReligion, bool bIncludeTraining = false) const;														// Exposed to Python
	int countCorporationSpreadUnits(CvArea* pArea, CorporationTypes eCorporation, bool bIncludeTraining = false) const;														// Exposed to Python
/************************************************************************************************/
/* BETTER_BTS_AI_MOD                       END                                                  */
/************************************************************************************************/
	int countNumCoastalCities() const;																																		// Exposed to Python
	int countNumCoastalCitiesByArea(CvArea* pArea) const;																									// Exposed to Python
	int countTotalCulture() const;																																				// Exposed to Python
	int countOwnedBonuses(BonusTypes eBonus) const;																												// Exposed to Python
	int countUnimprovedBonuses(CvArea* pArea, CvPlot* pFromPlot = NULL) const;														// Exposed to Python
	int countCityFeatures(FeatureTypes eFeature) const;																										// Exposed to Python
	int countNumBuildings(BuildingTypes eBuilding) const;																									// Exposed to Python
	DllExport int countNumCitiesConnectedToCapital() const;																								// Exposed to Python
	int countPotentialForeignTradeCities(CvArea* pIgnoreArea = NULL) const;																// Exposed to Python
	int countPotentialForeignTradeCitiesConnected() const;																								// Exposed to Python

	DllExport bool canContact(PlayerTypes ePlayer) const;																									// Exposed to Python
	void contact(PlayerTypes ePlayer);																															// Exposed to Python
	DllExport void handleDiploEvent(DiploEventTypes eDiploEvent, PlayerTypes ePlayer, int iData1, int iData2);
	bool canTradeWith(PlayerTypes eWhoTo) const;																													// Exposed to Python
	bool canReceiveTradeCity() const;
	DllExport bool canTradeItem(PlayerTypes eWhoTo, TradeData item, bool bTestDenial = false) const;			// Exposed to Python
	DllExport DenialTypes getTradeDenial(PlayerTypes eWhoTo, TradeData item) const;												// Exposed to Python
	bool canTradeNetworkWith(PlayerTypes ePlayer) const;																									// Exposed to Python
	int getNumAvailableBonuses(BonusTypes eBonus) const;																									// Exposed to Python
	DllExport int getNumTradeableBonuses(BonusTypes eBonus) const;																				// Exposed to Python
	int getNumTradeBonusImports(PlayerTypes ePlayer) const;																								// Exposed to Python
	bool hasBonus(BonusTypes eBonus) const;									// Exposed to Python

	bool isTradingWithTeam(TeamTypes eTeam, bool bIncludeCancelable) const;
	bool canStopTradingWithTeam(TeamTypes eTeam, bool bContinueNotTrading = false) const;																										// Exposed to Python
	void stopTradingWithTeam(TeamTypes eTeam);																											// Exposed to Python
	void killAllDeals();																																						// Exposed to Python

	void findNewCapital();																																					// Exposed to Python
	DllExport int getNumGovernmentCenters() const;																												// Exposed to Python

	DllExport bool canRaze(CvCity* pCity) const;																													// Exposed to Python
	void raze(CvCity* pCity);																																				// Exposed to Python
	void disband(CvCity* pCity);																																		// Exposed to Python

	bool canReceiveGoody(CvPlot* pPlot, GoodyTypes eGoody, CvUnit* pUnit) const;													// Exposed to Python
	void receiveGoody(CvPlot* pPlot, GoodyTypes eGoody, CvUnit* pUnit);															// Exposed to Python
	void doGoody(CvPlot* pPlot, CvUnit* pUnit);																											// Exposed to Python

	DllExport bool canFound(int iX, int iY, bool bTestVisible = false) const;															// Exposed to Python
	void found(int iX, int iY,CvUnit* pFoundingUnit=NULL);																																			// Exposed to Python

	DllExport bool canTrain(UnitTypes eUnit, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false) const;										// Exposed to Python
/*************************************************************************************************/
/**	AITweak								15/07/10										Snarko	**/
/**																								**/
/**			Teaching AI which buildings it will be able to build and which it will not			**/
/*************************************************************************************************/
/**								---- Start Original Code ----									**
	bool canConstruct(BuildingTypes eBuilding, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false) const;	// Exposed to Python
/**								----  End Original Code  ----									**/
	bool canConstruct(BuildingTypes eBuilding, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false, bool bIgnoreTech = false, bool bStillValid=false) const;	// Exposed to Python
/*************************************************************************************************/
/**	AITweak									END													**/
/*************************************************************************************************/
	bool canCreate(ProjectTypes eProject, bool bContinue = false, bool bTestVisible = false) const;							// Exposed to Python
	bool canMaintain(ProcessTypes eProcess, bool bContinue = false) const;																			// Exposed to Python
	bool isProductionMaxedUnitClass(UnitClassTypes eUnitClass) const;																						// Exposed to Python
	bool isProductionMaxedBuildingClass(BuildingClassTypes eBuildingClass, bool bAcquireCity = false) const;		// Exposed to Python
	bool isProductionMaxedProject(ProjectTypes eProject) const;																									// Exposed to Python
	DllExport int getProductionNeeded(UnitTypes eUnit) const;																										// Exposed to Python
	DllExport int getProductionNeeded(BuildingTypes eBuilding) const;																						// Exposed to Python
	DllExport int getProductionNeeded(ProjectTypes eProject) const;																							// Exposed to Python
	int getProductionModifier(UnitTypes eUnit) const;
	int getProductionModifier(BuildingTypes eBuilding) const;
	int getProductionModifier(ProjectTypes eProject) const;

	DllExport int getBuildingClassPrereqBuilding(BuildingTypes eBuilding, BuildingClassTypes ePrereqBuildingClass, int iExtra = 0) const;	// Exposed to Python
	void removeBuildingClass(BuildingClassTypes eBuildingClass);																		// Exposed to Python
	void processBuilding(BuildingTypes eBuilding, int iChange, CvArea* pArea);

	int getBuildCost(const CvPlot* pPlot, BuildTypes eBuild) const;
	bool canBuild(const CvPlot* pPlot, BuildTypes eBuild, bool bTestEra = false, bool bTestVisible = false) const;	// Exposed to Python
	RouteTypes getBestRoute(CvPlot* pPlot = NULL) const;																						// Exposed to Python
	int getImprovementUpgradeRate() const;																													// Exposed to Python
/*************************************************************************************************/
/**	Speedup								11/02/12										Snarko	**/
/**																								**/
/**				Sometimes called thousands of times per turn, which is slow						**/
/*************************************************************************************************/
	void updateRouteCache();
	RouteTypes getBestRouteCache() const;
/*************************************************************************************************/
/**	Speedup									END													**/
/*************************************************************************************************/

	int calculateTotalYield(YieldTypes eYield) const;																											// Exposed to Python
	int calculateTotalExports(YieldTypes eYield) const;																										// Exposed to Python
	int calculateTotalImports(YieldTypes eYield) const;																										// Exposed to Python
/*************************************************************************************************/
/**	TradeCommerceModifiers	 				09/05/10								Valkrionn	**/
/**																								**/
/**									Allows trade to grant culture								**/
/*************************************************************************************************/
	int calculateTotalCommerceExports(CommerceTypes eCommerce) const;																										// Exposed to Python
	int calculateTotalCommerceImports(CommerceTypes eCommerce) const;
/*************************************************************************************************/
/**	END																							**/
/*************************************************************************************************/																										// Exposed to Python


	int calculateTotalCityHappiness() const;																															// Exposed to Python
	int calculateTotalCityUnhappiness() const;																														// Exposed to Python

	int calculateTotalCityHealthiness() const;																														// Exposed to Python
	int calculateTotalCityUnhealthiness() const;																													// Exposed to Python

	int calculateUnitCost(int& iFreeUnits, int& iFreeMilitaryUnits, int& iPaidUnits, int& iPaidMilitaryUnits, int& iBaseUnitCost, int& iMilitaryCost, int& iExtraCost) const;
	int calculateUnitCost() const;																																				// Exposed to Python
	int calculateUnitSupply(int& iPaidUnits, int& iBaseSupplyCost) const;																	// Exposed to Python
	int calculateUnitSupply() const;																																			// Exposed to Python
	int calculatePreInflatedCosts() const;																																// Exposed to Python
	int calculateInflationRate() const;																																		// Exposed to Python
	int calculateInflatedCosts() const;																																		// Exposed to Python

	int calculateBaseNetGold() const;
	int calculateBaseNetResearch(TechTypes eTech = NO_TECH) const;   // Exposed to Python
	int calculateResearchModifier(TechTypes eTech) const;   // Exposed to Python
	int calculateGoldRate() const;																																				// Exposed to Python
	int calculateResearchRate(TechTypes eTech = NO_TECH) const;																						// Exposed to Python
	int calculateTotalCommerce() const;

	bool isResearch() const;																																							// Exposed to Python
	DllExport bool canEverResearch(TechTypes eTech) const;																								// Exposed to Python
	DllExport bool canResearch(TechTypes eTech, bool bTrade = false) const;																// Exposed to Python
	DllExport TechTypes getCurrentResearch() const;																												// Exposed to Python
	bool isCurrentResearchRepeat() const;																																	// Exposed to Python
	bool isNoResearchAvailable() const;																																		// Exposed to Python
	DllExport int getResearchTurnsLeft(TechTypes eTech, bool bOverflow) const;														// Exposed to Python

	bool isCivic(CivicTypes eCivic) const;																																// Exposed to Python
	bool canDoCivics(CivicTypes eCivic) const;																														// Exposed to Python
	DllExport bool canRevolution(CivicTypes* paeNewCivics) const;																					// Exposed to Python
	DllExport void revolution(CivicTypes* paeNewCivics, bool bForce = false);												// Exposed to Python
	int getCivicPercentAnger(CivicTypes eCivic, bool bIgnore = false) const;																										// Exposed to Python

/*************************************************************************************************/
/**	Agnostics							12/12/11										Snarko	**/
/**							Centralizing into one function										**/
/*************************************************************************************************/
	bool canDoReligion() const;
/*************************************************************************************************/
/**	Agnostics								END													**/
/*************************************************************************************************/
	bool canDoReligion(ReligionTypes eReligion) const;																										// Exposed to Python
	bool canChangeReligion() const;																																				// Exposed to Python
	DllExport bool canConvert(ReligionTypes eReligion) const;																							// Exposed to Python
	DllExport void convert(ReligionTypes eReligion);																								// Exposed to Python
	bool hasHolyCity(ReligionTypes eReligion) const;																											// Exposed to Python
	int countHolyCities() const;																																					// Exposed to Python
	DllExport void foundReligion(ReligionTypes eReligion, ReligionTypes eSlotReligion, bool bAward);																										// Exposed to Python

	bool hasHeadquarters(CorporationTypes eCorporation) const;																											// Exposed to Python
	int countHeadquarters() const;																																					// Exposed to Python
	int countCorporations(CorporationTypes eCorporation) const;																																					// Exposed to Python
	void foundCorporation(CorporationTypes eCorporation);																										// Exposed to Python

	DllExport int getCivicAnarchyLength(CivicTypes* paeNewCivics) const;																	// Exposed to Python
	DllExport int getReligionAnarchyLength() const;																												// Exposed to Python

	DllExport int unitsRequiredForGoldenAge() const;																											// Exposed to Python
	int unitsGoldenAgeCapable() const;																																		// Exposed to Python
	DllExport int unitsGoldenAgeReady() const;																														// Exposed to Python
	void killGoldenAgeUnits(CvUnit* pUnitAlive);

	DllExport int greatPeopleThreshold(bool bMilitary = false) const;																														// Exposed to Python

	DllExport CvPlot* getStartingPlot() const;																																			// Exposed to Python
	DllExport void setStartingPlot(CvPlot* pNewValue, bool bUpdateStartDist);												// Exposed to Python

	DllExport int getTotalPopulation() const;																															// Exposed to Python
	int getAveragePopulation() const;																																			// Exposed to Python
	void changeTotalPopulation(int iChange);
	long getRealPopulation() const;																																				// Exposed to Python
	int getReligionPopulation(ReligionTypes eReligion) const;

	int getTotalLand() const;																																							// Exposed to Python
	void changeTotalLand(int iChange);

	int getTotalLandScored() const;																																				// Exposed to Python
	void changeTotalLandScored(int iChange);

	DllExport int getGold() const;																																				// Exposed to Python
	DllExport void setGold(int iNewValue);																													// Exposed to Python
	DllExport void changeGold(int iChange);																													// Exposed to Python

	int getGoldPerTurn() const;																																						// Exposed to Python

	DllExport int getAdvancedStartPoints() const;																																				// Exposed to Python
	DllExport void setAdvancedStartPoints(int iNewValue);																													// Exposed to Python
	DllExport void changeAdvancedStartPoints(int iChange);																													// Exposed to Python

	int getEspionageSpending(TeamTypes eAgainstTeam) const;																								// Exposed to Python
	DllExport bool canDoEspionageMission(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot, int iExtraData, const CvUnit* pUnit) const;		// Exposed to Python
	int getEspionageMissionBaseCost(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot, int iExtraData, const CvUnit* pSpyUnit) const;
	int getEspionageMissionCost(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot = NULL, int iExtraData = -1, const CvUnit* pSpyUnit = NULL) const;		// Exposed to Python
	int getEspionageMissionCostModifier(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot = NULL, int iExtraData = -1, const CvUnit* pSpyUnit = NULL) const;
	bool doEspionageMission(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, CvPlot* pPlot, int iExtraData, CvUnit* pUnit);

	int getEspionageSpendingWeightAgainstTeam(TeamTypes eIndex) const;																							// Exposed to Python
	void setEspionageSpendingWeightAgainstTeam(TeamTypes eIndex, int iValue);																		// Exposed to Python
	DllExport void changeEspionageSpendingWeightAgainstTeam(TeamTypes eIndex, int iChange);																// Exposed to Python

	bool canStealTech(PlayerTypes eTarget, TechTypes eTech) const;
	bool canForceCivics(PlayerTypes eTarget, CivicTypes eCivic) const;
	bool canForceReligion(PlayerTypes eTarget, ReligionTypes eReligion) const;
	bool canSpyDestroyUnit(PlayerTypes eTarget, CvUnit& kUnit) const;
	bool canSpyBribeUnit(PlayerTypes eTarget, CvUnit& kUnit) const;
	bool canSpyDestroyBuilding(PlayerTypes eTarget, BuildingTypes eBuilding) const;
	bool canSpyDestroyProject(PlayerTypes eTarget, ProjectTypes eProject) const;

	DllExport void doAdvancedStartAction(AdvancedStartActionTypes eAction, int iX, int iY, int iData, bool bAdd);
	DllExport int getAdvancedStartUnitCost(UnitTypes eUnit, bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartCityCost(bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartPopCost(bool bAdd, CvCity* pCity = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartCultureCost(bool bAdd, CvCity* pCity = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartBuildingCost(BuildingTypes eBuilding, bool bAdd, CvCity* pCity = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartImprovementCost(ImprovementTypes eImprovement, bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartRouteCost(RouteTypes eRoute, bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python
	DllExport int getAdvancedStartTechCost(TechTypes eTech, bool bAdd) const;																													// Exposed to Python
	DllExport int getAdvancedStartVisibilityCost(bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python

	DllExport int getGoldenAgeTurns() const;																															// Exposed to Python
	DllExport bool isGoldenAge() const;																																		// Exposed to Python
	void changeGoldenAgeTurns(int iChange);																													// Exposed to Python
	int getGoldenAgeLength() const;

	int getNumUnitGoldenAges() const;																																			// Exposed to Python
	void changeNumUnitGoldenAges(int iChange);																											// Exposed to Python

	int getAnarchyTurns() const;																																					// Exposed to Python
	DllExport bool isAnarchy() const;																																			// Exposed to Python
	void changeAnarchyTurns(int iChange);																														// Exposed to Python

	int getStrikeTurns() const;																																						// Exposed to Python
	void changeStrikeTurns(int iChange);

	int getMaxAnarchyTurns() const;																																				// Exposed to Python
	void updateMaxAnarchyTurns();

	int getAnarchyModifier() const;																																				// Exposed to Python
	void changeAnarchyModifier(int iChange);

	int getGoldenAgeModifier() const;																																				// Exposed to Python
	void changeGoldenAgeModifier(int iChange);

	int getHurryModifier() const;																																					// Exposed to Python
	void changeHurryModifier(int iChange);

	void createGreatPeople(UnitTypes eGreatPersonUnit, bool bIncrementThreshold, bool bIncrementExperience, int iX, int iY);

	int getGreatPeopleCreated() const;																																		// Exposed to Python
	void incrementGreatPeopleCreated();

	int getGreatGeneralsCreated() const;																																		// Exposed to Python
	void incrementGreatGeneralsCreated();

	int getGreatPeopleThresholdModifier() const;																													// Exposed to Python
	void changeGreatPeopleThresholdModifier(int iChange);

	int getGreatGeneralsThresholdModifier() const;																													// Exposed to Python
	void changeGreatGeneralsThresholdModifier(int iChange);

	int getGreatPeopleRateModifier() const;																																// Exposed to Python
	void changeGreatPeopleRateModifier(int iChange);

	int getGreatGeneralRateModifier() const;																																// Exposed to Python
	void changeGreatGeneralRateModifier(int iChange);

	int getDomesticGreatGeneralRateModifier() const;																																// Exposed to Python
	void changeDomesticGreatGeneralRateModifier(int iChange);

	int getStateReligionGreatPeopleRateModifier() const;																									// Exposed to Python
	void changeStateReligionGreatPeopleRateModifier(int iChange);

	int getMaxGlobalBuildingProductionModifier() const;																										// Exposed to Python
	void changeMaxGlobalBuildingProductionModifier(int iChange);

	int getMaxTeamBuildingProductionModifier() const;																											// Exposed to Python
	void changeMaxTeamBuildingProductionModifier(int iChange);

	int getMaxPlayerBuildingProductionModifier() const;																										// Exposed to Python
	void changeMaxPlayerBuildingProductionModifier(int iChange);

	int getFreeExperience() const;																																				// Exposed to Python
	void changeFreeExperience(int iChange);

	int getFeatureProductionModifier() const;																															// Exposed to Python
	void changeFeatureProductionModifier(int iChange);

	int getWorkerSpeedModifier() const;																																		// Exposed to Python
	void changeWorkerSpeedModifier(int iChange);

	int getImprovementUpgradeRateModifier() const;																									// Exposed to Python
	void changeImprovementUpgradeRateModifier(int iChange);

	int getMilitaryProductionModifier() const;																											// Exposed to Python
	void changeMilitaryProductionModifier(int iChange);

	int getSpaceProductionModifier() const;																																// Exposed to Python
	void changeSpaceProductionModifier(int iChange);

	int getCityDefenseModifier() const;																																		// Exposed to Python
	void changeCityDefenseModifier(int iChange);

	int getNumNukeUnits() const;																																					// Exposed to Python
	void changeNumNukeUnits(int iChange);

	int getNumOutsideUnits() const;																																				// Exposed to Python
	void changeNumOutsideUnits(int iChange);

	int getBaseFreeUnits() const;																																					// Exposed to Python
	void changeBaseFreeUnits(int iChange);

	int getBaseFreeMilitaryUnits() const;																																	// Exposed to Python
	void changeBaseFreeMilitaryUnits(int iChange);

	int getFreeUnitsPopulationPercent() const;																														// Exposed to Python
	void changeFreeUnitsPopulationPercent(int iChange);

	int getFreeMilitaryUnitsPopulationPercent() const;																										// Exposed to Python
	void changeFreeMilitaryUnitsPopulationPercent(int iChange);

	int getGoldPerUnit() const;																																								// Exposed to Python
	void changeGoldPerUnit(int iChange);

	int getGoldPerMilitaryUnit() const;																																				// Exposed to Python
	void changeGoldPerMilitaryUnit(int iChange);

	int getExtraUnitCost() const;																																							// Exposed to Python
	void changeExtraUnitCost(int iChange);

	int getNumMilitaryUnits() const;																																					// Exposed to Python
	void changeNumMilitaryUnits(int iChange);

	int getHappyPerMilitaryUnit() const;																																			// Exposed to Python
	void changeHappyPerMilitaryUnit(int iChange);

	int getMilitaryFoodProductionCount() const;
	bool isMilitaryFoodProduction() const;																																		// Exposed to Python
	void changeMilitaryFoodProductionCount(int iChange);

	int getHighestUnitLevel() const;																																					// Exposed to Python
	void setHighestUnitLevel(int iNewValue);

	int getConscriptCount() const;																																						// Exposed to Python
	void setConscriptCount(int iNewValue);																															// Exposed to Python
	void changeConscriptCount(int iChange);																															// Exposed to Python

	DllExport int getMaxConscript() const;																																		// Exposed to Python
	void changeMaxConscript(int iChange);

	DllExport int getOverflowResearch() const;																																// Exposed to Python
	void setOverflowResearch(int iNewValue);																														// Exposed to Python
	void changeOverflowResearch(int iChange);																														// Exposed to Python

	int getNoUnhealthyPopulationCount() const;
	bool isNoUnhealthyPopulation() const;																																			// Exposed to Python
	void changeNoUnhealthyPopulationCount(int iChange);

	int getExpInBorderModifier() const;
	void changeExpInBorderModifier(int iChange);

	int getBuildingOnlyHealthyCount() const;
	bool isBuildingOnlyHealthy() const;																																				// Exposed to Python
	void changeBuildingOnlyHealthyCount(int iChange);

	int getDistanceMaintenanceModifier() const;																																// Exposed to Python
	void changeDistanceMaintenanceModifier(int iChange);

	int getRitualProductionModifier() const;																																// Exposed to Python
	void changeRitualProductionModifier(int iChange);

	int getNumCitiesMaintenanceModifier() const;																															// Exposed to Python
	void changeNumCitiesMaintenanceModifier(int iChange);

	int getCorporationMaintenanceModifier() const;																															// Exposed to Python
	void changeCorporationMaintenanceModifier(int iChange);

	int getTotalMaintenance() const;																																					// Exposed to Python
	void changeTotalMaintenance(int iChange);

	int getUpkeepModifier() const;																																						// Exposed to Python
	void changeUpkeepModifier(int iChange);

	int getLevelExperienceModifier() const;																																						// Exposed to Python
	void changeLevelExperienceModifier(int iChange);

	DllExport int getExtraHealth() const;																																			// Exposed to Python
	void changeExtraHealth(int iChange);

	DllExport int getCrimePerTurn() const;																																			// Exposed to Python
	void changeCrimePerTurn(int iChange);

	int getBuildingGoodHealth() const;																																				// Exposed to Python
	void changeBuildingGoodHealth(int iChange);

	int getBuildingBadHealth() const;																																					// Exposed to Python
	void changeBuildingBadHealth(int iChange);

	int getExtraHappiness() const;																																						// Exposed to Python
	void changeExtraHappiness(int iChange);

	int getBuildingHappiness() const;																																					// Exposed to Python
	void changeBuildingHappiness(int iChange);

	int getLargestCityHappiness() const;																																			// Exposed to Python
	void changeLargestCityHappiness(int iChange);

	int getWarWearinessPercentAnger() const;																																	// Exposed to Python
	void updateWarWearinessPercentAnger();
	int getModifiedWarWearinessPercentAnger(int iWarWearinessPercentAnger) const;

	int getWarWearinessModifier() const;																																			// Exposed to Python
	void changeWarWearinessModifier(int iChange);

	int getFreeSpecialist() const;																																						// Exposed to Python
	void changeFreeSpecialist(int iChange);

	int getNoForeignTradeCount() const;
	bool isNoForeignTrade() const;																																						// Exposed to Python
	void changeNoForeignTradeCount(int iChange);

	int getNoCorporationsCount() const;
	bool isNoCorporations() const;																																						// Exposed to Python
	void changeNoCorporationsCount(int iChange);

	int getNoForeignCorporationsCount() const;
	bool isNoForeignCorporations() const;																																						// Exposed to Python
	void changeNoForeignCorporationsCount(int iChange);

	int getCoastalTradeRoutes() const;																																				// Exposed to Python
	void changeCoastalTradeRoutes(int iChange);																													// Exposed to Python

	int getTradeRoutes() const;																																								// Exposed to Python
	void changeTradeRoutes(int iChange);																																// Exposed to Python

	DllExport int getRevolutionTimer() const;																																	// Exposed to Python
	void setRevolutionTimer(int iNewValue);
	void changeRevolutionTimer(int iChange);

	int getConversionTimer() const;																																						// Exposed to Python
	void setConversionTimer(int iNewValue);
	void changeConversionTimer(int iChange);

	int getStateReligionCount() const;
	bool isStateReligion() const;																																							// Exposed to Python
	void changeStateReligionCount(int iChange);

	int getNoNonStateReligionSpreadCount() const;
	DllExport bool isNoNonStateReligionSpread() const;																												// Exposed to Python
	void changeNoNonStateReligionSpreadCount(int iChange);

	DllExport int getStateReligionHappiness() const;																													// Exposed to Python
	void changeStateReligionHappiness(int iChange);

	int getNonStateReligionHappiness() const;																																	// Exposed to Python
	void changeNonStateReligionHappiness(int iChange);

	int getStateReligionUnitProductionModifier() const;																												// Exposed to Python
	void changeStateReligionUnitProductionModifier(int iChange);

	int getStateReligionBuildingProductionModifier() const;																										// Exposed to Python
	void changeStateReligionBuildingProductionModifier(int iChange);																		// Exposed to Python

	int getStateReligionFreeExperience() const;																																// Exposed to Python
	void changeStateReligionFreeExperience(int iChange);

	DllExport CvCity* getCapitalCity() const;																																	// Exposed to Python
	void setCapitalCity(CvCity* pNewCapitalCity);

	int getCitiesLost() const;																																								// Exposed to Python
	void changeCitiesLost(int iChange);

	int getWinsVsBarbs() const;																																								// Exposed to Python
	void changeWinsVsBarbs(int iChange);

	DllExport int getAssets() const;																																					// Exposed to Python
	void changeAssets(int iChange);																																			// Exposed to Python

	DllExport int getPower() const;																																						// Exposed to Python
	void changePower(int iChange);

	DllExport int getPopScore(bool bCheckVassal = true) const;																																				// Exposed to Python
	void changePopScore(int iChange);																																		// Exposed to Python
	DllExport int getLandScore(bool bCheckVassal = true) const;																																				// Exposed to Python
	void changeLandScore(int iChange);																																	// Exposed to Python
	DllExport int getTechScore() const;																																				// Exposed to Python
	void changeTechScore(int iChange);																																	// Exposed to Python
	DllExport int getWondersScore() const;																																		// Exposed to Python
	void changeWondersScore(int iChange);	// Exposed to Python

	int getCombatExperience() const; 	// Exposed to Python
	void setCombatExperience(int iExperience);   // Exposed to Python
	void changeCombatExperience(int iChange);   // Exposed to Python

	DllExport bool isConnected() const;
	DllExport int getNetID() const;
	DllExport void setNetID(int iNetID);
	DllExport void sendReminder();

	uint getStartTime() const;
	DllExport void setStartTime(uint uiStartTime);
	DllExport uint getTotalTimePlayed() const;																																// Exposed to Python

	bool isMinorCiv() const;																																									// Exposed to Python

	DllExport bool isAlive() const;																																						// Exposed to Python
	DllExport bool isEverAlive() const;																																				// Exposed to Python
	void setAlive(bool bNewValue);
	void verifyAlive();

	DllExport bool isTurnActive() const;
	DllExport void setTurnActive(bool bNewValue, bool bDoTurn = true);

	bool isAutoMoves() const;
	DllExport void setAutoMoves(bool bNewValue);
	DllExport void setTurnActiveForPbem(bool bActive);

	DllExport bool isPbemNewTurn() const;
	DllExport void setPbemNewTurn(bool bNew);

	bool isEndTurn() const;
	DllExport void setEndTurn(bool bNewValue);

	DllExport bool isTurnDone() const;

	bool isExtendedGame() const;																																			// Exposed to Python
	DllExport void makeExtendedGame();
	
	bool isGainingTrait() const;
	DllExport void setGainingTrait(bool bNewValue);

	bool isFoundedFirstCity() const;																																	// Exposed to Python

//FfH: Modified by Kael 11/15/2008
//	void setFoundedFirstCity(bool bNewValue);
	DllExport void setFoundedFirstCity(bool bNewValue);
//FfH: End Modify

	DllExport bool isStrike() const;																																	// Exposed to Python
	void setStrike(bool bNewValue);

	DllExport PlayerTypes getID() const;																												// Exposed to Python

	DllExport HandicapTypes getHandicapType() const;																									// Exposed to Python

	DllExport CivilizationTypes getCivilizationType() const;																					// Exposed to Python

	DllExport LeaderHeadTypes getLeaderType() const;																									// Exposed to Python

	LeaderHeadTypes getPersonalityType() const;																												// Exposed to Python
	void setPersonalityType(LeaderHeadTypes eNewValue);																					// Exposed to Python

	DllExport EraTypes getCurrentEra() const;																										// Exposed to Python
	void setCurrentEra(EraTypes eNewValue);

	ReligionTypes getLastStateReligion() const;
	DllExport ReligionTypes getStateReligion() const;																									// Exposed to Python
	void setLastStateReligion(ReligionTypes eNewValue);																					// Exposed to Python

	PlayerTypes getParent() const;
	void setParent(PlayerTypes eParent);

	DllExport TeamTypes getTeam() const;																												// Exposed to Python
	void setTeam(TeamTypes eTeam);
	void updateTeamType();

	DllExport PlayerColorTypes getPlayerColor() const;																								// Exposed to Python
	DllExport int getPlayerTextColorR() const;																												// Exposed to Python
	DllExport int getPlayerTextColorG() const;																												// Exposed to Python
	DllExport int getPlayerTextColorB() const;																												// Exposed to Python
	DllExport int getPlayerTextColorA() const;																												// Exposed to Python

	int getSeaPlotYield(YieldTypes eIndex) const;																											// Exposed to Python
	void changeSeaPlotYield(YieldTypes eIndex, int iChange);

	int getYieldRateModifier(YieldTypes eIndex) const;																								// Exposed to Python
	void changeYieldRateModifier(YieldTypes eIndex, int iChange);

	int getCapitalYieldRateModifier(YieldTypes eIndex) const;																					// Exposed to Python
	void changeCapitalYieldRateModifier(YieldTypes eIndex, int iChange);

	int getExtraYieldThreshold(YieldTypes eIndex) const;																							// Exposed to Python
	void updateExtraYieldThreshold(YieldTypes eIndex);

	int getTradeYieldModifier(YieldTypes eIndex) const;																								// Exposed to Python
	void changeTradeYieldModifier(YieldTypes eIndex, int iChange);

	int getForeignTradeYieldModifier(YieldTypes eIndex) const;																								// Exposed to Python
	void changeForeignTradeYieldModifier(YieldTypes eIndex, int iChange);

/*************************************************************************************************/
/**	TradeCommerceModifiers	 				09/05/10								Valkrionn	**/
/**																								**/
/**									Allows trade to grant culture								**/
/*************************************************************************************************/
	int getTradeCommerceModifier(CommerceTypes eIndex) const;
	void changeTradeCommerceModifier(CommerceTypes eIndex, int iChange);

	int getForeignTradeCommerceModifier(CommerceTypes eIndex) const;
	void changeForeignTradeCommerceModifier(CommerceTypes eIndex, int iChange);
/*************************************************************************************************/
/**	END																							**/
/*************************************************************************************************/

	int getFreeCityCommerce(CommerceTypes eIndex) const;																							// Exposed to Python
	void changeFreeCityCommerce(CommerceTypes eIndex, int iChange);

	int getCommercePercent(CommerceTypes eIndex) const;																								// Exposed to Python
	void setCommercePercent(CommerceTypes eIndex, int iNewValue);																// Exposed to Python
	DllExport void changeCommercePercent(CommerceTypes eIndex, int iChange);										// Exposed to Python

	int getCommerceRate(CommerceTypes eIndex) const;																									// Exposed to Python
	void changeCommerceRate(CommerceTypes eIndex, int iChange);

	int getCommerceRateModifier(CommerceTypes eIndex) const;																					// Exposed to Python
	void changeCommerceRateModifier(CommerceTypes eIndex, int iChange);

	int getCapitalCommerceRateModifier(CommerceTypes eIndex) const;																		// Exposed to Python
	void changeCapitalCommerceRateModifier(CommerceTypes eIndex, int iChange);

	int getStateReligionBuildingCommerce(CommerceTypes eIndex) const;																	// Exposed to Python
	void changeStateReligionBuildingCommerce(CommerceTypes eIndex, int iChange);
																				// Exposed to Python
	void changeSpecialistExtraCommerce(CommerceTypes eIndex, int iChange);

	int getCommerceFlexibleCount(CommerceTypes eIndex) const;
	bool isCommerceFlexible(CommerceTypes eIndex) const;																							// Exposed to Python
	void changeCommerceFlexibleCount(CommerceTypes eIndex, int iChange);

	int getGoldPerTurnByPlayer(PlayerTypes eIndex) const;																							// Exposed to Python
	void changeGoldPerTurnByPlayer(PlayerTypes eIndex, int iChange);

	int getTradeDefenderAttitudeByPlayer(PlayerTypes eIndex) const;																							// Exposed to Python
	void changeTradeDefenderAttitudeByPlayer(PlayerTypes eIndex, int iChange);
	int getTradeDefenderDecayByPlayer(PlayerTypes eIndex) const;																							// Exposed to Python
	void changeTradeDefenderDecayByPlayer(PlayerTypes eIndex, int iChange);

	bool isFeatAccomplished(FeatTypes eIndex) const;																									// Exposed to Python
	void setFeatAccomplished(FeatTypes eIndex, bool bNewValue);																	// Exposed to Python

	DllExport bool isOption(PlayerOptionTypes eIndex) const;																		// Exposed to Python
	DllExport void setOption(PlayerOptionTypes eIndex, bool bNewValue);													// Exposed to Python

	DllExport bool isLoyalMember(VoteSourceTypes eVoteSource) const;																		// Exposed to Python
	DllExport void setLoyalMember(VoteSourceTypes eVoteSource, bool bNewValue);													// Exposed to Python

	DllExport bool isPlayable() const;
	DllExport void setPlayable(bool bNewValue);

	int getBonusExport(BonusTypes eIndex) const;																											// Exposed to Python
	void changeBonusExport(BonusTypes eIndex, int iChange);

	int getBonusImport(BonusTypes eIndex) const;																											// Exposed to Python
	void changeBonusImport(BonusTypes eIndex, int iChange);

	int getImprovementCount(ImprovementTypes eIndex) const;																						// Exposed to Python
	void changeImprovementCount(ImprovementTypes eIndex, int iChange);

	int getFreeBuildingCount(BuildingClassTypes eIndex) const;
	bool isBuildingFree(BuildingClassTypes eIndex) const;																									// Exposed to Python
	void changeFreeBuildingCount(BuildingClassTypes eIndex, int iChange);

	int getExtraBuildingHappiness(BuildingTypes eIndex) const;																				// Exposed to Python
	void changeExtraBuildingHappiness(BuildingTypes eIndex, int iChange);
	int getExtraBuildingHealth(BuildingTypes eIndex) const;																				// Exposed to Python
	void changeExtraBuildingHealth(BuildingTypes eIndex, int iChange);

	int getFeatureHappiness(FeatureTypes eIndex) const;																								// Exposed to Python
	void changeFeatureHappiness(FeatureTypes eIndex, int iChange);

	int getExtraUnitClasses(UnitClassTypes eIndex) const;																								// Exposed to Python
	void setExtraUnitClasses(UnitClassTypes eIndex, int iChange);
	int getExtraBuildingClasses(BuildingClassTypes eIndex) const;																								// Exposed to Python
	void setExtraBuildingClasses(BuildingClassTypes eIndex, int iChange);
	int getUnitClassCount(UnitClassTypes eIndex) const;																								// Exposed to Python
	bool isUnitClassMaxedOut(UnitClassTypes eIndex, int iExtra = 0) const;														// Exposed to Python
	void changeUnitClassCount(UnitClassTypes eIndex, int iChange);
	int getUnitClassMaking(UnitClassTypes eIndex) const;																							// Exposed to Python
	void changeUnitClassMaking(UnitClassTypes eIndex, int iChange);
	int getUnitClassCountPlusMaking(UnitClassTypes eIndex) const;																			// Exposed to Python
	int getUnitClassPlayerInstancesChanges(UnitClassTypes eIndex) const;
	void changeUnitClassPlayerInstancesChanges(UnitClassTypes eIndex, int iChange);
	int getBuildingClassCount(BuildingClassTypes eIndex) const;																				// Exposed to Python
	bool isBuildingClassMaxedOut(BuildingClassTypes eIndex, int iExtra = 0) const;										// Exposed to Python
	void changeBuildingClassCount(BuildingClassTypes eIndex, int iChange);
	int getBuildingClassMaking(BuildingClassTypes eIndex) const;																			// Exposed to Python
	void changeBuildingClassMaking(BuildingClassTypes eIndex, int iChange);
	int getBuildingClassCountPlusMaking(BuildingClassTypes eIndex) const;															// Exposed to Python

	int getHurryCount(HurryTypes eIndex) const;																												// Exposed to Python
	DllExport bool canHurry(HurryTypes eIndex) const;																									// Exposed to Python
	bool canPopRush();
	void changeHurryCount(HurryTypes eIndex, int iChange);

	int getSpecialBuildingNotRequiredCount(SpecialBuildingTypes eIndex) const;												// Exposed to Python
	bool isSpecialBuildingNotRequired(SpecialBuildingTypes eIndex) const;															// Exposed to Python
	void changeSpecialBuildingNotRequiredCount(SpecialBuildingTypes eIndex, int iChange);

	int getHasCivicOptionCount(CivicOptionTypes eIndex) const;
	bool isHasCivicOption(CivicOptionTypes eIndex) const;																							// Exposed to Python
	void changeHasCivicOptionCount(CivicOptionTypes eIndex, int iChange);

	int getNoCivicUpkeepCount(CivicOptionTypes eIndex) const;
	bool isNoCivicUpkeep(CivicOptionTypes eIndex) const;																							// Exposed to Python
	void changeNoCivicUpkeepCount(CivicOptionTypes eIndex, int iChange);

	int getHasReligionCount(ReligionTypes eIndex) const;																							// Exposed to Python
	int countTotalHasReligion() const;																																// Exposed to Python
	int findHighestHasReligionCount() const;																													// Exposed to Python
	void changeHasReligionCount(ReligionTypes eIndex, int iChange);

	int getHasCorporationCount(CorporationTypes eIndex) const;																							// Exposed to Python
	int countTotalHasCorporation() const;																																// Exposed to Python
	void changeHasCorporationCount(CorporationTypes eIndex, int iChange);
	bool isActiveCorporation(CorporationTypes eIndex) const;

	int getUpkeepCount(UpkeepTypes eIndex) const;																											// Exposed to Python
	void changeUpkeepCount(UpkeepTypes eIndex, int iChange);

	int getSpecialistClassValidCount(SpecialistClassTypes eIndex) const;
	DllExport bool isSpecialistClassValid(SpecialistClassTypes eIndex) const;																		// Exposed to Python
	void changeSpecialistClassValidCount(SpecialistClassTypes eIndex, int iChange);

	DllExport int getSpecialistClassCount(SpecialistClassTypes eIndex) const;																// Exposed to Python
	void changeSpecialistClassCount(SpecialistClassTypes eIndex, int iChange);

	DllExport bool isResearchingTech(TechTypes eIndex) const;																					// Exposed to Python
	void setResearchingTech(TechTypes eIndex, bool bNewValue);

	DllExport CivicTypes getCivics(CivicOptionTypes eIndex) const;																		// Exposed to Python
	int getSingleCivicUpkeep(CivicTypes eCivic, bool bIgnoreAnarchy = false) const;										// Exposed to Python
	int getCivicUpkeep(CivicTypes* paeCivics = NULL, bool bIgnoreAnarchy = false) const;							// Exposed to Python
	void setCivics(CivicOptionTypes eIndex, CivicTypes eNewValue);															// Exposed to Python

	int getSpecialistClassExtraYield(SpecialistClassTypes eIndex1, YieldTypes eIndex2) const;										// Exposed to Python
	void changeSpecialistClassExtraYield(SpecialistClassTypes eIndex1, YieldTypes eIndex2, int iChange);
	
	int getSpecialistClassExtraCommerce(SpecialistClassTypes eIndex1, CommerceTypes eIndex2) const;										// Exposed to Python
	void changeSpecialistClassExtraCommerce(SpecialistClassTypes eIndex1, CommerceTypes eIndex2, int iChange);

	int getImprovementYieldChange(ImprovementTypes eIndex1, YieldTypes eIndex2) const;								// Exposed to Python
	void changeImprovementYieldChange(ImprovementTypes eIndex1, YieldTypes eIndex2, int iChange);

	void updateGroupCycle(CvUnit* pUnit);
	void removeGroupCycle(int iID);
	CLLNode<int>* deleteGroupCycleNode(CLLNode<int>* pNode);
	CLLNode<int>* nextGroupCycleNode(CLLNode<int>* pNode) const;
	CLLNode<int>* previousGroupCycleNode(CLLNode<int>* pNode) const;
	CLLNode<int>* headGroupCycleNode() const;
	CLLNode<int>* tailGroupCycleNode() const;

	int findPathLength(TechTypes eTech, bool bCost = true) const;																			// Exposed to Python
	int getQueuePosition(TechTypes eTech) const;																											// Exposed to Python
	DllExport void clearResearchQueue();																												// Exposed to Python
	DllExport bool pushResearch(TechTypes eTech, bool bClear = false);													// Exposed to Python
	void popResearch(TechTypes eTech);																													// Exposed to Python
	int getLengthResearchQueue() const;																																// Exposed to Python
	CLLNode<TechTypes>* nextResearchQueueNode(CLLNode<TechTypes>* pNode) const;
	CLLNode<TechTypes>* headResearchQueueNode() const;
	CLLNode<TechTypes>* tailResearchQueueNode() const;

	void addCityName(const CvWString& szName);																									// Exposed to Python
	int getNumCityNames() const;																																// Exposed to Python
	CvWString getCityName(int iIndex) const;																										// Exposed to Python
	CLLNode<CvWString>* nextCityNameNode(CLLNode<CvWString>* pNode) const;
	CLLNode<CvWString>* headCityNameNode() const;

	// plot groups iteration
	CvPlotGroup* firstPlotGroup(int *pIterIdx, bool bRev=false) const;
	CvPlotGroup* nextPlotGroup(int *pIterIdx, bool bRev=false) const;
	int getNumPlotGroups() const;
	CvPlotGroup* getPlotGroup(int iID) const;
	CvPlotGroup* addPlotGroup();
	void deletePlotGroup(int iID);
	bool findEmptyPlotGroup(CvPlot* pPlot);
	CvPlotGroup* findPlotGroup(CvPlot* pPlot);
	// city iteration
	DllExport CvCity* firstCity(int *pIterIdx, bool bRev=false) const;																// Exposed to Python
	DllExport CvCity* nextCity(int *pIterIdx, bool bRev=false) const;																	// Exposed to Python
	DllExport int getNumCities() const;																																// Exposed to Python
	DllExport CvCity* getCity(int iID) const;																													// Exposed to Python
	CvCity* addCity();
	void deleteCity(int iID);

	// deadunit iteration
	DllExport DeadUnitData* firstDeadUnit(int* pIterIdx, bool bRev = false) const;																// Exposed to Python
	DllExport DeadUnitData* nextDeadUnit(int* pIterIdx, bool bRev = false) const;																	// Exposed to Python
	DllExport int getNumDeadUnits() const;																																// Exposed to Python
	DllExport DeadUnitData* getDeadUnit(int iID) const;																													// Exposed to Python
	DeadUnitData* addDeadUnit();
	void addToResurrectList(int iUnitType, int iExp);
	void deleteDeadUnit(int iID);

	// unit iteration
	DllExport CvUnit* firstUnit(int *pIterIdx, bool bRev=false) const;																// Exposed to Python
	DllExport CvUnit* nextUnit(int *pIterIdx, bool bRev=false) const;																	// Exposed to Python
	DllExport int getNumUnits() const;																																// Exposed to Python
	DllExport CvUnit* getUnit(int iID) const;																													// Exposed to Python
	CvUnit* addUnit();
	void deleteUnit(int iID);

	// selection groups iteration
	DllExport CvSelectionGroup* firstSelectionGroup(int *pIterIdx, bool bRev=false) const;						// Exposed to Python
	DllExport CvSelectionGroup* nextSelectionGroup(int *pIterIdx, bool bRev=false) const;							// Exposed to Python
	int getNumSelectionGroups() const;																																// Exposed to Python
	CvSelectionGroup* getSelectionGroup(int iID) const;																								// Exposed to Python
	CvSelectionGroup* addSelectionGroup();
	void deleteSelectionGroup(int iID);

	// pending triggers iteration
	EventTriggeredData* firstEventTriggered(int *pIterIdx, bool bRev=false) const;
	EventTriggeredData* nextEventTriggered(int *pIterIdx, bool bRev=false) const;
	int getNumEventsTriggered() const;
	EventTriggeredData* getEventTriggered(int iID) const;   // Exposed to Python
	EventTriggeredData* addEventTriggered();
	void deleteEventTriggered(int iID);
	EventTriggeredData* initTriggeredData(EventTriggerTypes eEventTrigger, bool bFire = false, int iCityId = -1, int iPlotX = INVALID_PLOT_COORD, int iPlotY = INVALID_PLOT_COORD, PlayerTypes eOtherPlayer = NO_PLAYER, int iOtherPlayerCityId = -1, ReligionTypes eReligion = NO_RELIGION, CorporationTypes eCorporation = NO_CORPORATION, int iUnitId = -1, BuildingTypes eBuilding = NO_BUILDING);   // Exposed to Python
	int getEventTriggerWeight(EventTriggerTypes eTrigger) const;    // Exposed to python

	DllExport void addMessage(const CvTalkingHeadMessage& message);
	void showMissedMessages();
	void clearMessages();
	DllExport const CvMessageQueue& getGameMessages() const;
	DllExport void expireMessages();
	DllExport void addPopup(CvPopupInfo* pInfo, bool bFront = false);
	void clearPopups();
	DllExport CvPopupInfo* popFrontPopup();
	DllExport const CvPopupQueue& getPopups() const;
	DllExport void addDiplomacy(CvDiploParameters* pDiplo);
	void clearDiplomacy();
	DllExport const CvDiploQueue& getDiplomacy() const;
	DllExport CvDiploParameters* popFrontDiplomacy();
	DllExport void showSpaceShip();
	DllExport void clearSpaceShipPopups();

	int getScoreHistory(int iTurn) const;																								// Exposed to Python
	void updateScoreHistory(int iTurn, int iBestScore);

	int getEconomyHistory(int iTurn) const;																							// Exposed to Python
	void updateEconomyHistory(int iTurn, int iBestEconomy);
	int getIndustryHistory(int iTurn) const;																						// Exposed to Python
	void updateIndustryHistory(int iTurn, int iBestIndustry);
	int getAgricultureHistory(int iTurn) const;																					// Exposed to Python
	void updateAgricultureHistory(int iTurn, int iBestAgriculture);
	int getPowerHistory(int iTurn) const;																								// Exposed to Python
	void updatePowerHistory(int iTurn, int iBestPower);
	int getCultureHistory(int iTurn) const;																							// Exposed to Python
	void updateCultureHistory(int iTurn, int iBestCulture);
	int getEspionageHistory(int iTurn) const;																							// Exposed to Python
	void updateEspionageHistory(int iTurn, int iBestEspionage);

	// Script data needs to be a narrow string for pickling in Python
	std::string getScriptData() const;																									// Exposed to Python
	void setScriptData(std::string szNewValue);																					// Exposed to Python

	DllExport const CvString getPbemEmailAddress() const;
	DllExport void setPbemEmailAddress(const char* szAddress);
	DllExport const CvString getSmtpHost() const;
	DllExport void setSmtpHost(const char* szHost);

	const EventTriggeredData* getEventOccured(EventTypes eEvent) const;			// Exposed to python
	bool isTriggerFired(EventTriggerTypes eEventTrigger) const;
/*************************************************************************************************/
/**	Tweak							02/09/10								Snarko				**/
/**					Don't expire events that can trigger other events							**/
/*************************************************************************************************/
/**								---- Start Original Code ----									**
	void setEventOccured(EventTypes eEvent, const EventTriggeredData& kEventTriggered, bool bOthers = true);
/**								----  End Original Code  ----									**/
	void setEventOccured(EventTypes eEvent, EventTriggeredData& kEventTriggered, bool bOthers = true);
/*************************************************************************************************/
/**	Tweak									END													**/
/*************************************************************************************************/
	void resetEventOccured(EventTypes eEvent, bool bAnnounce = true);													// Exposed to Python
	void setTriggerFired(const EventTriggeredData& kTriggeredData, bool bOthers = true, bool bAnnounce = true);
	void resetTriggerFired(EventTriggerTypes eEventTrigger);
	void trigger(EventTriggerTypes eEventTrigger);													// Exposed to Python
	void trigger(const EventTriggeredData& kData);
	DllExport void applyEvent(EventTypes eEvent, int iTriggeredId, bool bUpdateTrigger = true);
	bool canDoEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData) const;
	TechTypes getBestEventTech(EventTypes eEvent, PlayerTypes eOtherPlayer) const;
	int getEventCost(EventTypes eEvent, PlayerTypes eOtherPlayer, bool bRandom) const;
	bool canTrigger(EventTriggerTypes eTrigger, PlayerTypes ePlayer, ReligionTypes eReligion) const;
	const EventTriggeredData* getEventCountdown(EventTypes eEvent) const;
	void setEventCountdown(EventTypes eEvent, const EventTriggeredData& kEventTriggered);
	void resetEventCountdown(EventTypes eEvent);

	bool isFreePromotion(UnitCombatTypes eUnitCombat, PromotionTypes ePromotion) const;
	void setFreePromotion(UnitCombatTypes eUnitCombat, PromotionTypes ePromotion, bool bFree);
	bool isFreePromotion(UnitClassTypes eUnitCombat, PromotionTypes ePromotion) const;
	void setFreePromotion(UnitClassTypes eUnitCombat, PromotionTypes ePromotion, bool bFree);

	PlayerVoteTypes getVote(int iId) const;
	void setVote(int iId, PlayerVoteTypes ePlayerVote);

	int getUnitExtraCost(UnitClassTypes eUnitClass) const;
	void setUnitExtraCost(UnitClassTypes eUnitClass, int iCost);

	DllExport bool splitEmpire(int iAreaId);
	bool canSplitEmpire() const;
	bool canSplitArea(int iAreaId) const;
	PlayerTypes getSplitEmpirePlayer(int iAreaId) const;
	bool getSplitEmpireLeaders(CivLeaderArray& aLeaders) const;

	DllExport void launch(VictoryTypes victoryType);

	bool hasShrine(ReligionTypes eReligion);
	int getVotes(VoteTypes eVote, VoteSourceTypes eVoteSource) const;   // Exposed to Python
	void processVoteSourceBonus(VoteSourceTypes eVoteSource, bool bActive);
	bool canDoResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData) const;
	bool canDefyResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData) const;
	void setDefiedResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData);
	void setEndorsedResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData);
	bool isFullMember(VoteSourceTypes eVoteSource) const;    // Exposed to Python
	bool isVotingMember(VoteSourceTypes eVoteSource) const;    // Exposed to Python

	void invalidatePopulationRankCache();
	void invalidateYieldRankCache(YieldTypes eYield = NO_YIELD);
	void invalidateCommerceRankCache(CommerceTypes eCommerce = NO_COMMERCE);

	PlayerTypes pickConqueredCityOwner(const CvCity& kCity) const;
	bool canHaveTradeRoutesWith(PlayerTypes ePlayer) const;

	void forcePeace(PlayerTypes ePlayer);    // exposed to Python

	bool canSpiesEnterBorders(PlayerTypes ePlayer) const;
	int getNewCityProductionValue() const;

	int getGrowthThreshold(int iPopulation) const;

	int getExtraGrowthThreshold() const;
	void changeExtraGrowthThreshold(int iChange);
	int getACGrowthThreshold() const;
	void changeACGrowthThreshold(int iChange);

/************************************************************************************************/
/* Afforess                      Start         12/29/09                                               */
/*                                                                                              */
/*      Multiple Research                                                                       */
/************************************************************************************************/
	int doMultipleResearch(int iOverflow);
/************************************************************************************************/
/* Afforess                         END                                                            */
/************************************************************************************************/

	void verifyUnitStacksValid();
	UnitTypes getTechFreeUnit(TechTypes eTech) const;

	DllExport void buildTradeTable(PlayerTypes eOtherPlayer, CLinkList<TradeData>& ourList) const;
	DllExport bool getHeadingTradeString(PlayerTypes eOtherPlayer, TradeableItems eItem, CvWString& szString, CvString& szIcon) const;
	DllExport bool getItemTradeString(PlayerTypes eOtherPlayer, bool bOffer, bool bShowingCurrent, const TradeData& zTradeData, CvWString& szString, CvString& szIcon) const;
	DllExport void updateTradeList(PlayerTypes eOtherPlayer, CLinkList<TradeData>& ourInventory, const CLinkList<TradeData>& ourOffer, const CLinkList<TradeData>& theirOffer) const;
	DllExport int getIntroMusicScriptId(PlayerTypes eForPlayer) const;
	DllExport int getMusicScriptId(PlayerTypes eForPlayer) const;
	DllExport void getGlobeLayerColors(GlobeLayerTypes eGlobeLayerType, int iOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;
	DllExport void cheat(bool bCtrl, bool bAlt, bool bShift);

	DllExport const CvArtInfoUnit* getUnitArtInfo(UnitTypes eUnit, int iMeshGroup = 0) const;
	DllExport bool hasSpaceshipArrived() const;

/*************************************************************************************************/
/** LeaderRelations		Opera (from poyuzhe)    31.05.09        imported by Valkrionn	09.26.09**/
/*************************************************************************************************/
	int getLeaderAttitudeChange(LeaderHeadTypes eLeader) const;
	void setLeaderAttitudeChange(LeaderHeadTypes eLeader, int iNewValue);
/*************************************************************************************************/
/** End																							**/
/*************************************************************************************************/

/*************************************************************************************************/
/**	New Tag Defs	(TraitInfos)			05/15/08								Xienwolf	**/
/**	New Tag Defs	(PlayerInfos)			05/15/08											**/
/**	New Tag Defs	(BuildingInfos)			05/15/08											**/
/**								Defines Function for Use in .cpp								**/
/*************************************************************************************************/
	void updateCityBonuses(bool bApply);
	void updateShroudedUnits();
	DllExport int getBroadAlignment() const;
	void setBroadAlignment(int iNewValue);
	void changeBroadAlignment(int iChange);
	int getBroadEventModifier() const;
	void setBroadEventModifier(int iNewValue);
	DllExport void changeBroadEventModifier(int iChange);
/*************************************************************************************************/
/**	Expanded Broader Alignments 			11/03/09								Valkrionn	**/
/**																								**/
/**								Used to determine per turn shifts								**/
/*************************************************************************************************/
	int getBroadShiftModifier() const;
	void setBroadShiftModifier(int iNewValue);
	DllExport void changeBroadShiftModifier(int iChange);
	int getBroadShiftAmount() const;
	void setBroadShiftAmount(int iNewValue);
	DllExport void changeBroadShiftAmount(int iChange);
	int getBroadShiftTurns() const;
	void setBroadShiftTurns(int iNewValue);
	DllExport void changeBroadShiftTurns(int iChange);
	DllExport void updateAlignmentShift();
/*************************************************************************************************/
/**	Broader Alignments Expansion				END												**/
/*************************************************************************************************/
	DllExport void updateAlignment();
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments 				11/06/09								Valkrionn	**/
/**																								**/
/**							Adds a new alignment axis to the game								**/
/*************************************************************************************************/
	DllExport int getBroadEthicalAlignment() const;
	void setBroadEthicalAlignment(int iNewValue);
	void changeBroadEthicalAlignment(int iChange);
	int getBroadEthicalEventModifier() const;
	void setBroadEthicalEventModifier(int iNewValue);
	DllExport void changeBroadEthicalEventModifier(int iChange);
	int getBroadEthicalShiftModifier() const;
	void setBroadEthicalShiftModifier(int iNewValue);
	DllExport void changeBroadEthicalShiftModifier(int iChange);
	int getBroadEthicalShiftAmount() const;
	void setBroadEthicalShiftAmount(int iNewValue);
	DllExport void changeBroadEthicalShiftAmount(int iChange);
	int getBroadEthicalShiftTurns() const;
	void setBroadEthicalShiftTurns(int iNewValue);
	DllExport void changeBroadEthicalShiftTurns(int iChange);
	DllExport void updateEthicalAlignmentShift();
	DllExport void updateEthicalAlignment();
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments					END												**/
/*************************************************************************************************/

	int getUpkeepCosts() const;																																		// Exposed to Python
	void changeUpkeepCosts(int iChange);

	int getModReligionSpreadChance() const;																																		// Exposed to Python
	void changeModReligionSpreadChance(int iChange);

	int getBaseYieldFromUnit(YieldTypes eIndex) const;
	void changeBaseYieldFromUnit(YieldTypes eIndex, int iChange);

	int getYieldFromUnitModifier(YieldTypes eIndex) const;
	void changeYieldFromUnitModifier(YieldTypes eIndex, int iChange);

	int getBaseCommerceFromUnit(CommerceTypes eIndex) const;
	void changeBaseCommerceFromUnit(CommerceTypes eIndex, int iChange);

	int getCommerceFromUnitModifier(CommerceTypes eIndex) const;
	void changeCommerceFromUnitModifier(CommerceTypes eIndex, int iChange);

	bool isRevealBonus(int iI);
	void setRevealBonus(bool fChange, int iI);
	
	bool isNoBonus(int iI) const;
	void changeNoBonus(int fChange, int iI);
	int getFreeBonus(int iI) const;
	void changeFreeBonus(int fChange, int iI);

	int getAvailableBuild(int iI) const;
	void changeAvailableBuild(int fChange, int iI);


	int getReligionWeight(int iI) const;
	void changeReligionWeight(int fChange, int iI);

	int getPlotEffectSpawnChance(int iI)const;
	void changePlotEffectSpawnChance(int iChange, int iI);

	int getFreeSpecialistClassNonStateReligion(SpecialistClassTypes eIndex) const;																							// Exposed to Python
	void changeFreeSpecialistClassNonStateReligion(SpecialistClassTypes eIndex, int iChange);

	int getFreeSpecialistClassStateReligion(SpecialistClassTypes eIndex) const;																							// Exposed to Python
	void changeFreeSpecialistClassStateReligion(SpecialistClassTypes eIndex, int iChange);
	int getFreeSpecialistClassCount(SpecialistClassTypes eIndex) const;																							// Exposed to Python
	void changeFreeSpecialistClassCount(SpecialistClassTypes eIndex, int iChange);

	void changeSpecialistClassExtraHappiness(SpecialistClassTypes eIndex1, int iChange);
	int getSpecialistClassExtraHappiness(SpecialistClassTypes eIndex1) const;
	void changeSpecialistClassExtraHealth(SpecialistClassTypes eIndex1, int iChange);
	int getSpecialistClassExtraHealth(SpecialistClassTypes eIndex1) const;
	void changeSpecialistClassExtraCrime(SpecialistClassTypes eIndex1, int iChange);
	int getSpecialistClassExtraCrime(SpecialistClassTypes eIndex1) const;

	void changeSpecialistClassExtraGPP(SpecialistClassTypes eIndex1, int iChange);
	int getSpecialistClassExtraGPP(SpecialistClassTypes eIndex1) const;

	void changeSpecialistTypeExtraHappiness(SpecialistTypes eIndex1, int iChange);
	int getSpecialistTypeExtraHappiness(SpecialistTypes eIndex1) const;
	void changeSpecialistTypeExtraHealth(SpecialistTypes eIndex1, int iChange);
	int getSpecialistTypeExtraHealth(SpecialistTypes eIndex1) const;
	void changeSpecialistTypeExtraCrime(SpecialistTypes eIndex1, int iChange);
	int getSpecialistTypeExtraCrime(SpecialistTypes eIndex1) const;
	void changeSpecialistTypeExtraYield(SpecialistTypes eIndex1, YieldTypes index2, int iChange);
	int getSpecialistTypeExtraYield(SpecialistTypes eIndex1, YieldTypes index2) const;
	void changeSpecialistTypeExtraCommerce(SpecialistTypes eIndex1, CommerceTypes index2, int iChange);
	int getSpecialistTypeExtraCommerce(SpecialistTypes eIndex1, CommerceTypes index2) const;

	int getPotency();
	void changePotency(int iChange);
	float getPotencyAffinity(int iI);
	void changePotencyAffinity(float fChange, int iI);
	int getPotencyBonusPrereq(int iI);
	void changePotencyBonusPrereq(int iChange, int iI);
	int getShielding();
	void changeShielding(int iChange);
	float getShieldingAffinity(int iI);
	void changeShieldingAffinity(float fChange, int iI);
	int getShieldingBonusPrereq(int iI);
	void changeShieldingBonusPrereq(int iChange, int iI);
	int getTrainXPCap(int iI);
	void changeTrainXPCap(int iChange, int iI);
	float getTrainXPRate(int iI);
	void changeTrainXPRate(float fChange, int iI);

	DllExport CvWString getStateName() const;
	StateNameTypes getStateNameType() const;
	void setStateNameType(StateNameTypes eNewStateNameType);
	DllExport void updateStateNameType();
	bool canHaveStateNameType(StateNameTypes eStateNameType);
	int getNumCitiesConquered() const;
	void changeNumCitiesConquered(int iChange);

	int getRecentTechScore() const;
	void setRecentTechScore(int iNewValue);
	int getGlobalCounterContrib() const;
	void changeGlobalCounterContrib(int iChange);
	void recycleUnits();
/*************************************************************************************************/
/**	New Tag Defs							END													**/
/*************************************************************************************************/
/**	Miner Trait 	 	Orbis from Sanguo Mod		18/02/09	Ahwaric		**/
/*************************************************************************************************/
	int getFeatureProductionChange(FeatureTypes eFeature) const;
	void changeFeatureProductionChange(FeatureTypes eFeature, int iChange);
	int getFeatureGrowthChange(FeatureTypes eFeature) const;
	void changeFeatureGrowthChange(FeatureTypes eFeature, int iChange);
/*************************************************************************************************/
/**	Miner Trait							END			**/
/*************************************************************************************************/

//FfH Traits: Added by Kael 08/02/2007
	bool canSeeCivic(int iCivic) const;
	DllExport bool canSeeReligion(int iReligion, CvCity* pCity) const;
	bool isAdaptive() const;
	void setAdaptive(bool bNewValue);
	bool isAgnostic() const;
	void setAgnostic(bool bNewValue);
	bool isAmphibian() const;
	void setAmphibian(bool bNewValue);
	bool isAssimilation() const;
	void setAssimilation(bool bNewValue);
	bool isDeclaringWar() const;
	void setDeclaringWar(bool bNewValue);
	void setDisableHuman( bool newVal );
	bool getDisableHuman() const;
	bool isIgnoreFood() const;
	void setIgnoreFood(bool bNewValue);
	bool isIgnoreGold() const;
	void setIgnoreGold(bool bNewValue);
	bool isIgnoreProduction() const;
	void setIgnoreProduction(bool bNewValue);
	bool isIgnoreHealth() const;
	void setIgnoreHealth(bool bNewValue);
	bool isIgnoreHappy() const;
	void setIgnoreHappy(bool bNewValue);
	bool isInsane() const;
	void setInsane(bool bNewValue);

	int getMaxCities() const;
	void setMaxCities(int iNewValue);
	int getNumSettlements() const;
	bool isNoDiplomacyWithEnemies() const;
	void changeNoDiplomacyWithEnemies(int iChange);
/*************************************************************************************************/
/**	CivCounter						   		10/27/09    						Valkrionn		**/
/**										Stores Spawn Information								**/
/*************************************************************************************************/
	int getCivCounter() const;
	void changeCivCounter(int iChange);
	void setCivCounter(int iNewValue);
	int getCivCounterMod() const;
	void changeCivCounterMod(int iChange);
	void setCivCounterMod(int iNewValue);
/*************************************************************************************************/
/**	New Tag Defs							END													**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Xienwolf Tweak							09/06/08											**/
/**																								**/
/**			Allows for Multiple Buildings with the Hide Units or See Invisible Tags				**/
/*************************************************************************************************/
/**								---- Start Original Code ----									**
	bool isHideUnits() const;
	void setHideUnits(bool bNewValue);
	bool isSeeInvisible() const;
	void setSeeInvisible(bool bNewValue);
/**								----  End Original Code  ----									**/
	int getHideUnits() const;
	bool isHideUnits() const;
	void changeHideUnits(int iChange);

	int getSeeInvisible() const;
	bool isSeeInvisible() const;
	void changeSeeInvisible(int iChange);
/*************************************************************************************************/
/**	Tweak									END													**/
/*************************************************************************************************/
	bool isSprawling() const;
	void setSprawling(bool bNewValue);
/************************************************************************************************/
/* Influence Driven War                   06/07/10                                 Valkrionn    */
/*                                                                                              */
/*						Prevents IDW effects within specific borders                            */
/************************************************************************************************/
	bool isFixedBorders() const;
	void changeFixedBorders(int iChange);
	int getVictoryInfluenceModifier() const;
	void changeVictoryInfluenceModifier(int iChange);
	int getDefeatInfluenceModifier() const;
	void changeDefeatInfluenceModifier(int iChange);
	int getPillageInfluenceModifier() const;
	void changePillageInfluenceModifier(int iChange);
	bool isInfluenceAllowed() const;
	void changeInfluenceAllowed(int iChange);
/*************************************************************************************************/
/**	END																							**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Multiple Production 					07/10/09									Denev	**/
/**							Merged by Valkrionn		13/01/2010									**/
/**					Allows overflow production to produce multiple units each turn				**/
/*************************************************************************************************/
	bool isOverflowProduction() const;
	void  changeOverflowProduction(int iNewValue);
	void setOverflowProduction(int bNewValue);
	bool isFoodUnitProduction() const;
	void  changeFoodUnitProduction(int iNewValue);
	bool isFoodBuildingProduction() const;
	void  changeFoodBuildingProduction(int iNewValue);
	bool isFoodProjectProduction() const;
	void  changeFoodProjectProduction(int iNewValue);

/*************************************************************************************************/
/**	Multiple Production							END												**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Nomadic								01/15/10									Valkrionn	**/
/**							Addition requested by Sylvain5477									**/
/**						   Allows you to bypass the city check									**/
/*************************************************************************************************/
	bool isNomadic() const;
	void setNomadic(bool bNewValue);
/*************************************************************************************************/
/**	Nomadic									END													**/
/*************************************************************************************************/
	bool isGamblingRing() const;
	bool isHasTech(int iTech) const;
	bool isSlaveTrade() const;
	bool isSmugglingRing() const;
	int getSanctuaryTimer() const;
	void changeSanctuaryTimer(int iChange);
	int getTempPlayerTimer() const;
	void changeTempPlayerTimer(int iChange);
	int getRealPlayer() const;
	void setRealPlayer(int iPlayer);

	DllExport int getAlignment() const;
	void setAlignment(int iNewValue);
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments 				11/06/09								Valkrionn	**/
/**																								**/
/**							Adds a new alignment axis to the game								**/
/*************************************************************************************************/
	DllExport int getEthicalAlignment() const;
	void setEthicalAlignment(int iNewValue);
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments					END												**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	LeaderStatus Infos      				10/01/09								Valkrionn	**/
/*************************************************************************************************/
	DllExport int getLeaderStatus() const;
	void setLeaderStatus(int iNewValue);
/*************************************************************************************************/
/**	New Tag Defs							END													**/
/*************************************************************************************************/
	DllExport void changeDisableProduction(int iChange);
	DllExport int getDisableProduction() const;
	DllExport void changeDisableResearch(int iChange);
	DllExport int getDisableResearch() const;
/*************************************************************************************************/
/**	StasisReworkCode					Feb 1 2026										Klauros	**/
/**								Coding for Stasis Rework										**/
/*************************************************************************************************/
	DllExport int getMaxStasisTurns() const;
	DllExport void changeMaxStasisTurns(int iChange);
	DllExport int getRemainingStasisTurns() const;
	DllExport void changeRemainingStasisTurns(int iChange);
	DllExport int getStasisBaseGrowthThreshold() const;
	DllExport void changeStasisBaseGrowthThreshold(int iChange);
	DllExport int getStasisBaseProductionModifier() const;
	DllExport void changeStasisBaseProductionModifier(int iChange);
	DllExport int getStasisBaseCommerceModifier() const;
	DllExport void changeStasisBaseCommerceModifier(int iChange);
	DllExport int getStasisBaseCultureModifier() const;
	DllExport void changeStasisBaseCultureModifier(int iChange);
	DllExport int getStasisBaseGPPModifier() const;
	DllExport void changeStasisBaseGPPModifier(int iChange);
	DllExport int stasisEffectOnModifier(int iModifier) const;
	DllExport void resetStasis();
/*************************************************************************************************/
/**	StasisReworkCode						END											Klauros	**/
/*************************************************************************************************/
	DllExport void changeDisableSpellcasting(int iChange);
	DllExport int getDisableSpellcasting() const;
	int getEnslavementChance() const;
	void changeEnslavementChance(int iChange);
	int getFreeXPFromCombat() const;
	void changeFreeXPFromCombat(int iChange);
	int getNumBuilding(int iBuilding) const;
	int getPillagingGold() const;
	void changePillagingGold(int iChange);
	DllExport int getPlayersKilled() const;
	void changePlayersKilled(int iChange);

	int getResistEnemyModify() const;
	void changeResistEnemyModify(int iChange);
	int getResistModify() const;
	void changeResistModify(int iChange);

	int getClaimFortCost() const;

	int getStartingGold() const;
	void changeStartingGold(int iChange);
	int getSummonDuration() const;
	void changeSummonDuration(int iChange);
	int getUpgradeCostModifier() const;
	void changeUpgradeCostModifier(int iChange);
	int getDiscoverRandModifier() const;
	void changeDiscoverRandModifier(int iChange);
	int getSpreadRandModifier() const;
	void changeSpreadRandModifier(int iChange);
	int getHealChange() const;
	void changeHealChange(int iChange);
	int getHealChangeEnemy() const;
	void changeHealChangeEnemy(int iChange);
	void setHasTrait(TraitTypes eTrait, bool bNewValue);
	void setGreatPeopleCreated(int iNewValue);
	void setGreatPeopleThresholdModifier(int iNewValue);
//FfH: End Add

/*************************************************************************************************/
/** bUniqueCult             Opera for LE/Orbis  06/07/09        imported by Valkrionn	09.26.09**/
/*************************************************************************************************/
	int getUniqueCult() const; // Exposed to python
	void setUniqueCult(int bNewValue);
	bool isIntolerant() const; // Exposed to python
	void setIntolerant(bool bNewValue);
/*************************************************************************************************/
/** End                                                                                         **/
/*************************************************************************************************/

/*************************************************************************************************/
/**	CivPlotMods								03/23/09								Jean Elcard	**/
/**																								**/
/**							Declaration of CivPlotMods specifice methods.						**/
/*************************************************************************************************/
	int getHealthPercent(FeatureTypes eFeature) const;
	int getHealthPercentPlotEffect(PlotEffectTypes eFeature) const;

	int getFeatureYieldChange(FeatureTypes eIndex1, YieldTypes eIndex2) const;
	void changeFeatureYieldChange(FeatureTypes eIndex1, YieldTypes eIndex2, int iChange);
/*************************************************************************************************/
/**	CivPlotMods								END													**/
/*************************************************************************************************/

/*************************************************************************************************/
/** CityPopCap     Opera  9.8.09            imported by Valkrionn	09.26.09                    **/
/*************************************************************************************************/
	int getInitialCityCap() const;
	void setInitialCityCap(int iNewValue);
	int getMaxCityCap() const;
	void setMaxCityCap(int iNewValue);
	int getPopulationCap() const;
	void setPopulationCap(int iNewValue);
	void changePopulationCap(int iChange);
/*************************************************************************************************/
/** CityPopCap                  END                                                             **/
/*************************************************************************************************/
/*************************************************************************************************/
/**	MISSION_EXPLORE_LAIR				20/06/10										Snarko	**/
/**																								**/
/**							Moving explore lair results into SDK								**/
/*************************************************************************************************/
	GoodyTypes doLair(CvPlot* pPlot, CvUnit* pUnit);
/*************************************************************************************************/
/**	MISSION_EXPLORE_LAIR					END													**/
/*************************************************************************************************/
	//FlagSystem
	bool isHasFlag(FlagTypes eFlag)const;
	int getFlagValue(FlagTypes eFlag)const;
	void setHasFlag(FlagTypes eFlag, bool eChange);
	void setFlagValue(FlagTypes eFlag, int eChange);
	void changeFlagValue(FlagTypes eFlag, int eChange);
	int pickOtherPlayerFlags(EventTriggerTypes eTrigger);
	void changeLeader(LeaderHeadTypes eNewLeader);
	int getTerrainYieldChange(TerrainTypes eIndex1, YieldTypes eIndex2) const;
	void changeTerrainYieldChange(TerrainTypes eIndex1, YieldTypes eIndex2, int iChange);

	ImprovementTypes getPlayerImprovement(ImprovementClassTypes iClass) const;
	UnitTypes getPlayerUnit(UnitClassTypes iClass) const;
	BuildingTypes getPlayerBuilding(BuildingClassTypes iClass) const;
	void setLeaderName(const wchar* szNewValue);
	virtual void AI_init() = 0;
	virtual void AI_reset(bool bConstructor) = 0;
	virtual void AI_doTurnPre() = 0;
	virtual void AI_doTurnPost() = 0;
	virtual void AI_doTurnUnitsPre() = 0;
	virtual void AI_doTurnUnitsPost() = 0;
	virtual void AI_updateFoundValues(bool bStartingLoc = false) const = 0;
	virtual void AI_unitUpdate() = 0;
	virtual void AI_makeAssignWorkDirty() = 0;
	virtual void AI_assignWorkingPlots() = 0;
	virtual void AI_updateAssignWork() = 0;
	virtual void AI_makeProductionDirty() = 0;
	virtual void AI_conquerCity(CvCity* pCity) = 0;
	virtual int AI_foundValue(int iX, int iY, int iMinUnitRange = -1, bool bStartingLoc = false) const = 0; // Exposed to Python
	virtual bool AI_isCommercePlot(CvPlot* pPlot) const = 0;
/*************************************************************************************************/
/**	Speedup								11/02/12										Snarko	**/
/**																								**/
/**		For the few cases where getPlotDanger is still used, use a threshold where possible		**/
/*************************************************************************************************/
/**								---- Start Original Code ----									**
	virtual int AI_getPlotDanger(CvPlot* pPlot, int iRange = -1, bool bTestMoves = true) const = 0;
/**								----  End Original Code  ----									**/
	virtual int AI_getPlotDanger(CvPlot* pPlot, int iRange = -1, bool bTestMoves = true, int iThreshold = 50) const = 0; //Default to 50 because we almost never want to check beyond that, too slow and 50 = VERY FREAKING DANGEROUS.
/*************************************************************************************************/
/**	Speedup									END													**/
/*************************************************************************************************/
	virtual bool AI_isFinancialTrouble() const = 0;																											// Exposed to Python
/*************************************************************************************************/
/**	Improved AI							24/07/10										Snarko	**/
/**																								**/
/**								Teaching AI to tech better										**/
/*************************************************************************************************/
/**								---- Start Original Code ----									**
	virtual TechTypes AI_bestTech(int iMaxPathLength = 1, bool bIgnoreCost = false, bool bAsync = false, TechTypes eIgnoreTech = NO_TECH, AdvisorTypes eIgnoreAdvisor = NO_ADVISOR) = 0;
	/**								----  End Original Code  ----									**/
	virtual TechTypes AI_bestTech(int iMaxPathLength = 1, bool bIgnoreCost = false, bool bAsync = false, TechTypes eIgnoreTech = NO_TECH, AdvisorTypes eIgnoreAdvisor = NO_ADVISOR, bool bResearch = false) = 0;
/*************************************************************************************************/
/**	Improved AI								END													**/
/*************************************************************************************************/
	virtual void AI_chooseFreeTech() = 0;
	virtual void AI_chooseResearch() = 0;
	virtual bool AI_isWillingToTalk(PlayerTypes ePlayer) const = 0;
	virtual bool AI_demandRebukedSneak(PlayerTypes ePlayer) const = 0;
	virtual bool AI_demandRebukedWar(PlayerTypes ePlayer) const = 0;																		// Exposed to Python
	virtual AttitudeTypes AI_getAttitude(PlayerTypes ePlayer, bool bForced = true) const = 0;																// Exposed to Python
	virtual PlayerVoteTypes AI_diploVote(const VoteSelectionSubData& kVoteData, VoteSourceTypes eVoteSource, bool bPropose) = 0;
	virtual int AI_dealVal(PlayerTypes ePlayer, const CLinkList<TradeData>* pList, bool bIgnoreAnnual = false, int iExtra = 0) const = 0;
	virtual bool AI_considerOffer(PlayerTypes ePlayer, const CLinkList<TradeData>* pTheirList, const CLinkList<TradeData>* pOurList, int iChange = 1) const = 0;
	virtual bool AI_counterPropose(PlayerTypes ePlayer, const CLinkList<TradeData>* pTheirList, const CLinkList<TradeData>* pOurList, CLinkList<TradeData>* pTheirInventory, CLinkList<TradeData>* pOurInventory, CLinkList<TradeData>* pTheirCounter, CLinkList<TradeData>* pOurCounter) const = 0;
	virtual int AI_bonusVal(BonusTypes eBonus, int iChange = 0) const = 0;
	virtual int AI_bonusTradeVal(BonusTypes eBonus, PlayerTypes ePlayer, int iChange = 0) const = 0;
	virtual DenialTypes AI_bonusTrade(BonusTypes eBonus, PlayerTypes ePlayer) const = 0;
	virtual int AI_cityTradeVal(CvCity* pCity) const = 0;
	virtual DenialTypes AI_cityTrade(CvCity* pCity, PlayerTypes ePlayer) const = 0;
	virtual DenialTypes AI_stopTradingTrade(TeamTypes eTradeTeam, PlayerTypes ePlayer) const = 0;
	virtual DenialTypes AI_civicTrade(CivicTypes eCivic, PlayerTypes ePlayer) const = 0;
	virtual DenialTypes AI_religionTrade(ReligionTypes eReligion, PlayerTypes ePlayer) const = 0;
	virtual int AI_unitValue(UnitTypes eUnit, UnitAITypes eUnitAI, CvArea* pArea) const = 0;						// Exposed to Python
	virtual int AI_totalUnitAIs(UnitAITypes eUnitAI) const = 0;																					// Exposed to Python
	virtual int AI_totalAreaUnitAIs(CvArea* pArea, UnitAITypes eUnitAI) const = 0;											// Exposed to Python
	virtual int AI_totalWaterAreaUnitAIs(CvArea* pArea, UnitAITypes eUnitAI) const = 0;									// Exposed to Python
	virtual int AI_plotTargetMissionAIs(CvPlot* pPlot, MissionAITypes eMissionAI, CvSelectionGroup* pSkipSelectionGroup = NULL, int iRange = 0) const = 0;
	virtual int AI_unitTargetMissionAIs(CvUnit* pUnit, MissionAITypes eMissionAI, CvSelectionGroup* pSkipSelectionGroup = NULL) const = 0;
	virtual int AI_civicValue(CivicTypes eCivic) const = 0;   // Exposed to Python
	virtual int AI_getNumAIUnits(UnitAITypes eIndex) const = 0;																					// Exposed to Python
	virtual void AI_changePeacetimeTradeValue(PlayerTypes eIndex, int iChange) = 0;
	virtual void AI_changePeacetimeGrantValue(PlayerTypes eIndex, int iChange) = 0;
	virtual int AI_getAttitudeExtra(PlayerTypes eIndex) const = 0;																			// Exposed to Python
	virtual void AI_setAttitudeExtra(PlayerTypes eIndex, int iNewValue) = 0;											// Exposed to Python
	virtual void AI_changeAttitudeExtra(PlayerTypes eIndex, int iChange) = 0;											// Exposed to Python
	virtual void AI_setFirstContact(PlayerTypes eIndex, bool bNewValue) = 0;
	virtual int AI_getMemoryCount(PlayerTypes eIndex1, MemoryTypes eIndex2) const = 0;
	virtual void AI_changeMemoryCount(PlayerTypes eIndex1, MemoryTypes eIndex2, int iChange) = 0;
	virtual void AI_doCommerce() = 0;
	virtual EventTypes AI_chooseEvent(int iTriggeredId) const = 0;
	virtual void AI_launch(VictoryTypes eVictory) = 0;
	virtual void AI_doAdvancedStart(bool bNoExit = false) = 0;
	virtual void AI_updateBonusValue() = 0;
	virtual void AI_updateBonusValue(BonusTypes eBonus) = 0;
	virtual ReligionTypes AI_chooseReligion() = 0;
	virtual int AI_getExtraGoldTarget() const = 0;
	virtual void AI_setExtraGoldTarget(int iNewValue) = 0;
	virtual int AI_maxGoldPerTurnTrade(PlayerTypes ePlayer) const = 0;
	virtual int AI_maxGoldTrade(PlayerTypes ePlayer) const = 0;

protected:

	int m_iStartingX;
	int m_iStartingY;
	int m_iTotalPopulation;
	int m_iTotalLand;
	int m_iTotalLandScored;
	int m_iGold;
	int m_iGoldPerTurn;
	int m_iAdvancedStartPoints;
	int m_iGoldenAgeTurns;
	int m_iNumUnitGoldenAges;
	int m_iStrikeTurns;
	int m_iAnarchyTurns;
	int m_iMaxAnarchyTurns;
	int m_iAnarchyModifier;
	int m_iGoldenAgeModifier;
	int m_iGlobalHurryModifier;
	int m_iGreatPeopleCreated;
	int m_iGreatGeneralsCreated;
	int m_iGreatPeopleThresholdModifier;
	int m_iGreatGeneralsThresholdModifier;
	int m_iGreatPeopleRateModifier;
	int m_iGreatGeneralRateModifier;
	int m_iDomesticGreatGeneralRateModifier;
	int m_iStateReligionGreatPeopleRateModifier;
	int m_iMaxGlobalBuildingProductionModifier;
	int m_iMaxTeamBuildingProductionModifier;
	int m_iMaxPlayerBuildingProductionModifier;
	int m_iFreeExperience;
	int m_iFeatureProductionModifier;
	int m_iWorkerSpeedModifier;
	int m_iImprovementUpgradeRateModifier;
	int m_iMilitaryProductionModifier;
	int m_iSpaceProductionModifier;
	int m_iCityDefenseModifier;
	int m_iNumNukeUnits;
	int m_iNumOutsideUnits;
	int m_iBaseFreeUnits;
	int m_iBaseFreeMilitaryUnits;
	int m_iFreeUnitsPopulationPercent;
	int m_iFreeMilitaryUnitsPopulationPercent;
	int m_iGoldPerUnit;
	int m_iGoldPerMilitaryUnit;
	int m_iExtraUnitCost;
	int m_iNumMilitaryUnits;
	int m_iHappyPerMilitaryUnit;
	int m_iMilitaryFoodProductionCount;
	int m_iConscriptCount;
	int m_iMaxConscript;
	int m_iHighestUnitLevel;
	int m_iOverflowResearch;
	int m_iNoUnhealthyPopulationCount;
	int m_iExpInBorderModifier;
	int m_iBuildingOnlyHealthyCount;
	int m_iDistanceMaintenanceModifier;
	int m_iRitualProductionModifier;
	int m_iNumCitiesMaintenanceModifier;
	int m_iCorporationMaintenanceModifier;
	int m_iTotalMaintenance;
	int m_iUpkeepModifier;
	int m_iLevelExperienceModifier;
	int m_iExtraHealth;
	int m_iExtraGrowthThreshold;
	int m_iACGrowthThreshold;
	int m_iCrimePerTurn;
	int m_iBuildingGoodHealth;
	int m_iBuildingBadHealth;
	int m_iExtraHappiness;
	int m_iBuildingHappiness;
	int m_iLargestCityHappiness;
	int m_iWarWearinessPercentAnger;
	int m_iWarWearinessModifier;
	int m_iFreeSpecialist;
	int m_iNoForeignTradeCount;
	int m_iNoCorporationsCount;
	int m_iNoForeignCorporationsCount;
	int m_iCoastalTradeRoutes;
	int m_iTradeRoutes;
	int m_iRevolutionTimer;
	int m_iConversionTimer;
	int m_iStateReligionCount;
	int m_iNoNonStateReligionSpreadCount;
	int m_iStateReligionHappiness;
	int m_iNonStateReligionHappiness;
	int m_iStateReligionUnitProductionModifier;
	int m_iStateReligionBuildingProductionModifier;
	int m_iStateReligionFreeExperience;
	int m_iCapitalCityID;
	int m_iCitiesLost;
	int m_iWinsVsBarbs;
	int m_iAssets;
	int m_iPower;
	bool m_bTriggersInit;
	int m_iPopulationScore;
	int m_iLandScore;
	int m_iTechScore;
	int m_iWondersScore;
	int m_iCombatExperience;
	int m_iPopRushHurryCount;
	int m_iInflationModifier;

	uint m_uiStartTime;  // XXX save these?

	bool m_bAlive;
	bool m_bEverAlive;
	bool m_bTurnActive;
	bool m_bAutoMoves;
	bool m_bEndTurn;
	bool m_bPbemNewTurn;
	bool m_bExtendedGame;
	bool m_bFoundedFirstCity;
	bool m_bStrike;
	bool m_bHuman;
	bool m_bGainingTrait;

/************************************************************************************************/
/* UNOFFICIAL_PATCH                       12/07/09                             EmperorFool      */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	// Free Tech Popup Fix
	bool m_bChoosingFreeTech;
	bool m_bUpdatePlotGroups;
	bool m_bRunningCityUpdate;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/
	PlayerTypes m_eID;
	LeaderHeadTypes m_ePersonalityType;
	EraTypes m_eCurrentEra;
	ReligionTypes m_eLastStateReligion;
	PlayerTypes m_eParent;
	TeamTypes m_eTeamType;
/*************************************************************************************************/
/**	Speedup								11/02/12										Snarko	**/
/**																								**/
/**			Was sometimes called thousands of times per turn, which is slow						**/
/*************************************************************************************************/
	RouteTypes m_eBestRouteCache;
/*************************************************************************************************/
/**	Speedup									END													**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	New Tag Defs	(TraitInfos)			05/15/08								Xienwolf	**/
/**	New Tag Defs	(PlayerInfos)			05/15/08											**/
/**	New Tag Defs	(BuildingInfos)			05/15/08											**/
/**								Defines Variable for Use in .cpp								**/
/*************************************************************************************************/
	int m_iBroadAlignment;
	int m_iBroadEventModifier;
/*************************************************************************************************/
/**	Expanded Broader Alignments 			11/03/09								Valkrionn	**/
/**																								**/
/**								Used to determine per turn shifts								**/
/*************************************************************************************************/
	int m_iBroadShiftModifier;
	int m_iBroadShiftAmount;
	int m_iBroadShiftTurns;
/*************************************************************************************************/
/**	Broader Alignments Expansion				END												**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Miner Trait 	 	Orbis from Sanguo Mod		18/02/09	Ahwaric		**/
/*************************************************************************************************/
	int* m_paiFeatureProductionChange;
	int* m_paiFeatureGrowthChange;
/*************************************************************************************************/
/**	Miner Trait							END			**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments 				11/06/09								Valkrionn	**/
/**																								**/
/**							Adds a new alignment axis to the game								**/
/*************************************************************************************************/
	int m_iBroadEthicalAlignment;
	int m_iBroadEthicalEventModifier;
	int m_iBroadEthicalShiftModifier;
	int m_iBroadEthicalShiftAmount;
	int m_iBroadEthicalShiftTurns;
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments					END												**/
/*************************************************************************************************/
	int m_iUpkeepCosts;
	int m_iModReligionSpreadChance;
	int* m_aiBaseYieldFromUnit;
	int* m_aiYieldFromUnitModifier;
	int* m_aiBaseCommerceFromUnit;
	int* m_aiCommerceFromUnitModifier;

	bool* m_pabRevealBonus;
	int* m_paiNoBonus;
	int* m_paiFreeBonus;

	int* m_paiAvailableBuild;

	int* m_paiReligionWeights;

	int* m_paiPlotEffectSpawnChance;

	int m_iPotency;
	float* m_pafPotencyAffinity;
	int* m_paiPotencyBonusPrereq;
	int m_iShielding;
	float* m_pafShieldingAffinity;
	int* m_paiShieldingBonusPrereq;
	int* m_paiTrainXPCap;
	float* m_pafTrainXPRate;

	short m_eStateNameType;
	int m_iNumCitiesConquered;

	int m_iRecentTechScore;
	int m_iGlobalCounterContrib;
/*************************************************************************************************/
/**	New Tag Defs							END													**/
/*************************************************************************************************/
//FfH Traits: Added by Kael 08/02/2007
	bool m_bAdaptive;
	bool m_bAgnostic;
	bool m_bAmphibian;
	bool m_bAssimilation;
	bool m_bDeclaringWar;
	bool m_bDisableHuman;				// Set to true to disable isHuman() check
/*************************************************************************************************/
/**	CivCounter						   		10/27/09    						Valkrionn		**/
/**										Stores Spawn Information								**/
/*************************************************************************************************/
	int m_iCivCounter;
	int m_iCivCounterMod;
/*************************************************************************************************/
/**	New Tag Defs							END													**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Xienwolf Tweak							09/06/08											**/
/**																								**/
/**			Allows for Multiple Buildings with the Hide Units or See Invisible Tags				**/
/*************************************************************************************************/
/**								---- Start Original Code ----									**
	bool m_bHideUnits;
	bool m_bSeeInvisible;
/**								----  End Original Code  ----									**/
	int m_iHideUnits;
	int m_iSeeInvisible;
/*************************************************************************************************/
/**	Tweak									END													**/
/*************************************************************************************************/
	bool m_bIgnoreFood;
	bool m_bIgnoreGold;
	bool m_bIgnoreProduction;
	bool m_bIgnoreHealth;
	bool m_bIgnoreHappy;
	bool m_bInsane;
	bool m_bSprawling;
/************************************************************************************************/
/* Influence Driven War                   06/07/10                                 Valkrionn    */
/*                                                                                              */
/*						Prevents IDW effects within specific borders                            */
/************************************************************************************************/
	int m_iFixedBorders;
	int m_iInfluenceAllowed;
	int m_iVictoryInfluenceModifier;
	int m_iDefeatInfluenceModifier;
	int m_iPillageInfluenceModifier;
/*************************************************************************************************/
/**	END																							**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Multiple Production 					07/10/09									Denev	**/
/**							Merged by Valkrionn		13/01/2010									**/
/**					Allows overflow production to produce multiple units each turn				**/
/*************************************************************************************************/
	int m_iOverflowProduction;
	int m_iFoodUnitProduction;
	int m_iFoodBuildingProduction;
	int m_iFoodProjectProduction;
	/*************************************************************************************************/
/**	Multiple Production							END												**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	Nomadic								01/15/10									Valkrionn	**/
/**							Addition requested by Sylvain5477									**/
/**						   Allows you to bypass the city check									**/
/*************************************************************************************************/
	bool m_bNomadic;
/*************************************************************************************************/
/**	Nomadic									END													**/
/*************************************************************************************************/
	int m_iAlignment;
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments 				11/06/09								Valkrionn	**/
/**																								**/
/**							Adds a new alignment axis to the game								**/
/*************************************************************************************************/
	int m_iEthicalAlignment;
/*************************************************************************************************/
/**	Lawful-Chaotic Alignments					END												**/
/*************************************************************************************************/
/*************************************************************************************************/
/**	LeaderStatus Infos      				10/01/09								Valkrionn	**/
/*************************************************************************************************/
	int m_iLeaderStatus;
/*************************************************************************************************/
/**	New Tag Defs							END													**/
/*************************************************************************************************/
	int m_iDisableProduction;
	int m_iDisableResearch;
/*************************************************************************************************/
/**	StasisReworkCode					Feb 1 2026										Klauros	**/
/**								Coding for Stasis Rework										**/
/*************************************************************************************************/
	int m_iMaxStasisTurns;
	int m_iRemainingStasisTurns;
	int m_iStasisBaseGrowthThreshold;
	int m_iStasisBaseProductionModifier;
	int m_iStasisBaseCommerceModifier;
	int m_iStasisBaseCultureModifier;
	int m_iStasisBaseGPPModifier;
/*************************************************************************************************/
/**	StasisReworkCode						END													**/
/*************************************************************************************************/
	int m_iDisableSpellcasting;
	int m_iDiscoverRandModifier;
	int m_iSpreadRandModifier;
	int m_iEnslavementChance;
	int m_iFreeXPFromCombat;
	int m_iHealChange;
	int m_iHealChangeEnemy;
	int m_iMaxCities;
	int m_iNoDiplomacyWithEnemies;
	int m_iPillagingGold;
	int m_iPlayersKilled;
	int m_iRealPlayer;
	int m_iResistEnemyModify;
	int m_iResistModify;
	int m_iSanctuaryTimer;
	int m_iStartingGold;
	int m_iSummonDuration;
	int m_iTempPlayerTimer;
	int m_iUpgradeCostModifier;
	bool* m_pbTraits;
	int* m_piTraitPoints;
	int* m_piNumTraitPerClass;
	int* m_piNumMaxTraitPerClass;
	bool* m_pbValidTraitTriggers;

//FfH: End Add

/*************************************************************************************************/
/** bUniqueCult         Opera for LE/Orbis  06/07/09        imported by Valkrionn	09.26.09    **/
/*************************************************************************************************/
	int m_iUniqueCult;
	bool m_bIntolerant;
/*************************************************************************************************/
/** End                                                                                         **/
/*************************************************************************************************/

/*************************************************************************************************/
/** CityPopCap     Opera  9.8.09            imported by Valkrionn	09.26.09                    **/
/*************************************************************************************************/
	int m_iInitialCityCap;
	int m_iMaxCityCap;
	int m_iPopulationCap;
/*************************************************************************************************/
/** CityPopCap                  END                                                             **/
/*************************************************************************************************/

/*************************************************************************************************/
/** LeaderRelations		Opera (from poyuzhe)    31.05.09        imported by Valkrionn	09.26.09**/
/*************************************************************************************************/
	std::map<LeaderHeadTypes, int> aLeaderAttitudeChange;
/*************************************************************************************************/
/** End																							**/
/*************************************************************************************************/

	int* m_aiSeaPlotYield;
	int* m_aiYieldRateModifier;
	int* m_aiCapitalYieldRateModifier;
	int* m_aiExtraYieldThreshold;
	int* m_aiTradeYieldModifier;
	int* m_aiForeignTradeYieldModifier;
/*************************************************************************************************/
/**	TradeCommerceModifiers	 				09/05/10								Valkrionn	**/
/**																								**/
/**									Allows trade to grant culture								**/
/*************************************************************************************************/
	int* m_aiTradeCommerceModifier;
	int* m_aiForeignTradeCommerceModifier;
/*************************************************************************************************/
/**	END																							**/
/*************************************************************************************************/
	int* m_aiFreeCityCommerce;
	int* m_aiCommercePercent;
	int* m_aiCommerceRate;
	int* m_aiCommerceRateModifier;
	int* m_aiCapitalCommerceRateModifier;
	int* m_aiStateReligionBuildingCommerce;
	int* m_aiCommerceFlexibleCount;
	int* m_aiGoldPerTurnByPlayer;
	int* m_aiTradeDefenderAttitudeByPlayer;
	int* m_aiTradeDefenderDecayByPlayer;
	int* m_aiEspionageSpendingWeightAgainstTeam;

	bool* m_abFeatAccomplished;
	bool* m_abOptions;

	CvString m_szScriptData;
	CvWString m_szName;

	int* m_paiBonusExport;
	int* m_paiBonusImport;
	int* m_paiImprovementCount;
	int* m_paiFreeBuildingCount;
	int* m_paiExtraBuildingHappiness;
	int* m_paiExtraBuildingHealth;
	int** m_paiExtraBuildingYield;
	int** m_paiExtraBuildingCommerce;
	int* m_paiFeatureHappiness;
	int* m_paiUnitClassCount;
	int* m_paiUnitClassPlayerInstancesChanges;
	int* m_paiExtraUnitClasses;
	int* m_paiExtraBuildingClasses;
	int* m_paiUnitClassMaking;
	int* m_paiBuildingClassCount;
	int* m_paiBuildingClassMaking;
	int* m_paiHurryCount;
	int* m_paiSpecialBuildingNotRequiredCount;
	int* m_paiHasCivicOptionCount;
	int* m_paiNoCivicUpkeepCount;
	int* m_paiHasReligionCount;
	int* m_paiHasCorporationCount;
	int* m_paiUpkeepCount;
	int* m_paiSpecialistClassValidCount;
	int* m_paiSpecialistClassCount;

	int* m_paiFreeSpecialistClassCount;

	int* m_paiFreeSpecialistClassStateReligion;
	int* m_paiFreeSpecialistClassNonStateReligion;

	int* m_paiSpecialistClassExtraHappiness;
	int* m_paiSpecialistClassExtraHealth;
	int* m_paiSpecialistClassExtraCrime;
	int* m_paiSpecialistClassExtraGPP;

	int** m_ppaiSpecialistTypeExtraYield;
	int** m_ppaiSpecialistTypeExtraCommerce;
	int* m_paiSpecialistTypeExtraHappiness;
	int* m_paiSpecialistTypeExtraHealth;
	int* m_paiSpecialistTypeExtraCrime;

	bool* m_pabResearchingTech;
	bool* m_pabLoyalMember;

	std::vector<EventTriggerTypes> m_triggersFired;

	CivicTypes* m_paeCivics;

	int** m_ppaaiSpecialistClassExtraYield;
	int** m_ppaaiSpecialistClassExtraCommerce;
	int** m_ppaaiImprovementYieldChange;
	int** m_ppaaiTerrainYieldChange;

/*************************************************************************************************/
/**	CivPlotMods								03/31/09								Jean Elcard	**/
/**																								**/
/**							Declaration of CivPlotMods specific fields.							**/
/*************************************************************************************************/
	int** m_ppaaiFeatureYieldChange;
/*************************************************************************************************/
/**	CivPlotMods								END													**/
/*************************************************************************************************/

	CLinkList<int> m_groupCycle;

	CLinkList<TechTypes> m_researchQueue;

	CLinkList<CvWString> m_cityNames;

	FFreeListTrashArray<CvPlotGroup> m_plotGroups;

	FFreeListTrashArray<CvCityAI> m_cities;

	FFreeListTrashArray<DeadUnitData> m_deadunits;
	FFreeListTrashArray<CvUnitAI> m_units;

	FFreeListTrashArray<CvSelectionGroupAI> m_selectionGroups;

	FFreeListTrashArray<EventTriggeredData> m_eventsTriggered;
	CvEventMap m_mapEventsOccured;
	CvEventMap m_mapEventCountdown;
	UnitCombatPromotionArray m_aFreeUnitCombatPromotions;
	UnitClassPromotionArray m_aFreeUnitClassPromotions;

	std::vector< std::pair<int, PlayerVoteTypes> > m_aVote;
	std::vector< std::pair<UnitClassTypes, int> > m_aUnitExtraCosts;

	CvMessageQueue m_listGameMessages;
	CvPopupQueue m_listPopups;
	CvDiploQueue m_listDiplomacy;

	CvTurnScoreMap m_mapScoreHistory;
	CvTurnScoreMap m_mapEconomyHistory;
	CvTurnScoreMap m_mapIndustryHistory;
	CvTurnScoreMap m_mapAgricultureHistory;
	CvTurnScoreMap m_mapPowerHistory;
	CvTurnScoreMap m_mapCultureHistory;
	CvTurnScoreMap m_mapEspionageHistory;
	
	// FlagSystem Start
	int* m_pabPlayerFlags;

	void doGold();
	void doResearch();
	void doEspionagePoints();
	void doWarnings();
	void doEvents();

	bool checkExpireEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData) const;
	void expireEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData, bool bFail);
	bool isValidTriggerReligion(const CvEventTriggerInfo& kTrigger, CvCity* pCity, ReligionTypes eReligion) const;
	bool isValidTriggerCorporation(const CvEventTriggerInfo& kTrigger, CvCity* pCity, CorporationTypes eCorporation) const;
	CvCity* pickTriggerCity(EventTriggerTypes eTrigger) const;
	CvUnit* pickTriggerUnit(EventTriggerTypes eTrigger, CvPlot* pPlot, bool bPickPlot) const;
	bool isValidEventTech(TechTypes eTech, EventTypes eEvent, PlayerTypes eOtherPlayer) const;

	void verifyGoldCommercePercent();

	void processCivics(CivicTypes eCivic, int iChange);

	// for serialization
	virtual void read(FDataStreamBase* pStream);
	virtual void write(FDataStreamBase* pStream);

	void doUpdateCacheOnTurn();
	int getResearchTurnsLeftTimes100(TechTypes eTech, bool bOverflow) const;

	void getTradeLayerColors(std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview trade layer
	void getUnitLayerColors(GlobeLayerUnitOptionTypes eOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview unit layer
	void getResourceLayerColors(GlobeLayerResourceOptionTypes eOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview resource layer
	void getReligionLayerColors(ReligionTypes eSelectedReligion, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview religion layer
	void getCultureLayerColors(std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview culture layer
/*************************************************************************************************/
/**	AutoCast								27/05/10									Snarko	**/
/**																								**/
/**						Making the human able to set units to autocast spells					**/
/*************************************************************************************************/
	void doAutoCastPost();
/*************************************************************************************************/
/**	Autocast								END													**/
/*************************************************************************************************/
};

#endif
