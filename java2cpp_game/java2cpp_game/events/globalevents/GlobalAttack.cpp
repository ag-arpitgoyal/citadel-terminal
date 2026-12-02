#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class GlobalAttack extends GlobalDisplayEvent 
{
   public Coords srcLocation;
   public Coords targetLocation;
   public float damage;
   public int typeID;
   public std::string srcID;
   public std::string targetID;
   public int srcPID;
   public static final std::string name = "attack";

   public:
   std::string name() 
   {
      return "attack";
   }

   public:
   GlobalAttac k(void* source, Coords srcLocation, Coords targetLocation, float damage, int typeID, std::string srcID, std::string targetID, int srcPID) 
   {
      super(source);
      this.srcLocation = srcLocation;
      this.targetLocation = targetLocation;
      this.damage = damage;
      this.typeID = typeID;
      this.srcID = srcID;
      this.targetID = targetID;
      this.srcPID = srcPID;
   }

   public:
   void* inPerspective[](int playerPerspective) 
   {
      void* ret[] = new void*[]{MapHelper.convertUserEncodePerspective(this.srcLocation.x, this.srcLocation.y, playerPerspective), MapHelper.convertUserEncodePerspective(this.targetLocation.x, this.targetLocation.y, playerPerspective), this.damage, this.typeID, this.srcID, this.targetID, samePlayerToPlayerID(this.srcPID == playerPerspective)};
      return ret;
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}