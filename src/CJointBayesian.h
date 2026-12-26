/////////////////////////////////////////////////////////////////////////////
//
// Rémi Coulom
//
// December, 2004
//
/////////////////////////////////////////////////////////////////////////////
#ifndef CJointBayesian_Declared
#define CJointBayesian_Declared

#include <vector>

class CResultSet;
class CDistributionCollection;
class CBradleyTerry;

class CJointBayesian
{
 private: //////////////////////////////////////////////////////////////////
  const CResultSet &rs;
  CDistributionCollection &dc;
  const CBradleyTerry &bt;
  int *pindex;
  int indexMax;
  std::vector<int> vCacheOffset; // for each game
  std::vector<double> vLogCache;
  double LogMax;

  void RecursiveJointBayesian(int player, int indexTotal);
  double LogProbability(int g, double Delta) const;
  double GetProbability() const;

 public: ///////////////////////////////////////////////////////////////////
 CJointBayesian(const CResultSet &rsInit,
                CDistributionCollection &dcInit,
                const CBradleyTerry &btInit);

 void RunComputation();

 ~CJointBayesian();
};

#endif
