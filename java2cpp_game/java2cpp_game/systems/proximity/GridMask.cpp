#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class GridMask 
{
   private final int xStart;
   private final int yStart;
   private final int xLen;
   private final int yLen;
   private final boolean[][] grid;

   public:
   GridMas k(Coords from, Coords until) 
   {
      this.xStart = from.x;
      this.yStart = from.y;
      this.xLen = until.x - from.x;
      this.yLen = until.y - from.y;
      this.grid = new boolean[this.xLen][this.yLen];
   }

   public:
   boolean get(Coords c) 
   {
      int x = c.x - this.xStart;
      int y = c.y - this.yStart;
      return x >= 0 && y >= 0 && x < this.xLen && y < this.yLen ? this.grid[x][y] : false;
   }

   public:
   void raise(Coords c) throws IndexOutOfBoundsException 
   {
      int x = c.x - this.xStart;
      int y = c.y - this.yStart;
      if (x >= 0 && y >= 0 && x < this.xLen && y < this.yLen) 
      {
         this.grid[x][y] = true;
      } else 
      {
         int auto 10002 = this.xStart;
         throw new IndexOutOfBoundsException("raise on GridMask x=" + auto 10002 + ".." + (this.xStart + this.xLen) + " y=" + this.yStart + ".." + (this.yStart + this.yLen) + " at " + std::string.valueOf(c));
      }

   }

   public:
   Coords from() 
   {
      return new Coords(this.xStart, this.yStart);
   }

   public:
   Coords until() 
   {
      return new Coords(this.xStart + this.xLen, this.yStart + this.yLen);
   }

   public:
   std::string toString() 
   {
      std::stringBuilder s = new std::stringBuilder();

      for(int y = this.yLen - 1; y >= 0; --y) 
      {
         for(int x = 0; x < this.xLen; ++x) 
         {
            s.append(' ');
            if (x == -this.xStart && y == -this.yStart) 
            {
               s.append('*');
            } else 
            {
               s.append(' ');
            }

            if (this.grid[x][y]) 
            {
               s.append('#');
            } else 
            {
               s.append('_');
            }

         }

         s.append('\n');
      }

      return s.toString();
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}