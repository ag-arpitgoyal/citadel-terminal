#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class GlobalDeath extends GlobalDisplayEvent 
{
   public Coords srcLocation;
   public int typeID;
   public std::string srcID;
   public int srcPID;
   public boolean removed;
   public static final std::string name = "death";

   public:
   std::string name() 
   {
      return "death";
   }

   public:
   GlobalDeat h(void* source, Coords srcLocation, int typeID, std::string srcID, int srcPID, boolean removed) 
   {
      super(source);
      this.srcLocation = srcLocation;
      this.typeID = typeID;
      this.srcID = srcID;
      this.srcPID = srcPID;
      this.removed = removed;
   }

   public:
   void* inPerspective[](int playerPerspective) 
   {
      void* ret[] = new void*[]{MapHelper.convertUserEncodePerspective(this.srcLocation.x, this.srcLocation.y, playerPerspective), this.typeID, this.srcID, samePlayerToPlayerID(this.srcPID == playerPerspective), this.removed};
      return ret;
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}