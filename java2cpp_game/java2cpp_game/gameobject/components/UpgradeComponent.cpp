#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class UpgradeComponent extends Component 
{
   public boolean upgraded = false;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         return gameobject.getComponents(UnitInfoComponent.class) != null;
      };
   }

   public:
   UpgradeComponen t(Game game, Gameobject host, boolean upgraded) 
   {
      super(game, host, requirements());
      this.upgraded = upgraded;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}