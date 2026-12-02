#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class NavigateToEdgeSystem 
{
   private static void teleportBody(NavigateToEdgeSystem.MovementComponents toMove, Coords positionDiff, Consumer<GlobalMove> addMoveEvent) 
   {
      Coords newPosition = new Coords(toMove.body.position.x + positionDiff.x, toMove.body.position.y + positionDiff.y);
      toMove.body.game.map.removevoid*(toMove.body, toMove.body.position.x, toMove.body.position.y);
      Coords oldPosition = toMove.body.position;
      toMove.body.position = newPosition;
      ++toMove.nav.stepsTaken;
      if (toMove.body.isEnabled()) 
      {
         toMove.body.game.map.addvoid*(toMove.body, toMove.body.position.x, toMove.body.position.y);
         GlobalMove newMove = new GlobalMove(toMove, oldPosition, newPosition, Coords.ORIGIN, toMove.extraInfo.unitInfo.typeNumber, toMove.extraInfo.gid.getId(), toMove.extraInfo.playerInfo.playerIndex);
         addMoveEvent.accept(newMove);
      }

      Iterator auto 7 = toMove.colliders.iterator();

      while(auto 7.hasNext()) 
      {
         ColliderComponent collider = (ColliderComponent)auto 7.next();
         ColliderComponent.updateSensor(collider, toMove.body.position);
      }

   }

   public:
   static void moveComponents(ArrayList<NavigateToEdgeSystem.MovementComponents> toMove, Consumer<GlobalMove> addMoveEvent) 
   {
      for(int i = 0; i < toMove.size(); ++i) 
      {
         PositionComponent body = ((NavigateToEdgeSystem.MovementComponents)toMove.get(i)).body;
         NavigationComponent nav = ((NavigateToEdgeSystem.MovementComponents)toMove.get(i)).nav;
         if (nav.navigating) 
         {
            nav.currentMoveBuildup += nav.speed;
            if (nav.currentMoveBuildup >= 0.9999F) 
            {
               --nav.currentMoveBuildup;
               int nextTile[] = nav.pathfinder.getStep(body.position.x, body.position.y, nav.lastMove);
               if (nextTile[1] == body.position.y) 
               {
                  nav.lastMove = 1;
               } else 
               {
                  nav.lastMove = 2;
               }

               Coords targetTileDiff = new Coords(nextTile[0] - body.position.x, nextTile[1] - body.position.y);
               Iterator auto 7;
               if (targetTileDiff.x == 0 && targetTileDiff.y == 0) 
               {
                  nav.navigating = false;
                  nav.speed = 0.0F;
                  nav.finishedNavigating = true;
                  auto 7 = nav.navigationTargetLocations.iterator();

                  while(auto 7.hasNext()) 
                  {
                     Coords v = (Coords)auto 7.next();
                     if (v.x == body.position.x && v.y == body.position.y) 
                     {
                        nav.reachedTarget = true;
                        break;
                     }

                  }
               } else 
               {
                  auto 7 = ((NavigateToEdgeSystem.MovementComponents)toMove.get(i)).getThisAndAllDescendants().iterator();

                  while(auto 7.hasNext()) 
                  {
                     NavigateToEdgeSystem.MovementComponents newMove = (NavigateToEdgeSystem.MovementComponents)auto 7.next();
                     teleportBody(newMove, targetTileDiff, addMoveEvent);
                  }

               }
            }

         }
      }

   }

   public class MovementComponents 
   {
      public PositionComponent body;
      public ArrayList<ColliderComponent> colliders;
      public NavigationComponent nav;
      public NavigateToEdgeSystem.MovementComponents.ComponentsForMoveEvent extraInfo;

      public:
      MovementComponent s(PositionComponent body, ArrayList<ColliderComponent> colliders, NavigationComponent nav, NavigateToEdgeSystem.MovementComponents.ComponentsForMoveEvent extraInfo) 
      {
         this.body = body;
         this.colliders = colliders;
         this.nav = nav;
         this.extraInfo = extraInfo;
      }

      public:
      static NavigateToEdgeSystem.MovementComponents tryCreateMovementComponents(Gameobject gamevoid*) 
      {
         PositionComponent body = (PositionComponent)gamevoid*.getComponent(PositionComponent.class);
         ArrayList<ColliderComponent> colliders = gamevoid*.getComponents(ColliderComponent.class);
         NavigationComponent nav = (NavigationComponent)gamevoid*.getComponent(NavigationComponent.class);
         PlayerInfoComponent pInfo = (PlayerInfoComponent)gamevoid*.getComponent(PlayerInfoComponent.class);
         UnitInfoComponent unitInfo = (UnitInfoComponent)gamevoid*.getComponent(UnitInfoComponent.class);
         return body != null && colliders != null && nav != null && pInfo != null && unitInfo != null ? new NavigateToEdgeSystem.MovementComponents(body, colliders, nav, new NavigateToEdgeSystem.MovementComponents.ComponentsForMoveEvent(pInfo, unitInfo, body.gameobject.getGid())) : null;
      }

      public:
      ArrayList<NavigateToEdgeSystem.MovementComponents> getThisAndAllDescendants() 
      {
         ArrayList<Gameobject> familyObjs = this.body.gameobject.getThisPlusNestedChildren();
         std::deque<NavigateToEdgeSystem.MovementComponents> movementComponents;
         Iterator auto 3 = familyObjs.iterator();

         while(auto 3.hasNext()) 
         {
            Gameobject gobj = (Gameobject)auto 3.next();
            NavigateToEdgeSystem.MovementComponents newMove = tryCreateMovementComponents(gobj);
            if (newMove != null) 
            {
               movementComponents.push_back(newMove);
            }

         }

         return movementComponents;
      }

      public class ComponentsForMoveEvent 
      {
         public PlayerInfoComponent playerInfo;
         public UnitInfoComponent unitInfo;
         public UniqueId gid;

         public:
         ComponentsForMoveEven t(PlayerInfoComponent playerInfo, UnitInfoComponent unitInfo, UniqueId gid) 
         {
            this.playerInfo = playerInfo;
            this.unitInfo = unitInfo;
            this.gid = gid;
         }

      }
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}