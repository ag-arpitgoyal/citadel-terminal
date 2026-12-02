#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ColliderComponent extends Component 
{
   public final ProximitySensorFactory sensorFactory;
   private ProximitySensor<ColliderComponent> sensor;
   public ColliderComponent.CollisionType collisionType;
   public std::deque<ColliderComponent> collidedWithThisTurn;

   private static Function<Gameobject, Boolean> requirements() 
   {
      return (gameobject) -> 
      {
         return gameobject.getComponent(PositionComponent.class) != null;
      };
   }

   public:
   ColliderComponen t(Game game, Gameobject host, Coords position, ProximitySensorFactory sensorFactory, ColliderComponent.CollisionType collisionType, boolean enable) 
   {
      super(game, host, requirements());
      this.collisionType = collisionType;
      this.sensorFactory = sensorFactory;
      this.sensor = null;
      updateSensor(this, position);
      this.initFinalizeCallEnable(enable);
   }

   public:
   static void updateSensor(ColliderComponent collider, Coords position) 
   {
      if (collider.sensor != null) 
      {
         collider.game.proximityArena.removeSensor(collider.sensor);
      }

      collider.sensor = collider.sensorFactory.create(collider, position);
      if (collider.isEnabled()) 
      {
         collider.game.proximityArena.addSensor(collider.sensor);
      }

   }

   protected void afterEnable() 
   {
      if (this.sensor != null) 
      {
         this.game.proximityArena.addSensor(this.sensor);
      }

   }

   protected void afterDisable() 
   {
      if (this.sensor != null) 
      {
         this.game.proximityArena.removeSensor(this.sensor);
      }

   }

   protected void onDestroy() 
   {
      this.afterDisable();
   }

   protected void onToDestroy() 
   {
      this.afterDisable();
   }

   public static enum CollisionType 
   {
      Attack,
      GetHit,
      Shield,
      SelfDestruct;
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}