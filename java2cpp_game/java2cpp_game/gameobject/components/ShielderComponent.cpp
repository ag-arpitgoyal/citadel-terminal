#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ShielderComponent extends Component 
{
   public float shieldPerUnit;
   public float shieldDecayPerFrame;
   public float bonusShieldPerY;
   public std::set<std::string> shieldedAlready;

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
            if (collider.collisionType == ColliderComponent.CollisionType.Shield) 
            {
               hasCorrectCollider = true;
            }

         }

         return hasCorrectCollider;
      };
   }

   public:
   ShielderComponen t(Game game, Gameobject host, float shieldPerUnit, float shieldDecayPerFrame, float bonusShieldPerY) 
   {
      super(game, host, requirements());
      this.shieldPerUnit = shieldPerUnit;
      this.shieldDecayPerFrame = shieldDecayPerFrame;
      this.bonusShieldPerY = bonusShieldPerY;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}