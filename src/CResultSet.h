/////////////////////////////////////////////////////////////////////////////
//
// Rémi Coulom
//
// December, 2004
//
/////////////////////////////////////////////////////////////////////////////
#ifndef CResultSet_Declared
#define CResultSet_Declared

#include <vector>
#include <string>

class CResultSet // rs
{
 private: //////////////////////////////////////////////////////////////////
  std::vector<unsigned> vWhite;
  std::vector<unsigned> vBlack;
  std::vector<double> vScore; // White's score, 0 to 1

  unsigned Players;

 public: ///////////////////////////////////////////////////////////////////
  CResultSet(): Players(0) {}
  CResultSet(const CResultSet &rs, int Player);
  CResultSet(const CResultSet &rs, int Player1, int Player2);

  unsigned GetPlayers() const {return Players;}
  int GetGames() const {return vScore.size();}
  int CountGames(unsigned Player) const;

  int GetWhite(int i) const {return vWhite[i];}
  int GetBlack(int i) const {return vBlack[i];}
  double GetScore(int i) const {return vScore[i];}

  //
  // 0 = Black won, 2 = White won, 1 = anything else
  //
  int GetResult(int i) const
  {
   return vScore[i] >= 1 ? 2 : vScore[i] <= 0 ? 0 : 1;
  }

  //
  // A score is a part of win or loss, and the rest is a draw. For instance
  // 0.625 is a quarter of a win and three quarters of a draw. The usual
  // results are a whole win, draw or loss.
  //
  double GetWin(int i) const {return vScore[i] > 0.5 ? 2 * vScore[i] - 1 : 0;}
  double GetLoss(int i) const {return vScore[i] < 0.5 ? 1 - 2 * vScore[i] : 0;}
  double GetDraw(int i) const {return 1 - GetWin(i) - GetLoss(i);}

  void Reset();
  void Append(unsigned w, unsigned b, unsigned r);
  void AppendScore(unsigned w, unsigned b, double Score);
  void RemoveGame(int Index);
  void RemovePlayer(unsigned Player);
  void RemoveRarePlayers(int Threshold);

  void PackPlayers(std::vector<std::string> &vName);

  void Extract(CResultSet &rs1, CResultSet &rs2, unsigned Seed) const;
  int Connect(unsigned Player,
              int ForbiddenResult,
              std::vector<std::string> &vecName);
};

#endif
