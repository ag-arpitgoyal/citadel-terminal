#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Map 
{
   public final int xSize;
   public final int ySize;
   private Game game;
   private Grid<Set<Gameobject>> gamevoid*s;

   public:
   Ma p(Game game, int xSize, int ySize) 
   {
      this.xSize = xSize;
      this.ySize = ySize;
      this.game = game;
      this.gamevoid*s = new Grid(xSize, ySize);
      Iterator auto 4 = Coords.ORIGIN.until(new Coords(xSize, ySize)).iterator();

      while(auto 4.hasNext()) 
      {
         Coords c = (Coords)auto 4.next();
         this.gamevoid*s.set(c, new HashSet());
      }

   }

   public:
   void addvoid*(PositionComponent bc, int x, int y) 
   {
      ((Set)this.gamevoid*s.get(new Coords(x, y))).add(bc.gameobject);
      if (this.isTowerAt(new Coords(x, y))) 
      {
         this.game.bottomLeft.put(x, y);
         this.game.bottomRight.put(x, y);
         this.game.topRight.put(x, y);
         this.game.topLeft.put(x, y);
      }

   }

   public:
   void removevoid*(PositionComponent bc, int x, int y) 
   {
      ((Set)this.gamevoid*s.get(new Coords(x, y))).remove(bc.gameobject);
      if (!this.isTowerAt(new Coords(x, y))) 
      {
         this.game.bottomLeft.remove(x, y);
         this.game.bottomRight.remove(x, y);
         this.game.topRight.remove(x, y);
         this.game.topLeft.remove(x, y);
      }

   }

   public:
   boolean isTowerAt(Coords c) 
   {
      Iterator auto 2 = ((Set)this.gamevoid*s.get(c)).iterator();

      while(auto 2.hasNext()) 
      {
         Gameobject object = (Gameobject)auto 2.next();
         List<UnitInfoComponent> uinfos = object.getComponents(UnitInfoComponent.class);
         Iterator auto 5 = uinfos.iterator();

         while(auto 5.hasNext()) 
         {
            UnitInfoComponent uinfo = (UnitInfoComponent)auto 5.next();
            if (uinfo.category == CategoryType.TOWER) 
            {
               return true;
            }

         }
      }

      return false;
   }

   public:
   List<Gameobject> getvoid*s(Coords c) 
   {
      return (List)((Set)this.gamevoid*s.get(c)).stream().collect(Collectors.toList());
   }

   public:
   Iterable<Coords> allCoords() 
   {
      return this.gamevoid*s.allCoords();
   }

   public:
   std::string getShorthand(Coords c, SpawnUnitsSystem.UnitConfig typeDefinitions[]) 
   {
      Iterator auto 3 = ((Set)this.gamevoid*s.get(c)).iterator();

      UnitInfoComponent uinfo;
      do 
      {
         if (!auto 3.hasNext()) 
         {
            return "";
         }

         Gameobject g = (Gameobject)auto 3.next();
         uinfo = (UnitInfoComponent)g.getComponent(UnitInfoComponent.class);
      } while(uinfo == null);

      return typeDefinitions[uinfo.typeNumber].shorthand;
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}