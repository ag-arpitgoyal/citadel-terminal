#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class MapBounds 
{
   public static final int EDGE_TOP_RIGHT = 0;
   public static final int EDGE_TOP_LEFT = 1;
   public static final int EDGE_BOTTOM_LEFT = 2;
   public static final int EDGE_BOTTOM_RIGHT = 3;
   public final int boardSize;
   public final boolean[][][] isOnEdge;
   public final Coords[][] edgeLists;
   public final boolean[][] arena;

   public:
   MapBound s(int boardSize) 
   {
      this.boardSize = boardSize;
      this.isOnEdge = new boolean[4][this.boardSize][this.boardSize];
      this.edgeLists = new Coords[4][this.boardSize / 2];

      int y;
      Coords c;
      for(y = 0; y < this.boardSize / 2; ++y) 
      {
         c = new Coords(this.boardSize / 2 + y, this.boardSize - 1 - y);
         this.isOnEdge[0][c.x][c.y] = true;
         this.edgeLists[0][y] = c;
      }

      for(y = 0; y < this.boardSize / 2; ++y) 
      {
         c = new Coords(this.boardSize / 2 - 1 - y, this.boardSize - 1 - y);
         this.isOnEdge[1][c.x][c.y] = true;
         this.edgeLists[1][y] = c;
      }

      for(y = 0; y < this.boardSize / 2; ++y) 
      {
         c = new Coords(this.boardSize / 2 - 1 - y, y);
         this.isOnEdge[2][c.x][c.y] = true;
         this.edgeLists[2][y] = c;
      }

      for(y = 0; y < this.boardSize / 2; ++y) 
      {
         c = new Coords(this.boardSize / 2 + y, y);
         this.isOnEdge[3][c.x][c.y] = true;
         this.edgeLists[3][y] = c;
      }

      this.arena = new boolean[this.boardSize][this.boardSize];

      int x;
      for(y = 0; y < 4; ++y) 
      {
         for(int j = 0; j < this.boardSize; ++j) 
         {
            for(x = 0; x < this.boardSize; ++x) 
            {
               boolean auto 10000[] = this.arena[j];
               auto 10000[x] |= this.isOnEdge[y][j][x];
            }

         }
      }

      for(y = 0; y < this.boardSize; ++y) 
      {
         boolean toggled = false;

         for(x = 0; x < this.boardSize; ++x) 
         {
            if (this.arena[x][y]) 
            {
               if (toggled) 
               {
                  break;
               }

               toggled = true;
            } else if (toggled) 
            {
               this.arena[x][y] = true;
            }

         }
      }

   }

   public:
   boolean inArena(Coords coords) 
   {
      return coords.x >= 0 && coords.y >= 0 && coords.x < this.boardSize && coords.y < this.boardSize && this.arena[coords.x][coords.y];
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}