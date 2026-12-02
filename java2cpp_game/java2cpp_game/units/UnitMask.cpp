#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>

public enum UnitMask 
{
   P1WalkersGetHit,
   P1TowersGetHit,
   TargetBothOfP2sUnits,
   TargetP2sWalkers,
   TargetP2sTowers,
   P2WalkersGetHit,
   P2TowersGetHit,
   TargetBothOfP1sUnits,
   TargetP1sWalkers,
   TargetP1sTowers;

   public int b = 1 << this.ordinal();
}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}