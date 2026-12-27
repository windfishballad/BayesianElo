/////////////////////////////////////////////////////////////////////////////
//
// Rémi Coulom
//
// December, 2004
//
/////////////////////////////////////////////////////////////////////////////
#include "EloDataFromFile.h"
#include "pgnlex.h"
#include "pgn.h"
#include "str.h"
#include "CResultSet.h"
#include "CBookExit.h"

#include <map>
#include <string>
#include <iostream>

/////////////////////////////////////////////////////////////////////////////
// Skip a game, and read the evaluations at the end of the opening
/////////////////////////////////////////////////////////////////////////////
static void SkipGame(CPGNLex &pgnlex, CBookExit &be)
{
 int Token = pgnlex.GetToken();

 while (Token != CPGNLex::TOK_EOF)
 {
  if (Token == CPGNLex::TOK_Symbol)
   be.AddMove();
  else if (Token == CPGNLex::TOK_Comment)
   be.AddComment(pgnlex.TokenString());
  else if (Token == CPGNLex::TOK_RAVOpen)
   be.OpenVariation();
  else if (Token == CPGNLex::TOK_RAVClose)
   be.CloseVariation();

  int TokenPrev = Token;
  Token = pgnlex.ReadNextToken(); 

  if (TokenPrev == CPGNLex::TOK_GameTermination ||
      Token == CPGNLex::TOK_EOF ||
      (TokenPrev != CPGNLex::TOK_TagClose &&
       TokenPrev != CPGNLex::TOK_BOF &&
       Token == CPGNLex::TOK_TagOpen))
   return;
 }

 return;
}

/////////////////////////////////////////////////////////////////////////////
// Read all data for Elo calculation
/////////////////////////////////////////////////////////////////////////////
void EloDataFromFile(CPGNLex &pgnlex,
                     CResultSet &rs,
                     std::vector<std::string> &vNames)
{
 int Players = 0;
 int Ignored = 0;
 int RmobGames = 0;
 int BadRmobScores = 0;
 int KomiGames = 0;
 int BadKomiResults = 0;
 int Swapped = 0;

 //
 // Add current players to the name map
 //
 std::map<std::string, int> NameMap;
 for (int i = vNames.size(); --i >= 0;)
 {
  std::pair<const std::string, int> Pair(vNames[i], i);
  NameMap.insert(Pair);
  Players++;
 }

 //
 // Loop over games
 //
 while (1)
 {
  CSTR str;
  int fTheEnd = CPGN::ReadSTR(str, pgnlex);
  CBookExit be;
  SkipGame(pgnlex, be);
  
  if (!fTheEnd)
  {
   //
   // Ignore unknown results
   //
   int r = str.GetResult();
   if (r < 0 || r > 2)
    Ignored++;
   else if (str.GetKomiResult() == CSTR::BadKomiResult)
    BadKomiResults++;
   else if (str.GetKomiResult() == CSTR::NoKomiResult &&
            str.GetRmobStatus() == CSTR::BadRmobScore)
    BadRmobScores++;
   else
   {
    std::string sWhite(str.GetWhite());
    std::string sBlack(str.GetBlack());

    {
     std::pair<const std::string, int> Pair(sWhite, Players);
     if (NameMap.insert(Pair).second)
     {
      Players++;
      vNames.push_back(sWhite);
     }
    }
    {
     std::pair<const std::string, int> Pair(sBlack, Players);
     if (NameMap.insert(Pair).second)
     {
      Players++;
      vNames.push_back(sBlack);
     }
    }

    int WhitePlayer = NameMap.find(sWhite)->second;
    int BlackPlayer = NameMap.find(sBlack)->second;

    //
    // The reset mobility score replaces the result. With a komi, it only
    // tells who won.
    //
    double Score = 0.5 * r;
    if (str.GetKomiResult() != CSTR::NoKomiResult)
    {
     Score = 0.5 * str.GetKomiResult();
     KomiGames++;
    }
    else if (str.GetRmobStatus() == CSTR::GoodRmobScore)
    {
     Score = str.GetRmobScore();
     RmobGames++;
    }

    //
    // The model gives the advantage to White. If the opening is better for
    // Black, swap the players, so that the better side is always first.
    //
    if (be.IsBlackBetter())
    {
     rs.AppendScore(BlackPlayer, WhitePlayer, 1 - Score);
     Swapped++;
    }
    else
     rs.AppendScore(WhitePlayer, BlackPlayer, Score);
   }
  }

  if (rs.GetGames() % 1000 == 0 || fTheEnd)
  {
   std::cerr << rs.GetGames() << " game(s) loaded, ";
   std::cerr << Ignored << " game(s) with unknown result ignored.\r";
  }

  if (fTheEnd)
  {
   std::cerr << '\n';
   if (RmobGames)
    std::cerr << RmobGames << " game(s) with a reset mobility score.\n";
   if (KomiGames)
    std::cerr << KomiGames << " game(s) with a komi, rated by who won it.\n";
   if (BadKomiResults)
    std::cerr << BadKomiResults << " game(s) with a wrong komi result ignored.\n";
   if (Swapped)
    std::cerr << Swapped << " game(s) with a better opening for Black, players swapped.\n";
   if (BadRmobScores)
    std::cerr << BadRmobScores << " game(s) with a wrong reset mobility score ignored.\n";
   break;
  }
 }
}
