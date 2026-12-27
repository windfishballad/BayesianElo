/////////////////////////////////////////////////////////////////////////////
//
// Evaluation of the position at the end of the opening
//
// It is the average of the first evaluation of each player. They are read in
// the comments that cutechess writes in the format of TCEC: "wv=0.31" is an
// evaluation from the point of view of White, "wv=M12" a mate for White and
// "wv=-M12" a mate for Black. Moves of the opening book don't have any.
//
/////////////////////////////////////////////////////////////////////////////
#ifndef CBookExit_Declared
#define CBookExit_Declared

#include <cstdlib>
#include <cstring>

class CBookExit // be
{
 private: //////////////////////////////////////////////////////////////////
  int Plies;
  int Variations; // depth of variations, which are ignored
  bool fKnown[2]; // for each parity of the number of plies
  double Eval[2];

  static bool Parse(const char *psz, double &x)
  {
   double Sign = 1;
   if (*psz == '-' || *psz == '+')
    Sign = *psz++ == '-' ? -1 : 1;

   if (*psz == 'M')
   {
    x = Sign * 1000;
    return true;
   }

   char *pszEnd;
   x = Sign * std::strtod(psz, &pszEnd);
   return pszEnd != psz;
  }

 public: ///////////////////////////////////////////////////////////////////
  CBookExit(): Plies(0), Variations(0)
  {
   fKnown[0] = fKnown[1] = false;
   Eval[0] = Eval[1] = 0;
  }

  void OpenVariation() {Variations++;}
  void CloseVariation() {if (Variations > 0) Variations--;}
  void AddMove() {if (!Variations) Plies++;}

  //
  // Comment after a move
  //
  void AddComment(const char *psz)
  {
   const int i = Plies & 1;
   if (!Plies || Variations || fKnown[i])
    return;

   for (const char *p = psz; (p = std::strstr(p, "wv=")) != 0; p += 3)
    if (p == psz || p[-1] == ' ' || p[-1] == ',')
    {
     fKnown[i] = Parse(p + 3, Eval[i]);
     return;
    }
  }

  //
  // Without any evaluation, White is supposed to be better
  //
  bool IsBlackBetter() const {return Eval[0] + Eval[1] < 0;}
};

#endif
