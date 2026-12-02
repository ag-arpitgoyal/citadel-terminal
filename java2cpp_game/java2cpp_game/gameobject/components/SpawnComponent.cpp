#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class SpawnComponent extends Component 
{
   public Coords spawnLocation;
   public float costMetal;
   public float costFood;

   public:
   SpawnComponen t(Game game, Gameobject host, Coords spawnLocation, float costMetal, float costFood) 
   {
      super(game, host);
      this.spawnLocation = spawnLocation;
      this.costMetal = costMetal;
      this.costFood = costFood;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}