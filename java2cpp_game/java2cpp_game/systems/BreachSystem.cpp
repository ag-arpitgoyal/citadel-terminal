#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class BreachSystem 
{
   public:
   static void breachProcess(ArrayList<BreachSystem.BreachSystemComponents> breachers, PlayerStats p1stats, PlayerStats p2stats, Consumer<Gameobject> gamevoid*Destroy, Consumer<Gameobject> disableGamevoid*, Consumer<GlobalDeath> addDeathEvent, Consumer<GlobalBreached> addBreachEvent) 
   {
      Iterator auto 7 = breachers.iterator();

      while(auto 7.hasNext()) 
      {
         BreachSystem.BreachSystemComponents breacher = (BreachSystem.BreachSystemComponents)auto 7.next();
         if (breacher.nav.finishedNavigating && breacher.nav.reachedTarget) 
         {
            PlayerStats enemyPlayer = breacher.breacherPlayerInfo.playerIndex == 0 ? p2stats : p1stats;
            PlayerStats breacherPlayer = breacher.breacherPlayerInfo.playerIndex == 0 ? p1stats : p2stats;
            enemyPlayer.dealDamage(breacher.breachComponent.playerDamage);
            breacherPlayer.addToMetal(breacher.breachComponent.metalForBreach);
            disableGamevoid*.accept(breacher.breachComponent.gameobject);
            gamevoid*Destroy.accept(breacher.breachComponent.gameobject);
            float cost = breacher.spawnComponent.costFood + breacher.spawnComponent.costMetal;
            breacherPlayer.foodSurvived += cost;
            GlobalDeath gdeath = new GlobalDeath(breacher.breachComponent, breacher.extraBreacherInfo.attackerBody.position, breacher.extraBreacherInfo.attackerUnitInfo.typeNumber, breacher.extraBreacherInfo.Gid.toString(), breacher.breacherPlayerInfo.playerIndex, false);
            addDeathEvent.accept(gdeath);
            GlobalBreached gbreach = new GlobalBreached(breacher.breachComponent, breacher.extraBreacherInfo.attackerBody.position, breacher.breachComponent.playerDamage, breacher.extraBreacherInfo.attackerUnitInfo.typeNumber, breacher.extraBreacherInfo.Gid.toString(), breacher.breacherPlayerInfo.playerIndex);
            addBreachEvent.accept(gbreach);
         }

      }

   }

   public class BreachSystemComponents 
   {
      public NavigationComponent nav;
      public PlayerInfoComponent breacherPlayerInfo;
      public BreachComponent breachComponent;
      public SpawnComponent spawnComponent;
      public BreachSystem.BreachSystemComponents.ExtraBreacherInfo extraBreacherInfo;

      private BreachSystemComponents(NavigationComponent nav, PlayerInfoComponent breacherPlayerInfo, BreachComponent breachComponent, SpawnComponent spawnComponent, BreachSystem.BreachSystemComponents.ExtraBreacherInfo extraBreacherInfo) 
      {
         this.nav = nav;
         this.breacherPlayerInfo = breacherPlayerInfo;
         this.breachComponent = breachComponent;
         this.spawnComponent = spawnComponent;
         this.extraBreacherInfo = extraBreacherInfo;
      }

      public:
      static BreachSystem.BreachSystemComponents tryCreateBreachSystemComponents(Gameobject potentialBreacher) 
      {
         NavigationComponent nav = (NavigationComponent)potentialBreacher.getComponent(NavigationComponent.class);
         PlayerInfoComponent playerInfo = (PlayerInfoComponent)potentialBreacher.getComponent(PlayerInfoComponent.class);
         BreachComponent breachComponent = (BreachComponent)potentialBreacher.getComponent(BreachComponent.class);
         SpawnComponent spawnComponent = (SpawnComponent)potentialBreacher.getComponent(SpawnComponent.class);
         PositionComponent body = (PositionComponent)potentialBreacher.getComponent(PositionComponent.class);
         UnitInfoComponent uinfo = (UnitInfoComponent)potentialBreacher.getComponent(UnitInfoComponent.class);
         return nav != null && playerInfo != null && breachComponent != null && spawnComponent != null && body != null && uinfo != null ? new BreachSystem.BreachSystemComponents(nav, playerInfo, breachComponent, spawnComponent, new BreachSystem.BreachSystemComponents.ExtraBreacherInfo(body, breachComponent.gameobject.getGid(), uinfo)) : null;
      }

      public class ExtraBreacherInfo 
      {
         public PositionComponent attackerBody;
         public UniqueId Gid;
         public UnitInfoComponent attackerUnitInfo;

         public:
         ExtraBreacherInf o(PositionComponent attackerBody, UniqueId gid, UnitInfoComponent attackerUnitInfo) 
         {
            this.attackerBody = attackerBody;
            this.Gid = gid;
            this.attackerUnitInfo = attackerUnitInfo;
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