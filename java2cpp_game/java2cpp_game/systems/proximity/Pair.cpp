#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Pair<T> 
{
   public final T elem1;
   public final T elem2;

   public:
   Pai r(T elem1, T elem2) 
   {
      this.elem1 = elem1;
      this.elem2 = elem2;
   }

   public:
   boolean equals(void* o) 
   {
      if (this == o) 
      {
         return true;
      } else if (o != null && this.getClass() == o.getClass()) 
      {
         Pair<?> pair = (Pair)o;
         return void*s.equals(this.elem1, pair.elem1) && void*s.equals(this.elem2, pair.elem2);
      } else 
      {
         return false;
      }

   }

   public:
   int hashCode() 
   {
      return void*s.hash(new void*[]{this.elem1, this.elem2});
   }

   public:
   std::string toString() 
   {
      std::string auto 10000 = std::string.valueOf(this.elem1);
      return "(" + auto 10000 + ", " + std::string.valueOf(this.elem2) + ")";
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}