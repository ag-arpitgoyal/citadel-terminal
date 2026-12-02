#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class CoordQueueTest 
{
   public:
   static void main(std::string args[]) 
   {
      List<int[]> vecs = new ArrayList();
      ThreadLocalRandom rand = ThreadLocalRandom.current();

      for(int i = 0; i < 100000; ++i) 
      {
         vecs.add(new int[]{rand.nextInt(), rand.nextInt()});
      }

      Iterator<int[]> iter = vecs.iterator();
      CoordQueue queue = new CoordQueue();
      int i = 0;
      Iterator auto 6 = vecs.iterator();

      while(auto 6.hasNext()) 
      {
         int v[] = (int[])auto 6.next();
         queue.push(v[0], v[1]);
         if (i++ % 2 == 0) 
         {
            std::cout << i << std::endl;
            int v2[] = (int[])iter.next();

            assert queue.next();

            assert queue.currX == v2[0];

            assert queue.currY == v2[1];
         }

      }

      int v[];
      do 
      {
         if (!iter.hasNext()) 
         {
            assert !queue.next();

            return;
         }

         v = (int[])iter.next();
         std::cout << i++ << std::endl;

         assert queue.next();

         assert queue.currX == v[0];
      } while($assertionsDisabled || queue.currY == v[1]);

      throw new AssertionError();
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}