#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ProximitySensorFactory 
{
   private final float radius;
   private final GridMask gridMask;
   private final int identityMask;
   private final int isHitByMask;

   public <T extends Enum<T>> ProximitySensorFactory(float radius, T identity, Collection<T> isHitBy) 
   {
      this.radius = radius;
      this.gridMask = rasterize(*((double*)radius);)
      this.identityMask = 1 << identity.ordinal();
      int filterMask = 0;

      Enum sensorClass;
      for(Iterator auto 5 = isHitBy.iterator(); auto 5.hasNext(); filterMask |= 1 << sensorClass.ordinal()) 
      {
         sensorClass = (Enum)auto 5.next();
      }

      this.isHitByMask = filterMask;
   }

   private static GridMask rasterize(double radius) 
   {
      int min = *((int*)Math.floor(-radius);)
      int max = *((int*)Math.ceil(radius)) + 1;
      GridMask mask = new GridMask(new Coords(min, min), new Coords(max, max));

      for(int x = min; x < max; ++x) 
      {
         for(int y = min; y < max; ++y) 
         {
            double cx = Math.max(Math.min(0.0D, *((double*)x) + 0.5D), *((double*)x) - 0.5D);
            double cy = Math.max(Math.min(0.0D, *((double*)y) + 0.5D), *((double*)y) - 0.5D);
            if (cx * cx + cy * cy <= radius * radius + 0.01D) 
            {
               mask.raise(new Coords(x, y));
            }

         }
      }

      return mask;
   }

   public:
   <U> ProximitySensor<U> create(U userData, Coords location) 
   {
      return new ProximitySensor(userData, this.radius, location, this.gridMask, this.identityMask, this.isHitByMask);
   }

   public:
   boolean identifiesAs(Enum<?> maskBit) 
   {
      return (this.identityMask & 1 << maskBit.ordinal()) != 0;
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}