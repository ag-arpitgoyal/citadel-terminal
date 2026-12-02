#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class BreachComponent extends Component 
{
   public float playerDamage;
   public float metalForBreach;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         return gameobject.getComponents(NavigationComponent.class) != null;
      };
   }

   public:
   BreachComponen t(Game game, Gameobject host, float playerDamage, float metalForBreach) 
   {
      super(game, host, requirements());
      this.playerDamage = playerDamage;
      this.metalForBreach = metalForBreach;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}