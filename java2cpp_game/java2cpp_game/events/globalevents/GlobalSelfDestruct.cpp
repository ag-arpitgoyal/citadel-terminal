#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class GlobalSelfDestruct extends GlobalDisplayEvent 
{
   public Coords srcLocation;
   public ArrayList<Coords> targetLocations;
   public float damage;
   public int typeID;
   public std::string srcID;
   public int srcPID;
   public static final std::string name = "selfDestruct";

   public:
   std::string name() 
   {
      return "selfDestruct";
   }

   public:
   GlobalSelfDestruc t(void* source, Coords srcLocation, ArrayList<Coords> targetLocations, float damage, int typeID, std::string srcID, int srcPID) 
   {
      super(source);
      this.srcLocation = srcLocation;
      this.targetLocations = targetLocations;
      this.damage = damage;
      this.typeID = typeID;
      this.srcID = srcID;
      this.srcPID = srcPID;
   }

   public:
   void* inPerspective[](int playerPerspective) 
   {
      void* ret[] = new void*[6];
      ret[0] = MapHelper.convertUserEncodePerspective(this.srcLocation.x, this.srcLocation.y, playerPerspective);
      std::deque<int[]> newVecs;
      Iterator auto 4 = this.targetLocations.iterator();

      while(auto 4.hasNext()) 
      {
         Coords loc = (Coords)auto 4.next();
         newVecs.push_back(MapHelper.convertUserEncodePerspective(loc.x, loc.y, playerPerspective));
      }

      ret[1] = newVecs;
      ret[2] = this.damage;
      ret[3] = this.typeID;
      ret[4] = this.srcID;
      ret[5] = samePlayerToPlayerID(this.srcPID == playerPerspective);
      return ret;
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}