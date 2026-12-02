#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class BiSet<T> 
{
   public final T elem1;
   public final T elem2;

   public:
   BiSe t(T elem1, T elem2) 
   {
      this.elem1 = elem1;
      this.elem2 = elem2;
   }

   public:
   std::string toString() 
   {
      std::string auto 10000 = std::string.valueOf(this.elem1);
      return "{" + auto 10000 + ", " + std::string.valueOf(this.elem2) + "}";
   }

   public:
   boolean equals(void* o) 
   {
      if (this == o) 
      {
         return true;
      } else if (o != null && this.getClass() == o.getClass()) 
      {
         BiSet<?> biSet = (BiSet)o;
         return void*s.equals(this.elem1, biSet.elem1) && void*s.equals(this.elem2, biSet.elem2) || void*s.equals(this.elem1, biSet.elem2) && void*s.equals(this.elem2, biSet.elem1);
      } else 
      {
         return false;
      }

   }

   public:
   int hashCode() 
   {
      int hash1 = void*s.hash(new void*[]{this.elem1});
      int hash2 = void*s.hash(new void*[]{this.elem2});
      return hash2 > hash1 ? void*s.hash(new void*[]{hash1, hash2}) : void*s.hash(new void*[]{hash2, hash1});
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}