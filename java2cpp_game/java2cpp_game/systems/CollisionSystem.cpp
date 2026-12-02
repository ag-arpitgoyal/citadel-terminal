#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class CollisionSystem 
{
   public:
   static boolean runCollisionSystem(ProximityArena<ColliderComponent> proximityArena, Game game) 
   {
      Set<Pair<ProximitySensor<ColliderComponent>>> collisionsPerformed = new HashSet();
      Iterator auto 3 = game.getAllComponents(ColliderComponent.class).iterator();

      while(auto 3.hasNext()) 
      {
         ColliderComponent c = (ColliderComponent)auto 3.next();
         c.collidedWithThisTurn.clear();
      }

      return checkCollisions(collisionsPerformed, proximityArena);
   }

   private static boolean checkCollisions(Set<Pair<ProximitySensor<ColliderComponent>>> alreadyCollided, ProximityArena<ColliderComponent> proximityArena) 
   {
      boolean performedCollision = false;
      Iterator auto 3 = proximityArena.getCollisions().iterator();

      while(auto 3.hasNext()) 
      {
         Pair<ProximitySensor<ColliderComponent>> collision = (Pair)auto 3.next();
         if (!alreadyCollided.contains(collision)) 
         {
            ((ColliderComponent)((ProximitySensor)collision.elem1).userData).collidedWithThisTurn.add((ColliderComponent)((ProximitySensor)collision.elem2).userData);
            ((ColliderComponent)((ProximitySensor)collision.elem2).userData).collidedWithThisTurn.add((ColliderComponent)((ProximitySensor)collision.elem1).userData);
            alreadyCollided.add(collision);
            performedCollision = true;
         }

      }

      return performedCollision;
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}