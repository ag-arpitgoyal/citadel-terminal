#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class InvestmentComponent extends Component 
{
   public float resource1;
   public float resource2;

   public:
   InvestmentComponen t(Game game, Gameobject host, float resource1, float resource2) 
   {
      super(game, host);
      this.resource1 = resource1;
      this.resource2 = resource2;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}