#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class DeathEvent extends Eventvoid* 
{
   protected Gameobject sourceGamevoid*;
   protected void* deathInfo;

   public:
   DeathEven t(void* source, Gameobject sourceGamevoid*, void* deathInfo) 
   {
      super(source);
      this.sourceGamevoid* = sourceGamevoid*;
      this.deathInfo = deathInfo;
   }

   public:
   Gameobject getSourceGamevoid*() 
   {
      return this.sourceGamevoid*;
   }

   public:
   void* getDeathInfo() 
   {
      return this.deathInfo;
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}