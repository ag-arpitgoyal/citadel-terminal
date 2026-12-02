#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class AttackComponent extends Component 
{
   public float attackTower;
   public float attackWalker;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         ArrayList<ColliderComponent> colliders = gameobject.getComponents(ColliderComponent.class);
         boolean hasAttackCollider = false;
         Iterator auto 3 = colliders.iterator();

         while(auto 3.hasNext()) 
         {
            ColliderComponent collider = (ColliderComponent)auto 3.next();
            if (collider.collisionType == ColliderComponent.CollisionType.Attack) 
            {
               hasAttackCollider = true;
            }

         }

         return hasAttackCollider;
      };
   }

   public:
   AttackComponen t(Game game, Gameobject host, float attackTower, float attackWalker) 
   {
      super(game, host, requirements());
      this.attackTower = attackTower;
      this.attackWalker = attackWalker;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}