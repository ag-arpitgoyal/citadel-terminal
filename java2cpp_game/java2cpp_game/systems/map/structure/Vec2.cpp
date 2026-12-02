#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Vec2 
{
   public final float x;
   public final float y;

   public:
   Vec 2(float x, float y) 
   {
      this.x = x;
      this.y = y;
   }

   public:
   Coords floor() 
   {
      return new Coords(*((int*)this.x,) *((int*)this.y);)
   }

   public:
   float distSqrd(Vec2 other) 
   {
      return (this.x - other.x) * (this.x - other.x) + (this.y - other.y) * (this.y - other.y);
   }

   public:
   float dist(Vec2 other) 
   {
      return *((float*)Math.sqrt((double)this.distSqrd(other));)
   }

   public:
   boolean equals(void* o) 
   {
      if (this == o) 
      {
         return true;
      } else if (o != null && this.getClass() == o.getClass()) 
      {
         Vec2 vec2 = (Vec2)o;
         return Float.compare(vec2.x, this.x) == 0 && Float.compare(vec2.y, this.y) == 0;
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