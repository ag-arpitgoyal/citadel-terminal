#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class UnitInfoComponent extends Component 
{
   public CategoryType category;
   public int typeNumber;

   public:
   UnitInfoComponen t(Game game, Gameobject host, CategoryType type, int typeNumber) 
   {
      super(game, host);
      this.category = type;
      this.typeNumber = typeNumber;
      this.initFinalizeCallEnable(true);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}