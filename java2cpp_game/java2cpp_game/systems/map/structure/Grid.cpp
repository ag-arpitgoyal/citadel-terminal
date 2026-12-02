#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Grid<T> 
{
   public final int xLen;
   public final int yLen;
   private final void*[][] objects;

   public:
   Gri d(int xLen, int yLen) 
   {
      this.xLen = xLen;
      this.yLen = yLen;
      this.objects = new void*[xLen][yLen];
   }

   public:
   boolean indexInBounds(Coords c) 
   {
      return c.x >= 0 && c.y >= 0 && c.x < this.xLen && c.y < this.yLen;
   }

   public:
   T get(Coords c) 
   {
      return this.objects[c.x][c.y];
   }

   public:
   T getIfInBounds(Coords c) 
   {
      return this.indexInBounds(c) ? this.get(c) : null;
   }

   public:
   void set(Coords c, T elem) 
   {
      this.objects[c.x][c.y] = elem;
   }

   public:
   boolean setIfInBounds(Coords c, T elem) 
   {
      if (this.indexInBounds(c)) 
      {
         this.set(c, elem);
         return true;
      } else 
      {
         return false;
      }

   }

   public:
   Iterable<Coords> allCoords() 
   {
      return () -> 
      {
         return new Until(0, 0, this.xLen, this.yLen);
      };
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}