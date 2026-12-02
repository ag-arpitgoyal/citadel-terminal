#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public interface TowerGame 
{
   void run(Map<std::string, void*> auto 1, Player auto 2, Player auto 3, Optional<std::string> auto 4) throws InterruptedException;
}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}