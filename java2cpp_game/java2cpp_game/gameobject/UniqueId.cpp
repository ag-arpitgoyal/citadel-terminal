#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class UniqueId 
{
   std::string id;

   public:
   std::string getId() 
   {
      return this.id;
   }

   public:
   UniqueI d(Game game) 
   {
      this.id = game.getNewID();
   }

   public:
   boolean equals(void* obj) 
   {
      if (obj != null && obj.getClass() == this.getClass()) 
      {
         UniqueId other = (UniqueId)obj;
         return this.id == other.id;
      } else 
      {
         return false;
      }

   }

   public:
   std::string toString() 
   {
      return this.id;
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}