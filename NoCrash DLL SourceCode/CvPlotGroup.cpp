// plotGroup.cpp

#include "CvGameCoreDLL.h"
#include "CvPlotGroup.h"
#include "CvPlot.h"
#include "CvGlobals.h"
#include "CvPlayerAI.h"
#include "CvMap.h"
#include "CvCity.h"
#include "CvDLLFAStarIFaceBase.h"
#include "FProfiler.h"
#include "CvSaveManifest.h"
#include "CvTaggedStream.h"
#include "CvSaveSizeProbe.h"

// Public Functions...

CvPlotGroup::CvPlotGroup()
{
	m_paiNumBonuses = NULL;

	reset(0, NO_PLAYER, true);
}


CvPlotGroup::~CvPlotGroup()
{
	uninit();
}


void CvPlotGroup::init(int iID, PlayerTypes eOwner, CvPlot* pPlot)
{
	//--------------------------------
	// Init saved data
	reset(iID, eOwner);

	//--------------------------------
	// Init non-saved data

	//--------------------------------
	// Init other game data
	addPlot(pPlot);
}


void CvPlotGroup::uninit()
{
	SAFE_DELETE_ARRAY(m_paiNumBonuses);

	m_plots.clear();
}

// FUNCTION: reset()
// Initializes data members that are serialized.
void CvPlotGroup::reset(int iID, PlayerTypes eOwner, bool bConstructorCall)
{
	int iI;

	//--------------------------------
	// Uninit class
	uninit();

	m_iID = iID;
	m_eOwner = eOwner;

	if (!bConstructorCall)
	{
		FAssertMsg((0 < GC.getNumBonusInfos()), "GC.getNumBonusInfos() is not greater than zero but an array is being allocated in CvPlotGroup::reset");
		m_paiNumBonuses = new int [GC.getNumBonusInfos()];
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiNumBonuses[iI] = 0;
		}
	}
}


void CvPlotGroup::addPlot(CvPlot* pPlot)
{
	XYCoords xy;

	xy.iX = pPlot->getX_INLINE();
	xy.iY = pPlot->getY_INLINE();

	insertAtEndPlots(xy);

	pPlot->setPlotGroup(getOwnerINLINE(), this);
}


void CvPlotGroup::removePlot(CvPlot* pPlot)
{
	CLLNode<XYCoords>* pPlotNode;

	pPlotNode = headPlotsNode();

	while (pPlotNode != NULL)
	{
		if (GC.getMapINLINE().plotSorenINLINE(pPlotNode->m_data.iX, pPlotNode->m_data.iY) == pPlot)
		{
			pPlot->setPlotGroup(getOwnerINLINE(), NULL);

			pPlotNode = deletePlotsNode(pPlotNode); // can delete this PlotGroup...
			break;
		}
		else
		{
			pPlotNode = nextPlotsNode(pPlotNode);
		}
	}
}


// Is the group still in one piece once the airlift link is counted?
// CvPlot::mergeCityPlotGroup joins the networks of a team's airlift cities into the group
// that holds one of the owner's, although they do not touch. The walk over neighbouring
// plots in recalculatePlots cannot see that link, so for such a group it never reached
// every plot, and each call tore the group down and built it again plot by plot.
// Here the same walk starts from every airlift city of the team in the group; the step
// between two plots is the one of plotGroupValid.
static bool isWholeThroughAirlift(CvPlotGroup* pPlotGroup)
{
	const PlayerTypes eOwner = pPlotGroup->getOwnerINLINE();
	const TeamTypes eTeam = GET_PLAYER(eOwner).getTeam();
	CvMap& kMap = GC.getMapINLINE();
	std::vector<CvPlot*> apOpen;
	std::vector<char> abSeen(kMap.numPlotsINLINE(), 0);
	bool bOwnersCity = false;	// mergeCityPlotGroup only links through a group with one of the owner's
	int iCount = 0;
	int iLoop;
	int iPlayer;
	int iDirection;
	CvCity* pLoopCity;
	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;

	for (iPlayer = 0; iPlayer < MAX_PLAYERS; ++iPlayer)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iPlayer);
		if (kPlayer.isAlive() && kPlayer.getTeam() == eTeam)
		{
			for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
			{
				pPlot = pLoopCity->plot();
				if (pLoopCity->getMaxAirlift() > 0 && pPlot->getPlotGroup(eOwner) == pPlotGroup)
				{
					if (iPlayer == eOwner)
					{
						bOwnersCity = true;
					}
					if (!abSeen[kMap.plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE())])
					{
						abSeen[kMap.plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE())] = 1;
						apOpen.push_back(pPlot);
						++iCount;
					}
				}
			}
		}
	}

	if (!bOwnersCity)
	{
		return false;
	}

	while (!apOpen.empty())
	{
		pPlot = apOpen.back();
		apOpen.pop_back();

		for (iDirection = 0; iDirection < NUM_DIRECTION_TYPES; ++iDirection)
		{
			pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iDirection));

			if (pAdjacentPlot != NULL && !abSeen[kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE())])
			{
				if (pAdjacentPlot->getPlotGroup(eOwner) == pPlotGroup
				 && pAdjacentPlot->isTradeNetwork(eTeam)
				 && pAdjacentPlot->isTradeNetworkConnected(pPlot, eTeam))
				{
					abSeen[kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE())] = 1;
					apOpen.push_back(pAdjacentPlot);
					++iCount;
				}
			}
		}
	}

	return (iCount == pPlotGroup->getLengthPlots());
}


void CvPlotGroup::recalculatePlots()
{
	PROFILE_FUNC();

	CLLNode<XYCoords>* pPlotNode;
	CvPlot* pPlot;
	CLinkList<XYCoords> oldPlotGroup;
	XYCoords xy;
	PlayerTypes eOwner;
	int iCount;

	eOwner = getOwnerINLINE();

	pPlotNode = headPlotsNode();

	if (pPlotNode != NULL)
	{
		pPlot = GC.getMapINLINE().plotSorenINLINE(pPlotNode->m_data.iX, pPlotNode->m_data.iY);

		iCount = 0;

		gDLL->getFAStarIFace()->SetData(&GC.getPlotGroupFinder(), &iCount);
		gDLL->getFAStarIFace()->GeneratePath(&GC.getPlotGroupFinder(), pPlot->getX_INLINE(), pPlot->getY_INLINE(), -1, -1, false, eOwner);

		if (iCount == getLengthPlots())
		{
			return;
		}

		if (isWholeThroughAirlift(this))
		{
			return;
		}
	}

	{
		PROFILE("CvPlotGroup::recalculatePlots update");

		oldPlotGroup.clear();

		pPlotNode = headPlotsNode();

		while (pPlotNode != NULL)
		{
			PROFILE("CvPlotGroup::recalculatePlots update 1");

			pPlot = GC.getMapINLINE().plotSorenINLINE(pPlotNode->m_data.iX, pPlotNode->m_data.iY);

			FAssertMsg(pPlot != NULL, "Plot is not assigned a valid value");

			xy.iX = pPlot->getX_INLINE();
			xy.iY = pPlot->getY_INLINE();

			oldPlotGroup.insertAtEnd(xy);

			pPlot->setPlotGroup(eOwner, NULL);

			pPlotNode = deletePlotsNode(pPlotNode); // will delete this PlotGroup...
		}

		pPlotNode = oldPlotGroup.head();

		while (pPlotNode != NULL)
		{
				PROFILE("CvPlotGroup::recalculatePlots update 2");

			pPlot = GC.getMapINLINE().plotSorenINLINE(pPlotNode->m_data.iX, pPlotNode->m_data.iY);

			FAssertMsg(pPlot != NULL, "Plot is not assigned a valid value");

			pPlot->updatePlotGroup(eOwner, true);

			pPlotNode = oldPlotGroup.deleteNode(pPlotNode);
		}
	}
}


int CvPlotGroup::getID() const
{
	return m_iID;
}


void CvPlotGroup::setID(int iID)
{
	m_iID = iID;
}


PlayerTypes CvPlotGroup::getOwner() const
{
	return getOwnerINLINE();
}


int CvPlotGroup::getNumBonuses(BonusTypes eBonus) const
{
	FAssertMsg(eBonus >= 0, "eBonus is expected to be non-negative (invalid Index)");
	FAssertMsg(eBonus < GC.getNumBonusInfos(), "eBonus is expected to be within maximum bounds (invalid Index)");
	return m_paiNumBonuses[eBonus];
}


bool CvPlotGroup::hasBonus(BonusTypes eBonus)
{
	return(getNumBonuses(eBonus) > 0);
}


void CvPlotGroup::changeNumBonuses(BonusTypes eBonus, int iChange)
{
	CLLNode<XYCoords>* pPlotNode;
	CvCity* pCity;
	int iOldNumBonuses;

	FAssertMsg(eBonus >= 0, "eBonus is expected to be non-negative (invalid Index)");
	FAssertMsg(eBonus < GC.getNumBonusInfos(), "eBonus is expected to be within maximum bounds (invalid Index)");

	if (iChange != 0)
	{
		iOldNumBonuses = getNumBonuses(eBonus);

		m_paiNumBonuses[eBonus] = (m_paiNumBonuses[eBonus] + iChange);

		//FAssertMsg(m_paiNumBonuses[eBonus] >= 0, "m_paiNumBonuses[eBonus] is expected to be non-negative (invalid Index)"); XXX

		pPlotNode = headPlotsNode();

		while (pPlotNode != NULL)
		{
			pCity = GC.getMapINLINE().plotSorenINLINE(pPlotNode->m_data.iX, pPlotNode->m_data.iY)->getPlotCity();

			if (pCity != NULL)
			{
				if (pCity->getOwnerINLINE() == getOwnerINLINE())
				{
					pCity->changeNumBonuses(eBonus, iChange);
				}
			}

			pPlotNode = nextPlotsNode(pPlotNode);
		}
	}

//FfH Damage Types: Added by Kael 08/23/2007
	if (getOwnerINLINE() != NO_PLAYER)
	{
		int iLoop;
		CvUnit* pLoopUnit;
		for (pLoopUnit = GET_PLAYER(getOwnerINLINE()).firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = GET_PLAYER(getOwnerINLINE()).nextUnit(&iLoop))
		{
			pLoopUnit->updateBonusAffinity(eBonus);
		}
	}
//FfH: End Add

}


void CvPlotGroup::insertAtEndPlots(XYCoords xy)
{
	m_plots.insertAtEnd(xy);
}


CLLNode<XYCoords>* CvPlotGroup::deletePlotsNode(CLLNode<XYCoords>* pNode)
{
	CLLNode<XYCoords>* pPlotNode;

	pPlotNode = m_plots.deleteNode(pNode);

	if (getLengthPlots() == 0)
	{
		GET_PLAYER(getOwnerINLINE()).deletePlotGroup(getID());
	}

  return pPlotNode;
}


CLLNode<XYCoords>* CvPlotGroup::nextPlotsNode(CLLNode<XYCoords>* pNode)
{
	return m_plots.next(pNode);
}


int CvPlotGroup::getLengthPlots()
{
	return m_plots.getLength();
}


CLLNode<XYCoords>* CvPlotGroup::headPlotsNode()
{
	return m_plots.head();
}


// Tag numbers for this class's tagged record. APPEND ONLY: renumbering an existing
// tag makes every save written before the change decode that field as something
// else, silently. A retired field leaves its number unused rather than handing it on.
namespace
{
	enum PlotGroupTag
	{
		TAG_ID = 1,
		TAG_OWNER,
	};
}
void CvPlotGroup::read(FDataStreamBase* pStream)
{
	// Init saved data
	reset();

	uint uiFlag=0;
	pStream->Read(&uiFlag);	// flags for expansion
	if (uiFlag >= 1)
	{
		// Tagged. Order does not matter, an unknown tag is stepped over, and a field
		// the writer omitted keeps what reset() gave it.
		CvTagReader kReader(pStream);
		while (kReader.next())
		{
			switch (kReader.tag())
			{
			case TAG_ID: m_iID = kReader.asInt(); break;
			case TAG_OWNER: m_eOwner = (PlayerTypes)kReader.asInt(); break;
			default: kReader.skip(); break;
			}
		}
	}
	else
	{
		// Positional, exactly as it always was. This branch is the compatibility
		// shim; it is not new code and must not be edited.
		pStream->Read(&m_iID);
		pStream->Read((int*)&m_eOwner);
	}

	FAssertMsg((0 < GC.getNumBonusInfos()), "GC.getNumBonusInfos() is not greater than zero but an array is being allocated in CvPlotGroup::read");
	CvSaveManifest::readArray(pStream, CvSaveManifest::CONTENT_BONUS, m_paiNumBonuses);

	m_plots.Read(pStream);
}


void CvPlotGroup::write(FDataStreamBase* pStream)
{
	CvSaveSizeProbe::countObject("CvPlotGroup");
	uint uiFlag=1;	// 1: tagged fields (CvTaggedStream)
	pStream->Write(uiFlag);		// flag for expansion
	{
		CvTagWriter kWriter(pStream, "CvPlotGroup");
		kWriter.write(TAG_ID, m_iID);
		kWriter.write(TAG_OWNER, (int)m_eOwner);
		kWriter.end();
	}

	FAssertMsg((0 < GC.getNumBonusInfos()), "GC.getNumBonusInfos() is not greater than zero but an array is being allocated in CvPlotGroup::write");
	pStream->Write(GC.getNumBonusInfos(), m_paiNumBonuses);

	m_plots.Write(pStream);
}
