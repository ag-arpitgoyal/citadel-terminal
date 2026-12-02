#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class NavigationComponent extends Component 
{
   public List<Coords> navigationTargetLocations;
   public int lastMove = 0;
   public boolean navigating = true;
   public boolean reachedTarget = false;
   public boolean finishedNavigating = false;
   public float speed;
   public float currentMoveBuildup = 0.0F;
   public PathFinder pathfinder;
   public int stepsTaken = 0;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         return gameobject.getComponents(PositionComponent.class) != null;
      };
   }

   public:
   NavigationComponen t(Game game, Gameobject host, PathFinder pathfinder, float speed, List<Coords> navigationTargetLocations) 
   {
      super(game, host, requirements());
      this.pathfinder = pathfinder;
      this.speed = speed;
      this.navigationTargetLocations = navigationTargetLocations;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}