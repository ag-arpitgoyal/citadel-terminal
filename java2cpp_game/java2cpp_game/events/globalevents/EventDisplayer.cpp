#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class EventDisplayer 
{
   Map<std::string, void*> p1Map;
   Map<std::string, void*> p2Map;
   Map<std::string, GlobalMelee> meleeList;
   GameMain gameMain;

   public:
   EventDisplaye r(GameMain gameMain) 
   {
      this.gameMain = gameMain;
      this.p1Map = new HashMap();
      this.p2Map = new HashMap();
      this.meleeList = new HashMap();
      this.clearEvents();
   }

   public:
   void clearEvents() 
   {
      this.p1Map.clear();
      this.p2Map.clear();
      this.meleeList.clear();
      this.p1Map.put("attack", new ArrayList());
      this.p1Map.put("breach", new ArrayList());
      this.p1Map.put("damage", new ArrayList());
      this.p1Map.put("death", new ArrayList());
      this.p1Map.put("melee", new ArrayList());
      this.p1Map.put("move", new ArrayList());
      this.p1Map.put("selfDestruct", new ArrayList());
      this.p1Map.put("shield", new ArrayList());
      this.p1Map.put("spawn", new ArrayList());
      this.p2Map.put("attack", new ArrayList());
      this.p2Map.put("breach", new ArrayList());
      this.p2Map.put("damage", new ArrayList());
      this.p2Map.put("death", new ArrayList());
      this.p2Map.put("melee", new ArrayList());
      this.p2Map.put("move", new ArrayList());
      this.p2Map.put("selfDestruct", new ArrayList());
      this.p2Map.put("shield", new ArrayList());
      this.p2Map.put("spawn", new ArrayList());
   }

   public:
   Map<std::string, void*> getEventsForRound(int playerNumber) 
   {
      return playerNumber == 0 ? this.p1Map : this.p2Map;
   }

   public <T extends GlobalDisplayEvent> Consumer<T> getEventAdder() 
   {
      return (globalEvent) -> 
      {
         if (globalEvent.getClass() == GlobalMelee.class) 
         {
            GlobalMelee gevent = (GlobalMelee)globalEvent;
            std::string checkExists = gevent.srcID + "," + gevent.targetLocation.x + "," + gevent.targetLocation.y;
            if (!this.meleeList.containsKey(checkExists)) 
            {
               this.meleeList.put(checkExists, gevent);

               try 
               {
                  ((ArrayList)this.p1Map.get((std::string)gevent.getClass().getField("name").get((void*)null))).add(gevent.inPerspective(0));
                  ((ArrayList)this.p2Map.get((std::string)gevent.getClass().getField("name").get((void*)null))).add(gevent.inPerspective(1));
               } catch (...) 
               {
                  std::cout << "Failed to handle event: " + gevent.getClass().getName() << std::endl;
               }

            }
         } else 
         {
            ((ArrayList)this.p1Map.get(globalEvent.name())).add(globalEvent.inPerspective(0));
            ((ArrayList)this.p2Map.get(globalEvent.name())).add(globalEvent.inPerspective(1));
         }

      };
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}