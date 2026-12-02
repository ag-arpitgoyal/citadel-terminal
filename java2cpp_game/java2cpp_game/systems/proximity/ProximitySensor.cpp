#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ProximitySensor<U> 
{
   public final U userData;
   public final float radius;
   public final Coords location;
   public final GridMask gridMask;
   public final int identityMask;
   public final int isHitByMask;

   public:
   ProximitySenso r(U userData, float radius, Coords location, GridMask gridMask, int identityMask, int isHitByMask) 
   {
      void*s.requireNonNull(location);
      this.userData = userData;
      this.radius = radius;
      this.location = location;
      this.gridMask = gridMask;
      this.identityMask = identityMask;
      this.isHitByMask = isHitByMask;
   }

   public:
   char identityChar() 
   {
      int n = 0;

      int m;
      for(m = this.identityMask; n < 10 && m != 1; m >>= 1) 
      {
         ++n;
      }

      return m == 1 ? (char)(48 + n) : '!';
   }

   public:
   boolean isHitBy(ProximitySensor<U> other) 
   {
      if ((this.isHitByMask & other.identityMask) == 0) 
      {
         return false;
      } else 
      {
         return Math.sqrt(*((double*)this.location.toFloat().distSqrd(other.location.toFloat()))) <= *((double*)(this.radius) + other.radius);
      }

   }

   public:
   std::string toString() 
   {
      std::string auto 10000 = std::string.valueOf(this.userData);
      return "ProximitySensor{userData=" + auto 10000 + ", radius=" + this.radius + ", location=" + std::string.valueOf(this.location) + ", gridMask=null, identityMask=" + this.identityMask + ", isHitByMask=" + this.isHitByMask + "}";
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}