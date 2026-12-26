/////////////////////////////////////////////////////////////////////////////
//
// Rémi Coulom
//
// December, 2004
//
/////////////////////////////////////////////////////////////////////////////
#ifndef CCondensedResults_Declared
#define CCondensedResults_Declared

#include <iosfwd>

class CResultSet;

class CCondensedResult // cr
{
 public:
  int Opponent;
  int TrueGames;
  double w_ij;
  double d_ij;
  double l_ij;
  double w_ji;
  double d_ji;
  double l_ji;

  //
  // Total of m * (1 - m) for the games that count as m of a win (sw) or of a
  // loss (sl), and 1 - m of a draw. It is 0 for the usual results.
  //
  double sw_ij;
  double sl_ij;
  double sw_ji;
  double sl_ji;

  void Reset();
  double Games() const {return w_ij + d_ij + l_ij + w_ji + d_ji + l_ji;}
  double Score() const {return w_ij + l_ji + (d_ij + d_ji) * 0.5;}
};

class CCondensedResults // crs
{
 private: ///////////////////////////////////////////////////////////////////
  int Players;
  int *pOpponents;
  CCondensedResult **ppcr;

 public: ////////////////////////////////////////////////////////////////////
  CCondensedResults(const CResultSet &rs);

  void AddPrior(float PriorDraw);

  int GetPlayers() const {return Players;}
  int GetOpponents(int Player) const {return pOpponents[Player];}

  const CCondensedResult &GetCondensedResult(int Player, int i) const
   {return ppcr[Player][i];}
  CCondensedResult &GetCondensedResult(int Player, int i)
   {return ppcr[Player][i];}
  CCondensedResult &FindOpponent(int Player, int Opponent);

  double CountGames(int Player) const;
  int CountTrueGames(int Player) const;
  double CountDraws(int Player) const;
  double Score(int Player) const; // win = 2, draw = 1
  double AverageOpponent(int Player, const double *pelo) const;

  void Dump(std::ostream &out) const;

  ~CCondensedResults();
};

#endif
