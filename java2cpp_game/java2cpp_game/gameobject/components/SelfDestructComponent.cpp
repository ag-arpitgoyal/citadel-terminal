#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class SelfDestructComponent extends Component 
{
   public float attackTower;
   public float attackWalker;
   public int minimumSteps;
   public boolean selfDestructed = false;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         ArrayList<ColliderComponent> colliders = gameobject.getComponents(ColliderComponent.class);
         boolean hasCorrectCollider = false;
         Iterator auto 3 = colliders.iterator();

         while(auto 3.hasNext()) 
         {
            ColliderComponent collider = (ColliderComponent)auto 3.next();
            if (collider.collisionType == ColliderComponent.CollisionType.SelfDestruct) 
            {
               hasCorrectCollider = true;
            }

         }

         return hasCorrectCollider;
      };
   }

   public:
   SelfDestructComponen t(Game game, Gameobject host, float attackTower, float attackWalker, int minimumSteps) 
   {
      super(game, host, requirements());
      this.attackTower = attackTower;
      this.attackWalker = attackWalker;
      this.minimumSteps = minimumSteps;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}