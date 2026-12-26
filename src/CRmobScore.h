/////////////////////////////////////////////////////////////////////////////
//
// Reset mobility scores
//
// "g2.5" means that White secured G2.5, "-g2.5" that Black did, and "0" that
// nobody secured anything. A mate is g0.0 and a stalemate g0.5.
//
// White's score is 0.5 + 0.5 * 2^(-2G), or 0.5 - 0.5 * 2^(-2G) when Black
// secured G. So a mate is 1, a stalemate 0.75, G1 0.625, G1.5 0.5625...
//
/////////////////////////////////////////////////////////////////////////////
#ifndef CRmobScore_Declared
#define CRmobScore_Declared

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <string>

class CRmobScore
{
 public: ///////////////////////////////////////////////////////////////////
  //
  // Convert to White's score, between 0 and 1. Returns false if psz is wrong.
  //
  static bool Parse(const char *psz, double &Score)
  {
   if (std::string(psz) == "0")
   {
    Score = 0.5;
    return true;
   }

   double Sign = 1;
   if (*psz == '-')
   {
    Sign = -1;
    psz++;
   }

   if (*psz != 'g' && *psz != 'G')
    return false;
   psz++;
   if (!std::isdigit((unsigned char)*psz))
    return false;

   char *pszEnd;
   const double DoubleG = 2 * std::strtod(psz, &pszEnd);
   if (*pszEnd || DoubleG != std::floor(DoubleG) || DoubleG > 126)
    return false;

   Score = 0.5 + Sign * 0.5 * std::pow(2.0, -DoubleG);
   return true;
  }

  //
  // Convert back from White's score
  //
  static std::string ToString(double Score)
  {
   const double x = 2 * Score - 1;
   if (x == 0)
    return "0";

   const int DoubleG = int(std::floor(0.5 - std::log(std::fabs(x)) / std::log(2.0)));
   std::ostringstream os;
   os << (x < 0 ? "-g" : "g") << DoubleG / 2 << (DoubleG % 2 ? ".5" : ".0");
   return os.str();
  }
};

#endif
