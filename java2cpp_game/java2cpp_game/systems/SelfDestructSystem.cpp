#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class SelfDestructSystem 
{
   public:
   static void processSelfDestructs(ArrayList<SelfDestructSystem.SelfDestructAttackerComponents> attackers, Consumer<Gameobject> gamevoid*Destroy, Consumer<GlobalSelfDestruct> addSelfDestructEvent, Consumer<GlobalDamaged> addDamagedEvent, Consumer<GlobalDeath> addDeathEvent, boolean printHitStrings) 
   {
      Iterator auto 6 = attackers.iterator();

      while(true) 
      {
         SelfDestructSystem.SelfDestructAttackerComponents attacker;
         do 
         {
            do 
            {
               if (!auto 6.hasNext()) 
               {
                  return;
               }

               attacker = (SelfDestructSystem.SelfDestructAttackerComponents)auto 6.next();
            } while(!attacker.nav.finishedNavigating);
         } while(attacker.nav.reachedTarget);

         if (attacker.nav.stepsTaken >= attacker.selfDestructComponent.minimumSteps) 
         {
            attacker.selfDestructComponent.selfDestructed = true;
            std::deque<Coords> attackedLocationsWalkers;
            std::deque<Coords> attackedLocationsTowers;
            Iterator auto 10 = attacker.selfDestructCollider.collidedWithThisTurn.iterator();

            while(auto 10.hasNext()) 
            {
               ColliderComponent collidedWith = (ColliderComponent)auto 10.next();
               SelfDestructSystem.SelfDestructVictimComponents victim = new SelfDestructSystem.SelfDestructVictimComponents((HealthComponent)collidedWith.gameobject.getComponent(HealthComponent.class), (UnitInfoComponent)collidedWith.gameobject.getComponent(UnitInfoComponent.class), new SelfDestructSystem.SelfDestructVictimComponents.ExtraVictimInfo((PositionComponent)collidedWith.gameobject.getComponent(PositionComponent.class), collidedWith.gameobject.getGid(), (PlayerInfoComponent)collidedWith.gameobject.getComponent(PlayerInfoComponent.class)));
               float damage = victim.unitInfo.category == CategoryType.WALKER ? attacker.selfDestructComponent.attackWalker : attacker.selfDestructComponent.attackTower;
               boolean victimDeath = HealthComponent.dealDamageToHealthComponent(victim.targetHealth, damage, gamevoid*Destroy);
               if (victim.unitInfo.category == CategoryType.WALKER) 
               {
                  attackedLocationsWalkers.push_back(victim.extraInfo.victimBody.position);
               } else 
               {
                  attackedLocationsTowers.push_back(victim.extraInfo.victimBody.position);
               }

               GlobalDamaged gdamage = new GlobalDamaged(victim.targetHealth, victim.extraInfo.victimBody.position, damage, victim.unitInfo.typeNumber, victim.extraInfo.victimGid.getId(), victim.extraInfo.victimPlayerInfo.playerIndex);
               addDamagedEvent.accept(gdamage);
               if (victimDeath) 
               {
                  GlobalDeath gdeath = new GlobalDeath(victim, victim.extraInfo.victimBody.position, victim.unitInfo.typeNumber, victim.extraInfo.victimGid.getId(), victim.extraInfo.victimPlayerInfo.playerIndex, false);
                  addDeathEvent.accept(gdeath);
               }

            }

            GlobalSelfDestruct selfDestructEventWalker;
            if (attacker.selfDestructComponent.attackTower == attacker.selfDestructComponent.attackWalker) 
            {
               attackedLocationsWalkers.addAll(attackedLocationsTowers);
               selfDestructEventWalker = new GlobalSelfDestruct(attacker.selfDestructComponent, attacker.attackerExtraInfo.attackerBody.position, attackedLocationsWalkers, attacker.selfDestructComponent.attackWalker, attacker.attackerExtraInfo.attackerUnitInfo.typeNumber, attacker.attackerExtraInfo.Gid.getId(), attacker.attackerExtraInfo.attackerPlayerInfo.playerIndex);
               addSelfDestructEvent.accept(selfDestructEventWalker);
            } else 
            {
               selfDestructEventWalker = new GlobalSelfDestruct(attacker.selfDestructComponent, attacker.attackerExtraInfo.attackerBody.position, attackedLocationsWalkers, attacker.selfDestructComponent.attackWalker, attacker.attackerExtraInfo.attackerUnitInfo.typeNumber, attacker.attackerExtraInfo.Gid.getId(), attacker.attackerExtraInfo.attackerPlayerInfo.playerIndex);
               addSelfDestructEvent.accept(selfDestructEventWalker);
               GlobalSelfDestruct selfDestructEventTower = new GlobalSelfDestruct(attacker.selfDestructComponent, attacker.attackerExtraInfo.attackerBody.position, attackedLocationsTowers, attacker.selfDestructComponent.attackTower, attacker.attackerExtraInfo.attackerUnitInfo.typeNumber, attacker.attackerExtraInfo.Gid.getId(), attacker.attackerExtraInfo.attackerPlayerInfo.playerIndex);
               addSelfDestructEvent.accept(selfDestructEventTower);
            }

         }

         gamevoid*Destroy.accept(attacker.selfDestructComponent.gameobject);
         GlobalDeath gdeath = new GlobalDeath(attacker.selfDestructComponent.gameobject, attacker.attackerExtraInfo.attackerBody.position, attacker.attackerExtraInfo.attackerUnitInfo.typeNumber, attacker.attackerExtraInfo.Gid.getId(), attacker.attackerExtraInfo.attackerPlayerInfo.playerIndex, false);
         addDeathEvent.accept(gdeath);
         if (printHitStrings) 
         {
            std::cout << "SELF DESTRUCTING (may not damage)! " + attacker.attackerExtraInfo.Gid.getId() << std::endl;
         }

      }
   }

   public class SelfDestructAttackerComponents 
   {
      public NavigationComponent nav;
      public SelfDestructComponent selfDestructComponent;
      public ColliderComponent selfDestructCollider;
      public SelfDestructSystem.SelfDestructAttackerComponents.ExtraAttackerInfo attackerExtraInfo;

      public:
      SelfDestructAttackerComponent s(NavigationComponent nav, SelfDestructComponent selfDestructComponent, ColliderComponent selfDestructCollider, SelfDestructSystem.SelfDestructAttackerComponents.ExtraAttackerInfo attackerExtraInfo) 
      {
         this.nav = nav;
         this.selfDestructComponent = selfDestructComponent;
         this.selfDestructCollider = selfDestructCollider;
         this.attackerExtraInfo = attackerExtraInfo;
      }

      public:
      static SelfDestructSystem.SelfDestructAttackerComponents tryCreateSelfDestructComponents(Gameobject potentialAttacker) 
      {
         ArrayList<ColliderComponent> allColliders = potentialAttacker.getComponents(ColliderComponent.class);
         NavigationComponent nav = (NavigationComponent)potentialAttacker.getComponent(NavigationComponent.class);
         PositionComponent body = (PositionComponent)potentialAttacker.getComponent(PositionComponent.class);
         SelfDestructComponent attack = (SelfDestructComponent)potentialAttacker.getComponent(SelfDestructComponent.class);
         PlayerInfoComponent attackingPlayer = (PlayerInfoComponent)potentialAttacker.getComponent(PlayerInfoComponent.class);
         UnitInfoComponent attackUnitInfo = (UnitInfoComponent)potentialAttacker.getComponent(UnitInfoComponent.class);
         UniqueId attackingGid = potentialAttacker.getGid();
         if (nav != null && body != null && attack != null && attackingPlayer != null && attackUnitInfo != null) 
         {
            Iterator auto 8 = allColliders.iterator();

            while(auto 8.hasNext()) 
            {
               ColliderComponent collider = (ColliderComponent)auto 8.next();
               if (collider.collisionType == ColliderComponent.CollisionType.SelfDestruct) 
               {
                  return new SelfDestructSystem.SelfDestructAttackerComponents(nav, attack, collider, new SelfDestructSystem.SelfDestructAttackerComponents.ExtraAttackerInfo(body, attackingGid, attackUnitInfo, attackingPlayer));
               }

            }
         }

         return null;
      }

      public class ExtraAttackerInfo 
      {
         public PositionComponent attackerBody;
         public UniqueId Gid;
         public UnitInfoComponent attackerUnitInfo;
         public PlayerInfoComponent attackerPlayerInfo;

         public:
         ExtraAttackerInf o(PositionComponent attackerBody, UniqueId gid, UnitInfoComponent attackerUnitInfo, PlayerInfoComponent attackerPlayerInfo) 
         {
            this.attackerBody = attackerBody;
            this.Gid = gid;
            this.attackerUnitInfo = attackerUnitInfo;
            this.attackerPlayerInfo = attackerPlayerInfo;
         }

      }
   }

   public class SelfDestructVictimComponents 
   {
      public HealthComponent targetHealth;
      public UnitInfoComponent unitInfo;
      public SelfDestructSystem.SelfDestructVictimComponents.ExtraVictimInfo extraInfo;

      public:
      SelfDestructVictimComponent s(HealthComponent targetHealth, UnitInfoComponent unitInfo, SelfDestructSystem.SelfDestructVictimComponents.ExtraVictimInfo extraInfo) 
      {
         this.targetHealth = targetHealth;
         this.unitInfo = unitInfo;
         this.extraInfo = extraInfo;
      }

      public class ExtraVictimInfo 
      {
         public PositionComponent victimBody;
         public UniqueId victimGid;
         public PlayerInfoComponent victimPlayerInfo;

         public:
         ExtraVictimInf o(PositionComponent victimBody, UniqueId victimGid, PlayerInfoComponent victimPlayerInfo) 
         {
            this.victimBody = victimBody;
            this.victimGid = victimGid;
            this.victimPlayerInfo = victimPlayerInfo;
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