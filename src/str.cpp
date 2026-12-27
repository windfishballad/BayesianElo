////////////////////////////////////////////////////////////////////////////
//
// str.cpp
//
// CSTR class
// (Seven Tag Roster)
//
// Remi Coulom
//
// june 1996
//
////////////////////////////////////////////////////////////////////////////
#include <cstdlib>
#include <cstring>

#include "debug.h"
#include "str.h"
#include "CRmobScore.h"

////////////////////////////////////////////////////////////////////////////
// Safe copy of a string to another string with limited size
////////////////////////////////////////////////////////////////////////////
static void SafeCopy(char *pszDest, const char *pszOrig, int Size)
{
 strncpy(pszDest, pszOrig, Size);
 pszDest[Size - 1] = 0;
}

////////////////////////////////////////////////////////////////////////////
// Default constructor
////////////////////////////////////////////////////////////////////////////
CSTR::CSTR()
{
 Reset();
}

////////////////////////////////////////////////////////////////////////////
// Reset function
////////////////////////////////////////////////////////////////////////////
void CSTR::Reset()
{
 *szEvent = 0;
 *szSite  = 0;
 *szRound = 0;
 *szWhite = 0;
 *szBlack = 0;
 Result   = Unknown;
 RmobStatus = NoRmobScore;
 RmobScore = 0.5;
 CdbScore = 0;
 date = CDate::Today();
}

////////////////////////////////////////////////////////////////////////////
// Functions to set strings
////////////////////////////////////////////////////////////////////////////
void CSTR::SetRmobScore(const char *psz)
{
 RmobStatus = CRmobScore::Parse(psz, RmobScore) ? GoodRmobScore : BadRmobScore;
}

//
// Evaluation of the opening, for instance "+0.44". Positive if White is better
//
void CSTR::SetCdbScore(const char *psz)
{
 CdbScore = std::strtod(psz, 0);
}

void CSTR::SetEvent(const char *psz)
{
 SafeCopy(szEvent, psz, sizeof szEvent);
}

void CSTR::SetSite(const char *psz)
{
 SafeCopy(szSite, psz, sizeof szSite);
}

void CSTR::SetRound(const char *psz)
{
 SafeCopy(szRound, psz, sizeof szRound);
}

void CSTR::SetWhite(const char *psz)
{
 SafeCopy(szWhite, psz, sizeof szWhite);
}

void CSTR::SetBlack(const char *psz)
{
 SafeCopy(szBlack, psz, sizeof szBlack);
}

void CSTR::SetResult(int i)
{
 ASSERT(i >= BlackWins && i <= Unknown);
 Result = i;
}
