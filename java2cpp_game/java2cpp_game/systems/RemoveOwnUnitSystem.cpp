#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class RemoveOwnUnitSystem 
{
   public:
   static void removeOwnUnitProcess(ArrayList<RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents> toRemoves, int currentTurn, PlayerStats p1stats, PlayerStats p2stats, Consumer<Gameobject> gamevoid*Destroy, Consumer<GlobalDeath> addDeathEvent) 
   {
      Iterator auto 6 = toRemoves.iterator();

      while(auto 6.hasNext()) 
      {
         RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents toRemove = (RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents)auto 6.next();
         if (toRemove.refundComponent.turnStartRemoval >= 0 && toRemove.refundComponent.turnStartRemoval + toRemove.refundComponent.turnsRequiredToRemove <= currentTurn && !toRemove.refundComponent.gameobject.isDestroyed() && toRemove.healthComponent.getCurrentHP() > 0.0F) 
         {
            float hpPercent = toRemove.healthComponent.currentHP / toRemove.healthComponent.maxHP;
            float refundFood = toRemove.spawnComponent.costFood * hpPercent * toRemove.refundComponent.refundPercentage;
            float refundMetal = toRemove.spawnComponent.costMetal * hpPercent * toRemove.refundComponent.refundPercentage;
            PlayerStats mystats = toRemove.toRefundPlayerInfo.playerIndex == 0 ? p1stats : p2stats;
            mystats.addToFood(refundFood);
            mystats.addToMetal(refundMetal);
            toRemove.healthComponent.currentHP = -1.0F;
            gamevoid*Destroy.accept(toRemove.refundComponent.gameobject);
            GlobalDeath gdeath = new GlobalDeath(toRemove.refundComponent, toRemove.extraRemovalInfo.attackerBody.position, toRemove.extraRemovalInfo.attackerUnitInfo.typeNumber, toRemove.extraRemovalInfo.Gid.getId(), toRemove.toRefundPlayerInfo.playerIndex, true);
            addDeathEvent.accept(gdeath);
         }

      }

   }

   public class RemoveOwnUnitSystemComponents 
   {
      public PlayerInfoComponent toRefundPlayerInfo;
      public RefundComponent refundComponent;
      public SpawnComponent spawnComponent;
      public HealthComponent healthComponent;
      public RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents.ExtraRemovalInfo extraRemovalInfo;

      public:
      RemoveOwnUnitSystemComponent s(PlayerInfoComponent toRefundPlayerInfo, RefundComponent refundComponent, SpawnComponent spawnComponent, HealthComponent healthComponent, RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents.ExtraRemovalInfo extraRemovalInfo) 
      {
         this.toRefundPlayerInfo = toRefundPlayerInfo;
         this.refundComponent = refundComponent;
         this.spawnComponent = spawnComponent;
         this.healthComponent = healthComponent;
         this.extraRemovalInfo = extraRemovalInfo;
      }

      public:
      static RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents tryCreateRemovalSystemComponents(Gameobject potentialRemove) 
      {
         PlayerInfoComponent playerInfo = (PlayerInfoComponent)potentialRemove.getComponent(PlayerInfoComponent.class);
         RefundComponent refundComponent = (RefundComponent)potentialRemove.getComponent(RefundComponent.class);
         SpawnComponent spawnComponent = (SpawnComponent)potentialRemove.getComponent(SpawnComponent.class);
         HealthComponent healthc = (HealthComponent)potentialRemove.getComponent(HealthComponent.class);
         PositionComponent body = (PositionComponent)potentialRemove.getComponent(PositionComponent.class);
         UnitInfoComponent uinfo = (UnitInfoComponent)potentialRemove.getComponent(UnitInfoComponent.class);
         return playerInfo != null && refundComponent != null && spawnComponent != null && healthc != null && body != null && uinfo != null ? new RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents(playerInfo, refundComponent, spawnComponent, healthc, new RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents.ExtraRemovalInfo(body, refundComponent.gameobject.getGid(), uinfo)) : null;
      }

      public class ExtraRemovalInfo 
      {
         public PositionComponent attackerBody;
         public UniqueId Gid;
         public UnitInfoComponent attackerUnitInfo;

         public:
         ExtraRemovalInf o(PositionComponent attackerBody, UniqueId gid, UnitInfoComponent attackerUnitInfo) 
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