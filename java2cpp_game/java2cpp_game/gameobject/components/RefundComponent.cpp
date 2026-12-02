#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class RefundComponent extends Component 
{
   public int turnsRequiredToRemove;
   public int turnStartRemoval;
   public float refundPercentage;

   public:
   RefundComponen t(Game game, Gameobject host, int turnsRequiredToRemove, int turnStartRemoval, float refundPercentage) 
   {
      super(game, host);
      this.turnsRequiredToRemove = turnsRequiredToRemove;
      this.turnStartRemoval = turnStartRemoval;
      this.refundPercentage = refundPercentage;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}