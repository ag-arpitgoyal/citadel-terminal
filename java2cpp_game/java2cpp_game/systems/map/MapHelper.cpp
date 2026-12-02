#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class MapHelper 
{
   Game game;
   GameMain gameMain;

   public:
   MapHelpe r(Game game, GameMain gameMain) 
   {
      this.game = game;
      this.gameMain = gameMain;
   }

   public:
   float getMetalOnBoard[]() 
   {
      float totals[] = new float[2];
      Iterator auto 2 = this.game.map.allCoords().iterator();

      while(auto 2.hasNext()) 
      {
         Coords c = (Coords)auto 2.next();
         List<Gameobject> objects = this.game.map.getvoid*s(c);

         int auto 10001;
         float cost;
         for(Iterator auto 5 = objects.iterator(); auto 5.hasNext(); totals[auto 10001] += cost) 
         {
            Gameobject g = (Gameobject)auto 5.next();
            SpawnComponent sinfo = (SpawnComponent)g.getComponent(SpawnComponent.class);
            cost = sinfo.costMetal;
            auto 10001 = ((PlayerInfoComponent)g.getComponent(PlayerInfoComponent.class)).playerIndex;
         }

      }

      return totals;
   }

   public:
   Coords toPlayerPerspectiveMap(int x, int y, int playerID) 
   {
      int ret[] = new int[2];
      GameMain auto 10000 = this.gameMain;
      int bs = 28 - 1;
      if (playerID == this.gameMain.p1stats.playerID) 
      {
         ret[1] = bs - y;
         ret[0] = x;
      } else 
      {
         ret[1] = y;
         ret[0] = bs - x;
      }

      return new Coords(ret[0], ret[1]);
   }

   public:
   static int convertUserEncodePerspective[](int x, int y, int playerID) 
   {
      int ret[] = new int[2];
      int bs = 27;
      if (playerID == 0) 
      {
         ret[0] = x;
         ret[1] = y;
      } else 
      {
         ret[0] = bs - x;
         ret[1] = bs - y;
      }

      return ret;
   }

   public:
   static int convertUserEncodePerspective[](float x, float y, int playerID) 
   {
      return convertUserEncodePerspective(*((int*)x,) *((int*)y,) playerID);
   }

   public:
   std::string printMapPlayerAlwaysBottom(int playerNumber, SpawnUnitsSystem.UnitConfig typeDefinitions[]) 
   {
      std::string ret = "    ";
      int i = 0;

      while(true) 
      {
         GameMain auto 10001 = this.gameMain;
         if (i >= 28) 
         {
            ret = ret + "\n";
            i = 0;

            while(true) 
            {
               auto 10001 = this.gameMain;
               if (i >= 28) 
               {
                  ret = ret + "    ";
                  i = 0;

                  while(true) 
                  {
                     auto 10001 = this.gameMain;
                     if (i >= 28) 
                     {
                        ret = ret + "\n";
                        return ret;
                     }

                     ret = ret + " " + i;
                     if (i < 10) 
                     {
                        ret = ret + " ";
                     }

                     ++i;
                  }

               }

               auto 10001 = this.gameMain;
               ret = ret + " " + (28 - 1 - i) + " ";
               GameMain auto 10000 = this.gameMain;
               if (28 - 1 - i < 10) 
               {
                  ret = ret + " ";
               }

               int j = 0;

               while(true) 
               {
                  auto 10001 = this.gameMain;
                  if (j >= 28) 
                  {
                     auto 10001 = this.gameMain;
                     ret = ret + " " + (28 - 1 - i) + " ";
                     auto 10000 = this.gameMain;
                     if (28 - 1 - i < 10) 
                     {
                        ret = ret + " ";
                     }

                     ret = ret + "\n";
                     ++i;
                     break;
                  }

                  Coords xy = this.toPlayerPerspectiveMap(j, i, playerNumber);
                  std::string v = this.game.map.getShorthand(xy, typeDefinitions);
                  if (v.length() == 0) 
                  {
                     v = "[ ]";
                     if (!this.game.bounds.inArena(xy)) 
                     {
                        v = "[|]";
                     }

                  } else if (v.length() == 1) 
                  {
                     v = "[" + v + "]";
                  } else if (v.length() == 2) 
                  {
                     v = "." + v;
                  }

                  ret = ret + v;
                  ++j;
               }

            }
         }

         ret = ret + " " + i;
         if (i < 10) 
         {
            ret = ret + " ";
         }

         ++i;
      }

   }

   public:
   boolean isOnPlayerSideAndUnoccupiedLocation(Coords loc, int playerID) 
   {
      boolean playerSide = this.isOnPlayerSide(loc, playerID);
      if (!playerSide) 
      {
         return false;
      } else 
      {
         return !this.game.map.isTowerAt(loc);
      }

   }

   public:
   boolean isOnPlayerSideAndOccupied(Coords loc, int playerID) 
   {
      boolean playerSide = this.isOnPlayerSide(loc, playerID);
      return !playerSide ? false : this.game.map.isTowerAt(loc);
   }

   public:
   boolean isOnPlayerSide(Coords loc, int playerID) 
   {
      int ysize = this.game.map.ySize;
      if (playerID == this.gameMain.p1stats.playerID) 
      {
         if (loc.y >= ysize / 2) 
         {
            return false;
         }

      } else if (loc.y < ysize / 2) 
      {
         return false;
      }

      return true;
   }

   public:
   List<Coords> checkIfOnEdgeAndReturnOpposite(Coords location, int playerID) 
   {
      int i;
      Coords v;
      if (playerID == this.gameMain.p1stats.playerID) 
      {
         for(i = 0; i < this.gameMain.p1Edges.size(); ++i) 
         {
            v = (Coords)this.gameMain.p1Edges.get(i);
            if (v.equals(location)) 
            {
               if (i < this.gameMain.p1Edges.size() / 2) 
               {
                  return Arrays.asList(this.game.bounds.edgeLists[0]);
               }

               return Arrays.asList(this.game.bounds.edgeLists[1]);
            }

         }

         return null;
      } else 
      {
         for(i = 0; i < this.gameMain.p2Edges.size(); ++i) 
         {
            v = (Coords)this.gameMain.p2Edges.get(i);
            if (v.equals(location)) 
            {
               if (i < this.gameMain.p2Edges.size() / 2) 
               {
                  return Arrays.asList(this.game.bounds.edgeLists[3]);
               }

               return Arrays.asList(this.game.bounds.edgeLists[2]);
            }

         }

         return null;
      }

   }
};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}