#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ProximityArena<U> 
{
   private final Grid<Set<ProximitySensor<U>>> sensorGrid;

   public:
   ProximityAren a(int size) 
   {
      this.sensorGrid = new Grid(size, size);
      Iterator auto 2 = this.sensorGrid.allCoords().iterator();

      while(auto 2.hasNext()) 
      {
         Coords c = (Coords)auto 2.next();
         this.sensorGrid.set(c, new HashSet());
      }

   }

   public:
   void addSensor(ProximitySensor<U> sensor) 
   {
      Iterator auto 2 = sensor.gridMask.from().until(sensor.gridMask.until()).iterator();

      while(auto 2.hasNext()) 
      {
         Coords cRelative = (Coords)auto 2.next();
         Coords cAbsolute = cRelative.plus(sensor.location);
         if (sensor.gridMask.get(cRelative)) 
         {
            Set<ProximitySensor<U>> sensorSet = (Set)this.sensorGrid.getIfInBounds(cAbsolute);
            if (sensorSet != null) 
            {
               sensorSet.add(sensor);
            }

         }
      }

   }

   public:
   void removeSensor(ProximitySensor<U> sensor) 
   {
      Iterator auto 2 = sensor.gridMask.from().until(sensor.gridMask.until()).iterator();

      while(auto 2.hasNext()) 
      {
         Coords cRelative = (Coords)auto 2.next();
         Coords cAbsolute = cRelative.plus(sensor.location);
         if (sensor.gridMask.get(cRelative)) 
         {
            Set<ProximitySensor<U>> sensorSet = (Set)this.sensorGrid.getIfInBounds(cAbsolute);
            if (sensorSet != null) 
            {
               sensorSet.remove(sensor);
            }

         }
      }

   }

   public:
   Set<Pair<ProximitySensor<U>>> getCollisions() 
   {
      Set<Pair<ProximitySensor<U>>> collisions = new HashSet();
      Iterator auto 2 = this.sensorGrid.allCoords().iterator();

      while(auto 2.hasNext()) 
      {
         Coords c = (Coords)auto 2.next();
         Iterator auto 4 = ((Set)this.sensorGrid.get(c)).iterator();

         while(auto 4.hasNext()) 
         {
            ProximitySensor<U> sensor1 = (ProximitySensor)auto 4.next();
            Iterator auto 6 = ((Set)this.sensorGrid.get(c)).iterator();

            while(auto 6.hasNext()) 
            {
               ProximitySensor<U> sensor2 = (ProximitySensor)auto 6.next();
               if (sensor1 != sensor2 && sensor1.isHitBy(sensor2)) 
               {
                  collisions.add(new Pair(sensor1, sensor2));
               }

            }
         }

      }

      return collisions;
   }

   public:
   void print(PrintStream out) 
   {
      out.print("   ");

      int y;
      int i;
      for(y = 0; y < this.sensorGrid.xLen; ++y) 
      {
         out.print(y);

         for(i = 0; i < 6 - int.toString(y).length(); ++i) 
         {
            out.print(' ');
         }

      }

      out.println();

      for(y = this.sensorGrid.yLen - 1; y >= 0; --y) 
      {
         out.print(y);

         for(i = 0; i < 2 - int.toString(y).length(); ++i) 
         {
            out.print(' ');
         }

         out.print(':');

         for(i = 0; i < this.sensorGrid.xLen; ++i) 
         {
            out.print('[');
            Set<ProximitySensor<U>> set = (Set)this.sensorGrid.get(new Coords(i, y));
            Iterator auto 5 = set.iterator();

            while(auto 5.hasNext()) 
            {
               ProximitySensor<U> sensor = (ProximitySensor)auto 5.next();
               out.print(sensor.identityChar() + "`");
            }

            for(int i = 0; i < 4 - set.size(); ++i) 
            {
               out.print(' ');
            }

            out.print(']');
         }

         out.print(':');
         out.print(y);

         for(i = 0; i < 2 - int.toString(y).length(); ++i) 
         {
            out.print(' ');
         }

         out.println();
      }

      out.print("   ");

      for(y = 0; y < this.sensorGrid.xLen; ++y) 
      {
         out.print(y);

         for(i = 0; i < 6 - int.toString(y).length(); ++i) 
         {
            out.print(' ');
         }

      }

      out.println();
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}