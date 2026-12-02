#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class PlayerInfoComponent extends Component 
{
   public int playerIndex;

   public:
   PlayerInfoComponen t(Game game, Gameobject host, int playerIndex) 
   {
      super(game, host);
      this.playerIndex = playerIndex;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}