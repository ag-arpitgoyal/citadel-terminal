#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class GlobalMove extends GlobalDisplayEvent 
{
   public Coords oldLocation;
   public Coords newLocation;
   public Coords nextLocation;
   public int typeID;
   public std::string gid;
   public int srcPID;
   public static final std::string name = "move";

   public:
   std::string name() 
   {
      return "move";
   }

   public:
   GlobalMov e(void* source, Coords oldLocation, Coords newLocation, Coords nextLocation, int typeID, std::string gid, int srcPID) 
   {
      super(source);
      this.oldLocation = oldLocation;
      this.newLocation = newLocation;
      this.nextLocation = nextLocation;
      this.typeID = typeID;
      this.gid = gid;
      this.srcPID = srcPID;
   }

   public:
   void* inPerspective[](int playerPerspective) 
   {
      void* ret[] = new void*[]{MapHelper.convertUserEncodePerspective(this.oldLocation.x, this.oldLocation.y, playerPerspective), MapHelper.convertUserEncodePerspective(this.newLocation.x, this.newLocation.y, playerPerspective), MapHelper.convertUserEncodePerspective(this.nextLocation.x, this.nextLocation.y, playerPerspective), this.typeID, this.gid, samePlayerToPlayerID(this.srcPID == playerPerspective)};
      return ret;
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}