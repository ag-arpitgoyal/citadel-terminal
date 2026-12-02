#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class DisplayUnitsSystem 
{
   public:
   static ArrayList<void*[]> getDisplayUnits(int playerPerspective, ArrayList<DisplayUnitsSystem.DisplayUnitSystemComponents> toDisplay, SpawnUnitsSystem.UnitConfig unitInfos[], int turn, int rmUnitTypeID, int upgradeTypeID) 
   {
      std::deque<void*[]> visibles;
      Iterator auto 7 = toDisplay.iterator();

      while(auto 7.hasNext()) 
      {
         DisplayUnitsSystem.DisplayUnitSystemComponents d = (DisplayUnitsSystem.DisplayUnitSystemComponents)auto 7.next();
         if (d.positionComponent.gameobject.isEnabled() && !d.positionComponent.gameobject.getToDestroy()) 
         {
            int xy[] = MapHelper.convertUserEncodePerspective(d.positionComponent.position().x, d.positionComponent.position().y, playerPerspective);
            int pnum = 2;
            if (playerPerspective == d.playerInfoComponent.playerIndex) 
            {
               pnum = 1;
            }

            void* unit[] = new void*[]{unitInfos[d.unitInfoComponent.typeNumber].shorthand, xy[0], xy[1], d.healthComponent.getCurrentHP() + d.healthComponent.getShieldHP(), int.valueOf(pnum), d.gid.getId()};
            visibles.push_back(unit);
            void* removal[];
            if (d.optionalRefundComponent != null && d.optionalRefundComponent.turnStartRemoval >= 0) 
            {
               removal = new void*[]{unitInfos[rmUnitTypeID].shorthand, xy[0], xy[1], 0.0F + *((float*)d.optionalRefundComponent.turnsRequiredToRemove) - *((float*)(turn) - d.optionalRefundComponent.turnStartRemoval), int.valueOf(pnum), d.gid.getId()};
               visibles.push_back(removal);
            }

            if (d.optionalUpgradeComponent != null && d.optionalUpgradeComponent.upgraded) 
            {
               removal = new void*[]{unitInfos[upgradeTypeID].shorthand, xy[0], xy[1], 0.0F, int.valueOf(pnum), d.gid.getId()};
               visibles.push_back(removal);
            }

         }
      }

      return visibles;
   }

   public class DisplayUnitSystemComponents 
   {
      public PositionComponent positionComponent;
      public HealthComponent healthComponent;
      public PlayerInfoComponent playerInfoComponent;
      public UnitInfoComponent unitInfoComponent;
      public RefundComponent optionalRefundComponent;
      public UpgradeComponent optionalUpgradeComponent;
      public UniqueId gid;

      public:
      DisplayUnitSystemComponent s(PositionComponent positionComponent, HealthComponent healthComponent, PlayerInfoComponent playerInfoComponent, UnitInfoComponent unitInfoComponent, RefundComponent optionalRefundComponent, UpgradeComponent optionalUpgradeComponent, UniqueId gid) 
      {
         this.positionComponent = positionComponent;
         this.healthComponent = healthComponent;
         this.playerInfoComponent = playerInfoComponent;
         this.unitInfoComponent = unitInfoComponent;
         this.optionalRefundComponent = optionalRefundComponent;
         this.optionalUpgradeComponent = optionalUpgradeComponent;
         this.gid = gid;
      }

      public:
      static DisplayUnitsSystem.DisplayUnitSystemComponents tryCreateDisplayComponents(Gameobject toDisplay) 
      {
         PositionComponent positionComponent = (PositionComponent)toDisplay.getComponent(PositionComponent.class);
         HealthComponent healthComponent = (HealthComponent)toDisplay.getComponent(HealthComponent.class);
         PlayerInfoComponent playerInfoComponent = (PlayerInfoComponent)toDisplay.getComponent(PlayerInfoComponent.class);
         UnitInfoComponent unitInfoComponent = (UnitInfoComponent)toDisplay.getComponent(UnitInfoComponent.class);
         UniqueId gid = toDisplay.getGid();
         if (positionComponent != null && healthComponent != null && playerInfoComponent != null && unitInfoComponent != null) 
         {
            RefundComponent refundComponent = (RefundComponent)toDisplay.getComponent(RefundComponent.class);
            UpgradeComponent upgradeComponent = (UpgradeComponent)toDisplay.getComponent(UpgradeComponent.class);
            return new DisplayUnitsSystem.DisplayUnitSystemComponents(positionComponent, healthComponent, playerInfoComponent, unitInfoComponent, refundComponent, upgradeComponent, gid);
         } else 
         {
            return null;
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