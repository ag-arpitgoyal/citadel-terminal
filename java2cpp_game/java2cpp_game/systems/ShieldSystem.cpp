#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ShieldSystem 
{
   public:
   static void processShieldDecay(ArrayList<HealthComponent> toDecay) 
   {
      Iterator auto 1 = toDecay.iterator();

      while(auto 1.hasNext()) 
      {
         HealthComponent hc = (HealthComponent)auto 1.next();

         for(int i = 0; i < hc.shieldHPs.size(); ++i) 
         {
            ((HealthComponent.Shield)hc.shieldHPs.get(i)).shieldHP += ((HealthComponent.Shield)hc.shieldHPs.get(i)).shieldDecayPerFrame;
            if (((HealthComponent.Shield)hc.shieldHPs.get(i)).shieldHP < 0.0F) 
            {
               ((HealthComponent.Shield)hc.shieldHPs.get(i)).shieldHP = 0.0F;
            }

         }
      }

   }

   public:
   static void processShieldGiveSystem(ArrayList<ShieldSystem.ShieldSystemComponents> shielders, Consumer<GlobalShield> addShieldEvent) 
   {
      Iterator auto 2 = shielders.iterator();

      while(true) 
      {
         ShieldSystem.ShieldSystemComponents shielder;
         do 
         {
            if (!auto 2.hasNext()) 
            {
               return;
            }

            shielder = (ShieldSystem.ShieldSystemComponents)auto 2.next();
         } while(!(shielder.shielderComponent.shieldPerUnit > 0.0F));

         float diffFromMid = *((float*)Math.abs(13.5D) - *((double*)shielder.shielderPosition.position.y)) - 0.5F;
         float shieldAmount = shielder.shielderComponent.shieldPerUnit + (13.0F - diffFromMid) * shielder.shielderComponent.bonusShieldPerY;
         Iterator auto 6 = shielder.shieldCollider.collidedWithThisTurn.iterator();

         while(auto 6.hasNext()) 
         {
            ColliderComponent target = (ColliderComponent)auto 6.next();
            if (!shielder.shielderComponent.shieldedAlready.contains(target.gameobject.getGid().getId())) 
            {
               shielder.shielderComponent.shieldedAlready.add(target.gameobject.getGid().getId());
               ShieldSystem.ShieldTargetInfo shieldTargetInfo = new ShieldSystem.ShieldTargetInfo((HealthComponent)target.gameobject.getComponent(HealthComponent.class), target.gameobject.getGid(), new ShieldSystem.ShieldTargetInfo.ShieldTargetExtraInfo((PositionComponent)target.gameobject.getComponent(PositionComponent.class)));
               HealthComponent.AddNewShield(shieldTargetInfo.targetHealth, shieldAmount, shielder.shielderComponent.shieldDecayPerFrame);
               GlobalShield globalShield = new GlobalShield(shielder.shielderComponent, shielder.shielderPosition.position, shieldTargetInfo.extraInfo.targetPosition.position, shieldAmount, shielder.extraInfo.shielderUnitInfo.typeNumber, shielder.extraInfo.shielderGid.getId(), shieldTargetInfo.targetGid.getId(), shielder.extraInfo.shielderPlayerInfo.playerIndex);
               addShieldEvent.accept(globalShield);
            }

         }
      }

   }

   public class ShieldSystemComponents 
   {
      public ColliderComponent shieldCollider;
      public ShielderComponent shielderComponent;
      public PositionComponent shielderPosition;
      public ShieldSystem.ShieldSystemComponents.ShieldExtraInfo extraInfo;

      private ShieldSystemComponents(PositionComponent shielderPosition, ColliderComponent shieldCollider, ShielderComponent shielderComponent, ShieldSystem.ShieldSystemComponents.ShieldExtraInfo extraInfo) 
      {
         this.shielderPosition = shielderPosition;
         this.shieldCollider = shieldCollider;
         this.shielderComponent = shielderComponent;
         this.extraInfo = extraInfo;
      }

      public:
      static ShieldSystem.ShieldSystemComponents tryCreateShieldSystemComponents(Gameobject shielder) 
      {
         PositionComponent shielderPosition = (PositionComponent)shielder.getComponent(PositionComponent.class);
         UnitInfoComponent shielderUnitInfo = (UnitInfoComponent)shielder.getComponent(UnitInfoComponent.class);
         PlayerInfoComponent shielderPlayerInfo = (PlayerInfoComponent)shielder.getComponent(PlayerInfoComponent.class);
         ShielderComponent shielderComponent = (ShielderComponent)shielder.getComponent(ShielderComponent.class);
         UniqueId shielderGid = shielder.getGid();
         if (shielderPosition != null && shielderUnitInfo != null && shielderPlayerInfo != null && shielderComponent != null) 
         {
            Iterator auto 6 = shielder.getComponents(ColliderComponent.class).iterator();

            ColliderComponent coll;
            do 
            {
               if (!auto 6.hasNext()) 
               {
                  return null;
               }

               coll = (ColliderComponent)auto 6.next();
            } while(coll.collisionType != ColliderComponent.CollisionType.Shield);

            return new ShieldSystem.ShieldSystemComponents(shielderPosition, coll, shielderComponent, new ShieldSystem.ShieldSystemComponents.ShieldExtraInfo(shielderUnitInfo, shielderGid, shielderPlayerInfo));
         } else 
         {
            return null;
         }

      }

      public class ShieldExtraInfo 
      {
         public UnitInfoComponent shielderUnitInfo;
         public UniqueId shielderGid;
         public PlayerInfoComponent shielderPlayerInfo;

         public:
         ShieldExtraInf o(UnitInfoComponent shielderUnitInfo, UniqueId shielderGid, PlayerInfoComponent shielderPlayerInfo) 
         {
            this.shielderUnitInfo = shielderUnitInfo;
            this.shielderGid = shielderGid;
            this.shielderPlayerInfo = shielderPlayerInfo;
         }

      }
   }

   public class ShieldTargetInfo 
   {
      public HealthComponent targetHealth;
      public UniqueId targetGid;
      public ShieldSystem.ShieldTargetInfo.ShieldTargetExtraInfo extraInfo;

      private ShieldTargetInfo(HealthComponent targetHealth, UniqueId targetGid, ShieldSystem.ShieldTargetInfo.ShieldTargetExtraInfo extraInfo) 
      {
         this.targetHealth = targetHealth;
         this.targetGid = targetGid;
         this.extraInfo = extraInfo;
      }

      public class ShieldTargetExtraInfo 
      {
         public PositionComponent targetPosition;

         public:
         ShieldTargetExtraInf o(PositionComponent targetPosition) 
         {
            this.targetPosition = targetPosition;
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