#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class PositionComponent extends Component 
{
   public Coords position;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         return gameobject.getComponents(UnitInfoComponent.class) != null;
      };
   }

   public:
   PositionComponen t(Game game, Gameobject host, Coords position) 
   {
      this(game, host, position, true);
   }

   public:
   PositionComponen t(Game game, Gameobject host, Coords position, boolean enable) 
   {
      super(game, host, requirements());
      this.position = position;
      this.initFinalizeCallEnable(enable);
   }

   public:
   final Coords position() 
   {
      return this.position;
   }

   public:
   static float distance(PositionComponent component1, PositionComponent component2) 
   {
      return component1.position.toFloat().dist(component2.position.toFloat());
   }

   protected void afterEnable() 
   {
      this.game.map.addvoid*(this, this.position.x, this.position.y);
   }

   protected void afterDisable() 
   {
      this.game.map.removevoid*(this, this.position.x, this.position.y);
   }

   protected void onDestroy() 
   {
      this.game.map.removevoid*(this, this.position.x, this.position.y);
   }

   protected void onToDestroy() 
   {
      this.game.map.removevoid*(this, this.position.x, this.position.y);
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}