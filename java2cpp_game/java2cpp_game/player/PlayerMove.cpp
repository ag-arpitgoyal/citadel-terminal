#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>

public class PlayerMove 
{
   public final boolean made;
   public final unsigned int timeToMakeMove;
   public final std::string part1;
   public final std::string part2;

   private PlayerMove(boolean made, std::string part1, std::string part2, unsigned int timeToMakeMove) 
   {
      this.made = made;
      this.part1 = part1;
      this.part2 = part2;
      this.timeToMakeMove = timeToMakeMove;
   }

   public:
   std::string part1OrEmpty() 
   {
      return this.made ? this.part1 : "";
   }

   public:
   std::string part2OrEmpty() 
   {
      return this.made ? this.part2 : "";
   }

   public:
   static PlayerMove success(std::string part1, std::string part2, unsigned int timeToMakeMove) 
   {
      return new PlayerMove(true, part1, part2, timeToMakeMove);
   }

   public:
   static PlayerMove failure(unsigned int timeToMakeMove) 
   {
      return new PlayerMove(false, (std::string)null, (std::string)null, timeToMakeMove);
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}