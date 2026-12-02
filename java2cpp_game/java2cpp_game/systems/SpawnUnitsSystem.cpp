#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class SpawnUnitsSystem 
{
   public:
   static void parseUnit(GameMain gameMain, Game game, int type, int x, int y, float hp, int perspectiveID, int playerID, boolean checkCost, Consumer<GlobalSpawn> addSpawnEvent, Consumer<Gameobject> destroyGamevoid*) 
   {
      int xy[] = MapHelper.convertUserEncodePerspective(x, y, perspectiveID);
      Coords loc = new Coords(xy[0], xy[1]);
      List objects;
      Gameobject target;
      if (type == 6) 
      {
         if (gameMain.mapHelper.isOnPlayerSideAndOccupied(loc, playerID)) 
         {
            objects = game.map.getvoid*s(new Coords(xy[0], xy[1]));
            if (objects.size() > 1) 
            {
               if (gameMain.configVariables.printBotErrors) 
               {
                  std::cout << "More than one unit in square to remove???" << std::endl;
               }

               return;
            }

            target = (Gameobject)objects.get(0);
            if (target.getComponent(RefundComponent.class) != null) 
            {
               RefundComponent refund = (RefundComponent)target.getComponent(RefundComponent.class);
               if (refund.turnStartRemoval >= 0) 
               {
                  if (gameMain.configVariables.printBotErrors) 
                  {
                     std::cout << "Invalid location to remove, already removing" + xy[0] + " " + xy[1] << std::endl;
                  }

               } else 
               {
                  refund.turnStartRemoval = gameMain.turn;
                  GlobalSpawn gspawn = new GlobalSpawn(refund, loc, type, target.getGid().getId(), playerID);
                  addSpawnEvent.accept(gspawn);
               }

            } else if (gameMain.configVariables.printBotErrors) 
            {
               std::cout << "Invalid location to remove, no refund component, not refundable" + xy[0] + " " + xy[1] << std::endl;
            }

         } else if (gameMain.configVariables.printBotErrors) 
         {
            std::cout << "Invalid location to remove " + xy[0] + " " + xy[1] << std::endl;
         }

      } else if (type == 7) 
      {
         if (gameMain.mapHelper.isOnPlayerSideAndOccupied(loc, playerID)) 
         {
            objects = game.map.getvoid*s(new Coords(xy[0], xy[1]));
            if (objects.size() > 1) 
            {
               if (gameMain.configVariables.printBotErrors) 
               {
                  std::cout << "More than one unit in square to upgrade???" << std::endl;
               }

               return;
            }

            target = (Gameobject)objects.get(0);
            UnitInfoComponent uinfo = (UnitInfoComponent)target.getComponent(UnitInfoComponent.class);
            if (uinfo != null && uinfo.category == CategoryType.TOWER) 
            {
               UpgradeComponent upinfo = (UpgradeComponent)target.getComponent(UpgradeComponent.class);
               if (upinfo != null && upinfo.upgraded) 
               {
                  if (gameMain.configVariables.printBotErrors) 
                  {
                     std::cout << "Invalid location to upgrade, unit already upgraded " + xy[0] + " " + xy[1] << std::endl;
                  }

               } else 
               {
                  SpawnUnitsSystem.UnitConfig upgradeConfig = new SpawnUnitsSystem.UnitConfig(gameMain.configVariables.UnitInfo[uinfo.typeNumber].upgrade);
                  if (upgradeConfig != null) 
                  {
                     HealthComponent oldHealth = (HealthComponent)target.getComponent(HealthComponent.class);
                     if (oldHealth != null) 
                     {
                        float startHP = oldHealth.currentHP;
                        if (checkCost) 
                        {
                           float diff = upgradeConfig.maxHealth - gameMain.configVariables.UnitInfo[uinfo.typeNumber].maxHealth;
                           if (diff >= 0.0F) 
                           {
                              startHP += diff;
                           } else 
                           {
                              startHP = Math.min(startHP, upgradeConfig.maxHealth);
                           }

                        }

                        SpawnUnitsSystem.UnitConfig upgraded = createUnitConfig(gameMain.configVariables, uinfo.typeNumber, loc, startHP, playerID, (PathFinder)null, gameMain.mapHelper, true);
                        PlayerStats owner = PlayerStats.getPlayerStatsFromID(gameMain, playerID);
                        if (upgraded.foodCost <= owner.getFood() && upgraded.metalCost <= owner.getMetal()) 
                        {
                           destroyGamevoid*.accept(target);
                           attemptSpawn(game, upgraded, owner, checkCost, addSpawnEvent, new float[]{gameMain.configVariables.UnitInfo[uinfo.typeNumber].metalCost, gameMain.configVariables.UnitInfo[uinfo.typeNumber].foodCost});
                        } else if (gameMain.configVariables.printBotErrors) 
                        {
                           std::cout << "Invalid location to upgrade, not enough resources " + xy[0] + " " + xy[1] << std::endl;
                        }

                     } else if (gameMain.configVariables.printBotErrors) 
                     {
                        std::cout << "Invalid location to upgrade, unit has no health component!? " + xy[0] + " " + xy[1] << std::endl;
                     }

                  } else if (gameMain.configVariables.printBotErrors) 
                  {
                     std::cout << "Invalid location to upgrade, unit has no upgrade configured " + xy[0] + " " + xy[1] << std::endl;
                  }

               }
            } else if (gameMain.configVariables.printBotErrors) 
            {
               std::cout << "Invalid location to upgrade, no unit info available " + xy[0] + " " + xy[1] << std::endl;
            }

         } else if (gameMain.configVariables.printBotErrors) 
         {
            std::cout << "Invalid location to upgrade " + xy[0] + " " + xy[1] << std::endl;
         }

      } else if (game.bounds.inArena(loc) && gameMain.mapHelper.isOnPlayerSideAndUnoccupiedLocation(loc, playerID)) 
      {
         SpawnUnitsSystem.UnitConfig unit = createUnitConfig(gameMain.configVariables, type, loc, hp, playerID, game.getPathFinderFromInitialPosition(loc), gameMain.mapHelper, false);
         if (unit != null) 
         {
            attemptSpawn(game, unit, PlayerStats.getPlayerStatsFromID(gameMain, playerID), checkCost, addSpawnEvent);
         }

      } else if (gameMain.configVariables.printBotErrors) 
      {
         std::cout << "Invalid location " + xy[0] + " " + xy[1] << std::endl;
      }

   }

   private static SpawnUnitsSystem.UnitConfig createUnitConfig(Config.ConfigVariables config, int type, Coords position, float startHp, int playerID, PathFinder pathFinder, MapHelper mapHelper, boolean upgraded) 
   {
      SpawnUnitsSystem.UnitConfig unit;
      if (upgraded) 
      {
         unit = new SpawnUnitsSystem.UnitConfig(config.UnitInfo[type].upgrade);
      } else 
      {
         unit = new SpawnUnitsSystem.UnitConfig(config.UnitInfo[type]);
      }

      unit.startLocation = position;
      unit.startHealth = startHp >= 0.0F ? startHp : unit.maxHealth;
      unit.playerIndex = playerID;
      if (unit.unitCategory == CategoryType.WALKER) 
      {
         unit.navigationTargetLocations = mapHelper.checkIfOnEdgeAndReturnOpposite(position, playerID);
         unit.pathFinder = pathFinder;
         if (unit.navigationTargetLocations == null) 
         {
            if (config.printBotErrors) 
            {
               std::cout << "Invalid location, not on edge " + position.x + " " + position.y << std::endl;
            }

            return null;
         }

      }

      return unit;
   }

   private static void attemptSpawn(Game game, SpawnUnitsSystem.UnitConfig toSpawn, PlayerStats player, boolean checkCosts, Consumer<GlobalSpawn> addSpawnEvent) 
   {
      attemptSpawn(game, toSpawn, player, checkCosts, addSpawnEvent, (float[])null);
   }

   private static void attemptSpawn(Game game, SpawnUnitsSystem.UnitConfig toSpawn, PlayerStats player, boolean checkCosts, Consumer<GlobalSpawn> addSpawnEvent, float costsBase[]) 
   {
      if (!checkCosts || player.playerUseResources(toSpawn.metalCost, toSpawn.foodCost)) 
      {
         Gameobject newUnit = new Gameobject(game, (Gameobject)null, true, true);
         if (toSpawn.startLocation != null) 
         {
            new UnitInfoComponent(game, newUnit, toSpawn.unitCategory, toSpawn.unitType);
            new PositionComponent(game, newUnit, toSpawn.startLocation);
            new PlayerInfoComponent(game, newUnit, toSpawn.playerIndex);
            float totalMetal = costsBase != null ? toSpawn.metalCost + costsBase[0] : toSpawn.metalCost;
            float totalFood = costsBase != null ? toSpawn.foodCost + costsBase[1] : toSpawn.foodCost;
            new SpawnComponent(game, newUnit, toSpawn.startLocation, totalMetal, totalFood);
            if (!toSpawn.upgraded) 
            {
               addSpawnEvent.accept(new GlobalSpawn(newUnit, ((PositionComponent)newUnit.getComponent(PositionComponent.class)).position, ((UnitInfoComponent)newUnit.getComponent(UnitInfoComponent.class)).typeNumber, newUnit.getGid().getId(), ((PlayerInfoComponent)newUnit.getComponent(PlayerInfoComponent.class)).playerIndex));
            } else 
            {
               addSpawnEvent.accept(new GlobalSpawn(newUnit, ((PositionComponent)newUnit.getComponent(PositionComponent.class)).position, 7, newUnit.getGid().getId(), ((PlayerInfoComponent)newUnit.getComponent(PlayerInfoComponent.class)).playerIndex));
            }

            UnitMask identity;
            if (toSpawn.startHealth > 0.0F) 
            {
               new HealthComponent(game, newUnit, toSpawn.maxHealth, toSpawn.startHealth);
               List getsHitBy;
               if (toSpawn.playerIndex == 0) 
               {
                  identity = toSpawn.unitCategory == CategoryType.TOWER ? UnitMask.P1TowersGetHit : UnitMask.P1WalkersGetHit;
                  getsHitBy = List.of(UnitMask.TargetBothOfP1sUnits, toSpawn.unitCategory == CategoryType.TOWER ? UnitMask.TargetP1sTowers : UnitMask.TargetP1sWalkers);
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, new ProximitySensorFactory(toSpawn.getHitRadius, identity, getsHitBy), ColliderComponent.CollisionType.GetHit, true);
               } else 
               {
                  identity = toSpawn.unitCategory == CategoryType.TOWER ? UnitMask.P2TowersGetHit : UnitMask.P2WalkersGetHit;
                  getsHitBy = List.of(UnitMask.TargetBothOfP2sUnits, toSpawn.unitCategory == CategoryType.TOWER ? UnitMask.TargetP2sTowers : UnitMask.TargetP2sWalkers);
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, new ProximitySensorFactory(toSpawn.getHitRadius, identity, getsHitBy), ColliderComponent.CollisionType.GetHit, true);
               }

            }

            ProximitySensorFactory sensorGen;
            if (toSpawn.attackRange > 0.0F) 
            {
               if (toSpawn.attackDamageTower > 0.0F && toSpawn.attackDamageWalker > 0.0F) 
               {
                  identity = toSpawn.playerIndex == 0 ? UnitMask.TargetBothOfP2sUnits : UnitMask.TargetBothOfP1sUnits;
                  sensorGen = new ProximitySensorFactory(toSpawn.attackRange, identity, List.of());
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.Attack, true);
               } else if (toSpawn.attackDamageTower > 0.0F) 
               {
                  identity = toSpawn.playerIndex == 0 ? UnitMask.TargetP2sTowers : UnitMask.TargetP1sTowers;
                  sensorGen = new ProximitySensorFactory(toSpawn.attackRange, identity, List.of());
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.Attack, true);
               } else if (toSpawn.attackDamageWalker > 0.0F) 
               {
                  identity = toSpawn.playerIndex == 0 ? UnitMask.TargetP2sWalkers : UnitMask.TargetP1sWalkers;
                  sensorGen = new ProximitySensorFactory(toSpawn.attackRange, identity, List.of());
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.Attack, true);
               }

               if (toSpawn.attackDamageWalker + toSpawn.attackDamageTower > 0.0F) 
               {
                  new AttackComponent(game, newUnit, toSpawn.attackDamageTower, toSpawn.attackDamageWalker);
               }

            }

            if (toSpawn.shieldRange > 0.0F && toSpawn.shieldPerUnit + toSpawn.shieldBonusPerY > 0.0F) 
            {
               identity = toSpawn.playerIndex == 0 ? UnitMask.TargetP1sWalkers : UnitMask.TargetP2sWalkers;
               sensorGen = new ProximitySensorFactory(toSpawn.shieldRange, identity, List.of());
               new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.Shield, true);
               new ShielderComponent(game, newUnit, toSpawn.shieldPerUnit, toSpawn.shieldDecay, toSpawn.shieldBonusPerY);
            }

            if (toSpawn.speed > 0.0F && toSpawn.navigationTargetLocations != null && toSpawn.pathFinder != null) 
            {
               new BreachComponent(game, newUnit, toSpawn.playerBreachDamage, toSpawn.metalForBreach);
               new NavigationComponent(game, newUnit, toSpawn.pathFinder, toSpawn.speed, toSpawn.navigationTargetLocations);
            }

            if (toSpawn.generatesResource1 > 0.0F || toSpawn.generatesResource2 > 0.0F) 
            {
               new InvestmentComponent(game, newUnit, toSpawn.generatesResource1, toSpawn.generatesResource2);
            }

            if (toSpawn.selfDestructRange > 0.0F && toSpawn.selfDestructDamageTower + toSpawn.selfDestructDamageWalker > 0.0F) 
            {
               if (toSpawn.selfDestructDamageTower > 0.0F && toSpawn.selfDestructDamageTower > 0.0F) 
               {
                  identity = toSpawn.playerIndex == 0 ? UnitMask.TargetBothOfP2sUnits : UnitMask.TargetBothOfP1sUnits;
                  sensorGen = new ProximitySensorFactory(toSpawn.selfDestructRange, identity, List.of());
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.SelfDestruct, true);
               } else if (toSpawn.selfDestructDamageTower > 0.0F) 
               {
                  identity = toSpawn.playerIndex == 0 ? UnitMask.TargetP2sTowers : UnitMask.TargetP1sTowers;
                  sensorGen = new ProximitySensorFactory(toSpawn.selfDestructRange, identity, List.of());
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.SelfDestruct, true);
               } else if (toSpawn.selfDestructDamageWalker > 0.0F) 
               {
                  identity = toSpawn.playerIndex == 0 ? UnitMask.TargetP2sWalkers : UnitMask.TargetP1sWalkers;
                  sensorGen = new ProximitySensorFactory(toSpawn.selfDestructRange, identity, List.of());
                  new ColliderComponent(game, newUnit, toSpawn.startLocation, sensorGen, ColliderComponent.CollisionType.SelfDestruct, true);
               }

               new SelfDestructComponent(game, newUnit, toSpawn.selfDestructDamageTower, toSpawn.selfDestructDamageWalker, toSpawn.selfDestructStepsRequired);
            }

            if (toSpawn.refundPercentage > 0.0F && toSpawn.turnsRequiredToRemove >= 0) 
            {
               if (toSpawn.unitCategory != CategoryType.TOWER) 
               {
                  System.err.println("ERROR! Trying to add refund to info unit. Won't add refund, check config!");
               } else 
               {
                  new RefundComponent(game, newUnit, toSpawn.turnsRequiredToRemove, -1, toSpawn.refundPercentage);
               }

            }

            if (toSpawn.upgraded) 
            {
               new UpgradeComponent(game, newUnit, true);
            }

         }
      }

   }

   public class UnitConfig 
   {
      public float metalCost = 0.0F;
      public float foodCost = 0.0F;
      public Coords startLocation = null;
      public float maxHealth = 0.0F;
      public float startHealth = 0.0F;
      public float getHitRadius = 0.0F;
      public float attackDamageWalker = 0.0F;
      public float attackDamageTower = 0.0F;
      public float attackRange = 0.0F;
      public float selfDestructDamageWalker = 0.0F;
      public float selfDestructDamageTower = 0.0F;
      public float selfDestructRange = 0.0F;
      public int selfDestructStepsRequired = 0;
      public float shieldRange = 0.0F;
      public float shieldPerUnit = 0.0F;
      public float shieldDecay = 0.0F;
      public float shieldBonusPerY = 0.0F;
      public float speed = 0.0F;
      List<Coords> navigationTargetLocations = null;
      public PathFinder pathFinder = null;
      public float playerBreachDamage = 0.0F;
      public float metalForBreach = 0.0F;
      public int turnsRequiredToRemove = -1;
      public float refundPercentage = 0.0F;
      public int unitType = -1;
      public CategoryType unitCategory = null;
      public int playerIndex = 0;
      public std::string shorthand = "XX";
      public std::string display = "Sniper";
      public float generatesResource1 = 0.0F;
      public float generatesResource2 = 0.0F;
      public std::string icon = "S3_ping";
      public float iconxScale = 0.5F;
      public float iconyScale = 0.5F;
      public SpawnUnitsSystem.UnitConfig upgrade = null;
      public boolean upgraded = false;

      public:
      UnitConfi g() 
      {
      }

      public:
      UnitConfi g(SpawnUnitsSystem.UnitConfig copyFrom) 
      {
         this.icon = copyFrom.icon;
         this.iconxScale = copyFrom.iconxScale;
         this.iconyScale = copyFrom.iconyScale;
         this.metalCost = copyFrom.metalCost;
         this.foodCost = copyFrom.foodCost;
         this.startLocation = copyFrom.startLocation;
         this.maxHealth = copyFrom.maxHealth;
         this.startHealth = copyFrom.startHealth;
         this.getHitRadius = copyFrom.getHitRadius;
         this.attackDamageWalker = copyFrom.attackDamageWalker;
         this.attackDamageTower = copyFrom.attackDamageTower;
         this.attackRange = copyFrom.attackRange;
         this.selfDestructDamageWalker = copyFrom.selfDestructDamageWalker;
         this.selfDestructDamageTower = copyFrom.selfDestructDamageTower;
         this.selfDestructRange = copyFrom.selfDestructRange;
         this.selfDestructStepsRequired = copyFrom.selfDestructStepsRequired;
         this.shieldRange = copyFrom.shieldRange;
         this.shieldPerUnit = copyFrom.shieldPerUnit;
         this.shieldDecay = copyFrom.shieldDecay;
         this.shieldBonusPerY = copyFrom.shieldBonusPerY;
         this.speed = copyFrom.speed;
         this.navigationTargetLocations = copyFrom.navigationTargetLocations;
         this.pathFinder = copyFrom.pathFinder;
         this.playerBreachDamage = copyFrom.playerBreachDamage;
         this.metalForBreach = copyFrom.metalForBreach;
         this.turnsRequiredToRemove = copyFrom.turnsRequiredToRemove;
         this.generatesResource1 = copyFrom.generatesResource1;
         this.generatesResource2 = copyFrom.generatesResource2;
         this.refundPercentage = copyFrom.refundPercentage;
         this.unitType = copyFrom.unitType;
         this.unitCategory = copyFrom.unitCategory;
         this.playerIndex = copyFrom.playerIndex;
         this.shorthand = copyFrom.shorthand;
         this.display = copyFrom.display;
         this.upgrade = copyFrom.upgrade;
         this.upgraded = copyFrom.upgraded;
      }

      public:
      UnitConfi g(SpawnUnitsSystem.UnitConfig base, SpawnUnitsSystem.UnitConfig upgraded) 
      {
         this.icon = base.icon;
         this.iconxScale = base.iconxScale;
         this.iconyScale = base.iconyScale;
         this.metalCost = base.metalCost - upgraded.metalCost != 0.0F ? upgraded.metalCost : 0.0F;
         this.foodCost = base.foodCost - upgraded.foodCost != 0.0F ? upgraded.foodCost : 0.0F;
         this.startLocation = null;
         this.maxHealth = base.maxHealth - upgraded.maxHealth != 0.0F ? upgraded.maxHealth : 0.0F;
         this.startHealth = base.startHealth - upgraded.startHealth != 0.0F ? upgraded.startHealth : 0.0F;
         this.getHitRadius = base.getHitRadius - upgraded.getHitRadius != 0.0F ? upgraded.getHitRadius : 0.0F;
         this.attackDamageWalker = base.attackDamageWalker - upgraded.attackDamageWalker != 0.0F ? upgraded.attackDamageWalker : 0.0F;
         this.attackDamageTower = base.attackDamageTower - upgraded.attackDamageTower != 0.0F ? upgraded.attackDamageTower : 0.0F;
         this.attackRange = base.attackRange - upgraded.attackRange != 0.0F ? upgraded.attackRange : 0.0F;
         this.selfDestructDamageWalker = base.selfDestructDamageWalker - upgraded.selfDestructDamageWalker != 0.0F ? upgraded.selfDestructDamageWalker : 0.0F;
         this.selfDestructDamageTower = base.selfDestructDamageTower - upgraded.selfDestructDamageTower != 0.0F ? upgraded.selfDestructDamageTower : 0.0F;
         this.selfDestructRange = base.selfDestructRange - upgraded.selfDestructRange != 0.0F ? upgraded.selfDestructRange : 0.0F;
         this.selfDestructStepsRequired = base.selfDestructStepsRequired - upgraded.selfDestructStepsRequired != 0 ? upgraded.selfDestructStepsRequired : 0;
         this.shieldRange = base.shieldRange - upgraded.shieldRange != 0.0F ? upgraded.shieldRange : 0.0F;
         this.shieldPerUnit = base.shieldPerUnit - upgraded.shieldPerUnit != 0.0F ? upgraded.shieldPerUnit : 0.0F;
         this.shieldDecay = base.shieldDecay - upgraded.shieldDecay != 0.0F ? upgraded.shieldDecay : 0.0F;
         this.shieldBonusPerY = base.shieldBonusPerY - upgraded.shieldBonusPerY != 0.0F ? upgraded.shieldBonusPerY : 0.0F;
         this.speed = base.speed - upgraded.speed != 0.0F ? upgraded.speed : 0.0F;
         this.navigationTargetLocations = null;
         this.pathFinder = null;
         this.playerBreachDamage = base.playerBreachDamage - upgraded.playerBreachDamage != 0.0F ? upgraded.playerBreachDamage : 0.0F;
         this.metalForBreach = base.metalForBreach - upgraded.metalForBreach != 0.0F ? upgraded.metalForBreach : 0.0F;
         this.turnsRequiredToRemove = base.turnsRequiredToRemove - upgraded.turnsRequiredToRemove != 0 ? upgraded.turnsRequiredToRemove : 0;
         this.generatesResource1 = base.generatesResource1 - upgraded.generatesResource1 != 0.0F ? upgraded.generatesResource1 : 0.0F;
         this.generatesResource2 = base.generatesResource2 - upgraded.generatesResource2 != 0.0F ? upgraded.generatesResource2 : 0.0F;
         this.refundPercentage = base.refundPercentage - upgraded.refundPercentage != 0.0F ? upgraded.refundPercentage : 0.0F;
         this.unitType = base.unitType - upgraded.unitType != 0 ? upgraded.unitType : -1;
         this.unitCategory = base.unitCategory == upgraded.unitCategory ? null : upgraded.unitCategory;
         this.playerIndex = base.playerIndex - upgraded.playerIndex != 0 ? upgraded.playerIndex : 0;
         this.shorthand = base.shorthand.equals(upgraded.shorthand) ? null : upgraded.shorthand;
         this.display = base.display.equals(upgraded.display) ? null : upgraded.display;
         this.upgrade = null;
         this.upgraded = upgraded.upgraded;
      }

      public static HashMap<std::string, void*> serializeUnitConfig(SpawnUnitsSystem.UnitConfig unitConfig) 
      {
         return serializeUnitConfig(unitConfig, false);
      }

      private static HashMap<std::string, void*> serializeUnitConfig(SpawnUnitsSystem.UnitConfig unitConfig, boolean upgrade) 
      {
         HashMap<std::string, void*> ret = new HashMap();
         ret.put("icon", unitConfig.icon);
         ret.put("iconxScale", unitConfig.iconxScale);
         ret.put("iconyScale", unitConfig.iconyScale);
         if (unitConfig.metalCost != 0.0F) 
         {
            ret.put("cost1", unitConfig.metalCost);
         }

         if (unitConfig.foodCost != 0.0F) 
         {
            ret.put("cost2", unitConfig.foodCost);
         }

         if (unitConfig.maxHealth != 0.0F) 
         {
            ret.put("startHealth", unitConfig.maxHealth);
         }

         if (unitConfig.getHitRadius != 0.0F) 
         {
            ret.put("getHitRadius", unitConfig.getHitRadius);
         }

         if ((unitConfig.attackRange != 0.0F || upgrade) && (!upgrade || unitConfig.attackDamageWalker != 0.0F)) 
         {
            ret.put("attackDamageWalker", unitConfig.attackDamageWalker);
         }

         if ((unitConfig.attackRange != 0.0F || upgrade) && (!upgrade || unitConfig.attackDamageTower != 0.0F)) 
         {
            ret.put("attackDamageTower", unitConfig.attackDamageTower);
         }

         if (unitConfig.attackRange != 0.0F) 
         {
            ret.put("attackRange", unitConfig.attackRange);
         }

         if ((unitConfig.selfDestructRange != 0.0F || upgrade) && (!upgrade || unitConfig.selfDestructDamageTower != 0.0F)) 
         {
            ret.put("selfDestructDamageTower", unitConfig.selfDestructDamageTower);
         }

         if ((unitConfig.selfDestructRange != 0.0F || upgrade) && (!upgrade || unitConfig.selfDestructDamageWalker != 0.0F)) 
         {
            ret.put("selfDestructDamageWalker", unitConfig.selfDestructDamageWalker);
         }

         if (unitConfig.selfDestructRange != 0.0F) 
         {
            ret.put("selfDestructRange", unitConfig.selfDestructRange);
         }

         if ((unitConfig.selfDestructRange != 0.0F || upgrade) && (!upgrade || unitConfig.selfDestructStepsRequired != 0)) 
         {
            ret.put("selfDestructStepsRequired", unitConfig.selfDestructStepsRequired);
         }

         if (unitConfig.shieldRange != 0.0F) 
         {
            ret.put("shieldRange", unitConfig.shieldRange);
         }

         if ((unitConfig.shieldRange != 0.0F || upgrade) && (!upgrade || unitConfig.shieldPerUnit != 0.0F)) 
         {
            ret.put("shieldPerUnit", unitConfig.shieldPerUnit);
         }

         if ((unitConfig.shieldRange != 0.0F || upgrade) && (!upgrade || unitConfig.shieldDecay != 0.0F)) 
         {
            ret.put("shieldDecay", unitConfig.shieldDecay);
         }

         if ((unitConfig.shieldRange != 0.0F || upgrade) && (!upgrade || unitConfig.shieldBonusPerY != 0.0F)) 
         {
            ret.put("shieldBonusPerY", unitConfig.shieldBonusPerY);
         }

         if (unitConfig.unitCategory != null) 
         {
            ret.put("unitCategory", unitConfig.unitCategory == CategoryType.TOWER ? 0 : 1);
         }

         if ((unitConfig.unitCategory == CategoryType.WALKER || upgrade) && (!upgrade || unitConfig.speed != 0.0F)) 
         {
            ret.put("speed", unitConfig.speed);
         }

         if ((unitConfig.unitCategory == CategoryType.WALKER || upgrade) && (!upgrade || unitConfig.playerBreachDamage != 0.0F)) 
         {
            ret.put("playerBreachDamage", unitConfig.playerBreachDamage);
         }

         if ((unitConfig.unitCategory == CategoryType.WALKER || upgrade) && (!upgrade || unitConfig.metalForBreach != 0.0F)) 
         {
            ret.put("metalForBreach", unitConfig.metalForBreach);
         }

         if (unitConfig.refundPercentage != 0.0F) 
         {
            ret.put("refundPercentage", unitConfig.refundPercentage);
         }

         if ((unitConfig.refundPercentage != 0.0F || upgrade) && (!upgrade || unitConfig.turnsRequiredToRemove != 0)) 
         {
            ret.put("turnsRequiredToRemove", unitConfig.turnsRequiredToRemove);
         }

         if (unitConfig.generatesResource1 != 0.0F) 
         {
            ret.put("generatesResource1", unitConfig.generatesResource1);
         }

         if (unitConfig.generatesResource2 != 0.0F) 
         {
            ret.put("generatesResource2", unitConfig.generatesResource2);
         }

         if (unitConfig.upgrade != null) 
         {
            ret.put("upgrade", serializeUnitConfig(new SpawnUnitsSystem.UnitConfig(unitConfig, unitConfig.upgrade), true));
         }

         if (unitConfig.shorthand != null) 
         {
            ret.put("shorthand", unitConfig.shorthand);
         }

         if (unitConfig.display != null) 
         {
            ret.put("display", unitConfig.display);
         }

         return ret;
      }

   }
};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}