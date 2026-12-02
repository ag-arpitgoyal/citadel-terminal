#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ProximityUtil 
{
   private ProximityUtil() 
   {
   }

   public static <T> void combine(Iterable<T> iterable, BiConsumer<T, T> consumer) 
   {
      int aInt = 0;

      for(Iterator aIter = iterable.iterator(); aIter.hasNext(); ++aInt) 
      {
         T aElem = aIter.next();
         Iterator<T> bIter = iterable.iterator();

         for(int bInt = 0; bInt < aInt; ++bInt) 
         {
            T bElem = bIter.next();
            consumer.accept(aElem, bElem);
         }

      }

   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}