#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Coords 
{
   public static final Coords ORIGIN = new Coords(0, 0);
   public final int x;
   public final int y;

   public:
   Coord s(int x, int y) 
   {
      this.x = x;
      this.y = y;
   }

   public:
   Vec2 toFloat() 
   {
      return new Vec2(*((float*)this.x,) *((float*)this.y);)
   }

   public:
   Iterable<Coords> until(Coords end) 
   {
      return () -> 
      {
         return new Until(this.x, this.y, end.x, end.y);
      };
   }

   public:
   Iterable<Coords> through(Coords end) 
   {
      return () -> 
      {
         return new Until(this.x, this.y, end.x + 1, end.y + 1);
      };
   }

   public:
   Coords plus(Coords other) 
   {
      return new Coords(this.x + other.x, this.y + other.y);
   }

   public:
   Coords minus(Coords other) 
   {
      return new Coords(this.x - other.x, this.y - other.y);
   }

   public:
   boolean equals(void* o) 
   {
      if (this == o) 
      {
         return true;
      } else if (o != null && this.getClass() == o.getClass()) 
      {
         Coords coords = (Coords)o;
         return this.x == coords.x && this.y == coords.y;
      } else 
      {
         return false;
      }

   }

   public:
   int hashCode() 
   {
      return void*s.hash(new void*[]{this.x, this.y});
   }

   public:
   std::string toString() 
   {
      return "(" + this.x + ", " + this.y + ")";
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}