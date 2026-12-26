/////////////////////////////////////////////////////////////////////////////
//
// Rémi Coulom
//
// December, 2004
//
/////////////////////////////////////////////////////////////////////////////
#include <cmath>
#include <map>
#include <utility>

#include "CJointBayesian.h"
#include "CResultSet.h"
#include "CCDistribution.h"
#include "CDistributionCollection.h"
#include "CBradleyTerry.h"

#include <iostream>

/////////////////////////////////////////////////////////////////////////////
// Constructor
/////////////////////////////////////////////////////////////////////////////
CJointBayesian::CJointBayesian(const CResultSet &rsInit,
                               CDistributionCollection &dcInit,
                               const CBradleyTerry &btInit) :
 rs(rsInit),
 dc(dcInit),
 bt(btInit),
 indexMax(dc.GetDiscretizationSize() - 1)
{
 pindex = new int[rs.GetPlayers()];

 //
 // Pre-compute a cache of log-probabilities (one table for each different score)
 //
 const double Dispersion = bt.GetDispersion();
 std::map<double, int> mapOffset;
 LogMax = 0;
 for (int g = 0; g < rs.GetGames(); g++)
 {
  const int Offset = vLogCache.size();
  std::pair<std::map<double, int>::iterator, bool> p =
   mapOffset.insert(std::make_pair(rs.GetScore(g), Offset));
  vCacheOffset.push_back(p.first->second);

  if (p.second)
   for (int i = 0; i < indexMax * 2 + 1; i++)
    vLogCache.push_back(LogProbability(g, dc.ValueFromIndex(i) -
                                          dc.ValueFromIndex(indexMax)) /
                        Dispersion);

  //
  // Compare with the current ratings, so that many games don't underflow
  //
  LogMax += LogProbability(g, bt.GetElo(rs.GetWhite(g)) -
                              bt.GetElo(rs.GetBlack(g))) / Dispersion;
 }
}

/////////////////////////////////////////////////////////////////////////////
// Log-likelihood of a game
/////////////////////////////////////////////////////////////////////////////
double CJointBayesian::LogProbability(int g, double Delta) const
{
 double Result = 0;
 if (rs.GetLoss(g) > 0)
  Result += rs.GetLoss(g) * std::log(bt.LossProbability(Delta));
 if (rs.GetDraw(g) > 0)
  Result += rs.GetDraw(g) * std::log(bt.DrawProbability(Delta));
 if (rs.GetWin(g) > 0)
  Result += rs.GetWin(g) * std::log(bt.WinProbability(Delta));
 return Result;
}

/////////////////////////////////////////////////////////////////////////////
// Destructor
/////////////////////////////////////////////////////////////////////////////
CJointBayesian::~CJointBayesian()
{
 delete[] pindex;
}

/////////////////////////////////////////////////////////////////////////////
// Get probability from indices
/////////////////////////////////////////////////////////////////////////////
double CJointBayesian::GetProbability() const
{
 double Log = -LogMax;

 for (int i = rs.GetGames(); --i >= 0;)
  Log += vLogCache[indexMax +
                   pindex[rs.GetWhite(i)] -
                   pindex[rs.GetBlack(i)] +
                   vCacheOffset[i]];

 return std::exp(Log);
}

/////////////////////////////////////////////////////////////////////////////
// Recursive helper function
/////////////////////////////////////////////////////////////////////////////
void CJointBayesian::RecursiveJointBayesian(int player, int indexTotal)
{
 if (player < 0)
 {
  double p = GetProbability();
  for (int i = rs.GetPlayers(); --i >= 0;)
   dc.GetDistribution(i).Add(pindex[i], p);
  return;
 }

 int max = indexMax;
 if (max > indexTotal)
  max = indexTotal;

 int min = 0;
 if (min < indexTotal - player * indexMax)
  min = indexTotal - player * indexMax;

 for (pindex[player] = max + 1; --pindex[player] >= min;)
  RecursiveJointBayesian(player - 1, indexTotal - pindex[player]);
}

/////////////////////////////////////////////////////////////////////////////
// Estimate rating distributions
/////////////////////////////////////////////////////////////////////////////
void CJointBayesian::RunComputation()
{
 for (int i = rs.GetPlayers(); --i >= 0;)
  dc.GetDistribution(i).Reset();

 RecursiveJointBayesian(rs.GetPlayers() - 1,
                        dc.GetDiscretizationSize() * rs.GetPlayers() / 2);

 for (int i = rs.GetPlayers(); --i >= 0;)
  dc.GetDistribution(i).Normalize();
}
