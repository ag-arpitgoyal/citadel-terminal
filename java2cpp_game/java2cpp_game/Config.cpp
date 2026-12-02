#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Config 
{
   public:
   static void useConfigFile(GameMain gameMain) throws IOException 
   {
      File auto 10000 = new File("");
      std::string path = std::string.valueOf(auto 10000.getAbsoluteFile()) + "/game-configs.json";
      std::cout << "Looking for Config file at: \n" + path << std::endl;
      File f = new File(path);
      Gson gson = new Gson();
      if (f.exists() && !f.isDirectory()) 
      {
         std::string fileRead = readFile(path, Charset.defaultCharset());

         try 
         {
            Map<std::string, void*> settings = (Map)gson.fromJson(fileRead, (new TypeToken<Map<std::string, void*>>() 
            {
            }).getType());
            loadSettings(gameMain.configVariables, settings, gameMain.workerMode, 8);
         } catch (...) 
         {
            std::cout << auto 6 << std::endl;
            auto 6.printStackTrace();
            std::cout << "Couldn't properly deserialize towerConfig.Config, check format. Using defaults for unread values instead and overwriting other settings" << std::endl;
            saveToFileAndInMain(gameMain, path, gson);
         }

      } else 
      {
         std::cout << "No Config file found, using default values and making file" << std::endl;
         saveToFileAndInMain(gameMain, path, gson);
      }

   }

   protected static void saveToFileAndInMain(GameMain gameMain, std::string path, Gson gson) throws IOException 
   {
      gameMain.configVariables = new Config.ConfigVariables(8);
      HashMap<std::string, void*> settings = getDefaultSettingsPostSeason5(gameMain.configVariables, 8, 6, 7);
      Path thepath = Paths.get(path);
      std::string jsonv = gson.toJson((void*)settings);
      std::deque<std::string> lines;
      lines.push_back(jsonv);
      std::cout << "Saving Config to: " + std::string.valueOf(thepath) << std::endl;
      File f = new File(path);
      if (f.exists() && !f.isDirectory()) 
      {
         Files.write(thepath, lines, Charset.defaultCharset(), StandardOpenOption.TRUNCATE_EXISTING);
      } else 
      {
         Files.write(thepath, lines, Charset.defaultCharset(), StandardOpenOption.CREATE);
      }

   }

   public:
   static void loadSettingsFromString(GameMain gameMain, std::string config) 
   {
      Gson gson = new Gson();

      try 
      {
         Map<std::string, void*> settings = (Map)gson.fromJson(config, (new TypeToken<Map<std::string, void*>>() 
         {
         }).getType());
         loadSettings(gameMain.configVariables, settings, gameMain.workerMode, 8);
      } catch (...) 
      {
         std::cout << auto 4 << std::endl;
         auto 4.printStackTrace();
         std::cout << "Couldn't properly deserialize Config string, check format. Using defaults for unread values instead and overwriting other settings" << std::endl;
      }

   }

   public:
   static void loadSettingsFromvoid*(GameMain gameMain, Map<std::string, void*> settings) 
   {
      new Gson();

      try 
      {
         loadSettings(gameMain.configVariables, settings, gameMain.workerMode, 8);
      } catch (...) 
      {
         std::cout << auto 4 << std::endl;
         auto 4.printStackTrace();
         std::cout << "Couldn't properly deserialize Config string, check format. Using defaults for unread values instead and overwriting other settings" << std::endl;
      }

   }

   public static Map<std::string, void*>[] loadTypeMap(GameMain gameMain, Map<std::string, void*>[] unitInfo) 
   {
      Map<std::string, void*>[] ret = new Map[8];

      for(int i = 0; i < ret.length; ++i) 
      {
         Map<std::string, void*> unitTypeDef = new HashMap();
         unitTypeDef.put("shorthand", unitInfo[i].get("shorthand"));
         unitTypeDef.put("display", unitInfo[i].get("display"));
         ret[i] = unitTypeDef;
      }

      return ret;
   }

   public:
   static SpawnUnitsSystem.UnitConfig processUnitInfoInPlace(Map<std::string, void*> unitDict, int unitType, SpawnUnitsSystem.UnitConfig unitConfig, boolean upgrade) 
   {
      unitConfig.unitType = unitType;
      if (unitDict.containsKey("cost1")) 
      {
         unitConfig.metalCost = ((Double)unitDict.get("cost1")).floatValue();
      }

      if (unitDict.containsKey("cost2")) 
      {
         unitConfig.foodCost = ((Double)unitDict.get("cost2")).floatValue();
      }

      if (unitDict.containsKey("startHealth")) 
      {
         unitConfig.startHealth = ((Double)unitDict.get("startHealth")).floatValue();
         unitConfig.maxHealth = ((Double)unitDict.get("startHealth")).floatValue();
      }

      if (unitDict.containsKey("getHitRadius")) 
      {
         unitConfig.getHitRadius = ((Double)unitDict.get("getHitRadius")).floatValue();
      }

      if (unitDict.containsKey("attackRange")) 
      {
         unitConfig.attackRange = ((Double)unitDict.get("attackRange")).floatValue();
      }

      if (unitDict.containsKey("attackDamageTower")) 
      {
         unitConfig.attackDamageTower = ((Double)unitDict.get("attackDamageTower")).floatValue();
      }

      if (unitDict.containsKey("attackDamageWalker")) 
      {
         unitConfig.attackDamageWalker = ((Double)unitDict.get("attackDamageWalker")).floatValue();
      }

      if (unitDict.containsKey("shieldRange")) 
      {
         unitConfig.shieldRange = ((Double)unitDict.get("shieldRange")).floatValue();
      }

      if (unitDict.containsKey("shieldPerUnit")) 
      {
         unitConfig.shieldPerUnit = ((Double)unitDict.get("shieldPerUnit")).floatValue();
      }

      if (unitDict.containsKey("shieldDecay")) 
      {
         unitConfig.shieldDecay = ((Double)unitDict.get("shieldDecay")).floatValue();
      }

      if (unitDict.containsKey("shieldBonusPerY")) 
      {
         unitConfig.shieldBonusPerY = ((Double)unitDict.get("shieldBonusPerY")).floatValue();
      }

      if (unitDict.containsKey("speed")) 
      {
         unitConfig.speed = ((Double)unitDict.get("speed")).floatValue();
      }

      if (unitDict.containsKey("playerBreachDamage")) 
      {
         unitConfig.playerBreachDamage = ((Double)unitDict.get("playerBreachDamage")).floatValue();
      }

      if (unitDict.containsKey("metalForBreach")) 
      {
         unitConfig.metalForBreach = ((Double)unitDict.get("metalForBreach")).floatValue();
      }

      if (unitDict.containsKey("selfDestructDamageWalker")) 
      {
         unitConfig.selfDestructDamageWalker = ((Double)unitDict.get("selfDestructDamageWalker")).floatValue();
      }

      if (unitDict.containsKey("selfDestructDamageTower")) 
      {
         unitConfig.selfDestructDamageTower = ((Double)unitDict.get("selfDestructDamageTower")).floatValue();
      }

      if (unitDict.containsKey("selfDestructRange")) 
      {
         unitConfig.selfDestructRange = ((Double)unitDict.get("selfDestructRange")).floatValue();
      }

      if (unitDict.containsKey("selfDestructStepsRequired")) 
      {
         unitConfig.selfDestructStepsRequired = ((Double)unitDict.get("selfDestructStepsRequired")).intValue();
      }

      if (unitDict.containsKey("refundPercentage")) 
      {
         unitConfig.refundPercentage = ((Double)unitDict.get("refundPercentage")).floatValue();
      }

      if (unitDict.containsKey("turnsRequiredToRemove")) 
      {
         unitConfig.turnsRequiredToRemove = ((Double)unitDict.get("turnsRequiredToRemove")).intValue();
      }

      if (unitDict.containsKey("generatesResource1")) 
      {
         unitConfig.generatesResource1 = ((Double)unitDict.get("generatesResource1")).floatValue();
      }

      if (unitDict.containsKey("generatesResource2")) 
      {
         unitConfig.generatesResource2 = ((Double)unitDict.get("generatesResource2")).floatValue();
      }

      if (unitDict.containsKey("icon")) 
      {
         unitConfig.icon = unitDict.get("icon").toString();
      }

      if (unitDict.containsKey("iconxScale")) 
      {
         unitConfig.iconxScale = ((Double)unitDict.get("iconxScale")).floatValue();
      }

      if (unitDict.containsKey("iconyScale")) 
      {
         unitConfig.iconxScale = ((Double)unitDict.get("iconyScale")).floatValue();
      }

      if (!upgrade) 
      {
         unitConfig.display = unitDict.get("display").toString();
         unitConfig.shorthand = unitDict.get("shorthand").toString();
      }

      if (!upgrade && unitType != 6 && unitType != 7 && unitDict.containsKey("unitCategory")) 
      {
         unitConfig.unitCategory = ((Double)unitDict.get("unitCategory")).intValue() == 0 ? CategoryType.TOWER : CategoryType.WALKER;
      }

      if (unitDict.containsKey("upgrade")) 
      {
         SpawnUnitsSystem.UnitConfig copy = new SpawnUnitsSystem.UnitConfig(unitConfig);
         copy.upgrade = null;
         copy.upgraded = true;
         SpawnUnitsSystem.UnitConfig upgraded = processUnitInfoInPlace((Map)unitDict.get("upgrade"), unitType, copy, true);
         unitConfig.upgrade = upgraded;
      }

      return unitConfig;
   }

   public:
   static SpawnUnitsSystem.UnitConfig processUnitInfo(Map<std::string, void*> unitDict, int unitType, SpawnUnitsSystem.UnitConfig unitConfig) 
   {
      return processUnitInfoInPlace(unitDict, unitType, unitConfig, false);
   }

   public:
   static SpawnUnitsSystem.UnitConfig processUnitInfoOld(Map<std::string, void*> unitDict, int unitType, SpawnUnitsSystem.UnitConfig unitConfig) 
   {
      if (unitDict.containsKey("cost")) 
      {
         if (unitType < 3) 
         {
            unitConfig.metalCost = ((Double)unitDict.get("cost")).floatValue();
         } else 
         {
            unitConfig.foodCost = ((Double)unitDict.get("cost")).floatValue();
         }

      }

      if (unitDict.containsKey("stability")) 
      {
         unitConfig.startHealth = ((Double)unitDict.get("stability")).floatValue();
         unitConfig.maxHealth = ((Double)unitDict.get("stability")).floatValue();
         unitConfig.selfDestructDamageWalker = ((Double)unitDict.get("stability")).floatValue();
         unitConfig.selfDestructDamageTower = ((Double)unitDict.get("stability")).floatValue();
      }

      if (unitDict.containsKey("getHitRadius")) 
      {
         unitConfig.getHitRadius = ((Double)unitDict.get("getHitRadius")).floatValue();
      }

      if (unitDict.containsKey("range")) 
      {
         if (unitType == 1) 
         {
            unitConfig.shieldRange = ((Double)unitDict.get("range")).floatValue();
         } else 
         {
            unitConfig.attackRange = ((Double)unitDict.get("range")).floatValue();
         }

      }

      if (unitDict.containsKey("damage")) 
      {
         unitConfig.attackDamageWalker = ((Double)unitDict.get("damage")).floatValue();
      }

      if (unitDict.containsKey("damageI")) 
      {
         unitConfig.attackDamageWalker = ((Double)unitDict.get("damageI")).floatValue();
      }

      if (unitDict.containsKey("damageF")) 
      {
         unitConfig.attackDamageTower = ((Double)unitDict.get("damageF")).floatValue();
      }

      if (unitDict.containsKey("shieldAmount")) 
      {
         unitConfig.shieldPerUnit = ((Double)unitDict.get("shieldAmount")).floatValue();
      }

      if (unitDict.containsKey("speed")) 
      {
         unitConfig.speed = ((Double)unitDict.get("speed")).floatValue();
      }

      unitConfig.display = unitDict.get("display").toString();
      unitConfig.shorthand = unitDict.get("shorthand").toString();
      if (unitType != 6 && unitType != 7) 
      {
         unitConfig.unitCategory = unitType < 3 ? CategoryType.TOWER : CategoryType.WALKER;
      }

      return unitConfig;
   }

   public:
   static void loadSettings(Config.ConfigVariables config, Map<std::string, void*> settings, boolean workerMode, int totalTypes) 
   {
      Map<std::string, void*> timingAndReplay = (Map)settings.get("timingAndReplay");
      config.waitTimeManual = ((Double)timingAndReplay.get("waitTimeManual")).longValue();
      if (workerMode) 
      {
         config.waitTimeBotMax = ((Double)timingAndReplay.get("waitTimeBotMax")).longValue();
         config.waitTimeBotSoft = ((Double)timingAndReplay.get("waitTimeBotSoft")).longValue();
         config.replaySave = ((Double)timingAndReplay.get("replaySave")).intValue();
      } else 
      {
         config.waitTimeBotMax = ((Double)timingAndReplay.get("playWaitTimeBotMax")).longValue();
         config.waitTimeBotSoft = ((Double)timingAndReplay.get("playWaitTimeBotSoft")).longValue();
         config.replaySave = ((Double)timingAndReplay.get("playReplaySave")).intValue();
      }

      config.waitForever = (Boolean)timingAndReplay.get("waitForever");
      config.storeBotTimes = (Boolean)timingAndReplay.get("storeBotTimes");
      if (timingAndReplay.containsKey("waitTimeStartGame")) 
      {
         config.waitTimeStartGame = ((Double)timingAndReplay.get("waitTimeStartGame")).longValue();
      }

      if (timingAndReplay.containsKey("waitTimeEndGame")) 
      {
         config.waitTimeEndGame = ((Double)timingAndReplay.get("waitTimeEndGame")).longValue();
      }

      Map<std::string, void*> resources = (Map)settings.get("resources");
      config.startingHP = ((Double)resources.get("startingHP")).floatValue();
      config.startingCores = ((Double)resources.get("startingCores")).floatValue();
      config.startingBits = ((Double)resources.get("startingBits")).floatValue();
      config.coresPerRound = ((Double)resources.get("coresPerRound")).floatValue();
      config.bitsPerRound = ((Double)resources.get("bitsPerRound")).floatValue();
      config.maxBits = ((Double)resources.get("maxBits")).floatValue();
      config.roundStartBitRamp = ((Double)resources.get("roundStartBitRamp")).intValue();
      config.bitRampBitCapGrowthRate = ((Double)resources.get("bitRampBitCapGrowthRate")).floatValue();
      config.turnIntervalForBitCapSchedule = ((Double)resources.get("turnIntervalForBitCapSchedule")).intValue();
      config.turnIntervalForBitSchedule = ((Double)resources.get("turnIntervalForBitSchedule")).intValue();
      config.bitGrowthRate = ((Double)resources.get("bitGrowthRate")).floatValue();
      config.bitDecayPerRound = ((Double)resources.get("bitDecayPerRound")).floatValue();
      Map<std::string, void*> debug = (Map)settings.get("debug");
      config.printMapString = (Boolean)debug.get("printMapString");
      config.printActStrings = (Boolean)debug.get("printActStrings");
      config.printTStrings = (Boolean)debug.get("printTStrings");
      config.printHitStrings = (Boolean)debug.get("printHitStrings");
      config.printPlayerInputStrings = (Boolean)debug.get("printPlayerInputStrings");
      config.printPlayerGetHitStrings = (Boolean)debug.get("printPlayerGetHitStrings");
      config.printBotErrors = (Boolean)debug.get("printBotErrors");
      config.printBotErrors = (Boolean)debug.get("printBotErrors");
      if (settings.containsKey("seasonCompatibilityModeP1") || settings.containsKey("seasonCompatibilityModeP2")) 
      {
         config.seasonCompatibilityModeP1 = ((Double)settings.get("seasonCompatibilityModeP1")).intValue();
         config.seasonCompatibilityModeP2 = ((Double)settings.get("seasonCompatibilityModeP2")).intValue();
      }

      if (settings.containsKey("mechanics")) 
      {
         Map<std::string, void*> mechanics = (Map)settings.get("mechanics");
         ArrayList<Map<std::string, void*>> unitSettings = (ArrayList)settings.get("unitInformation");
         Map<std::string, void*>[] unitInfoOld = (Map[])unitSettings.toArray(new Map[unitSettings.size()]);

         for(int i = 0; i < unitInfoOld.length; ++i) 
         {
            Map<std::string, void*> unitDict = unitInfoOld[i];
            config.UnitInfo[i] = processUnitInfoOld(unitDict, i, config.UnitInfo[i]);
            if (i == 1) 
            {
               config.UnitInfo[i].shieldDecay = ((Double)mechanics.get("shieldDecayPerFrame")).floatValue();
            }

            if (i < 3) 
            {
               config.UnitInfo[i].turnsRequiredToRemove = ((Double)mechanics.get("destroyOwnUnitDelay")).intValue();
               if ((Boolean)mechanics.get("destroyOwnUnitsEnabled")) 
               {
                  config.UnitInfo[i].refundPercentage = ((Double)mechanics.get("destroyOwnUnitRefund")).floatValue();
               }

            }

            if (i >= 3 && i < 6) 
            {
               config.UnitInfo[i].selfDestructRange = ((Double)mechanics.get("selfDestructRadius")).floatValue() - config.UnitInfo[0].getHitRadius;
               config.UnitInfo[i].playerBreachDamage = ((Double)mechanics.get("basePlayerHealthDamage")).floatValue();
               config.UnitInfo[i].selfDestructStepsRequired = ((Double)mechanics.get("stepsRequiredSelfDestruct")).intValue();
               config.UnitInfo[i].metalForBreach = *((float*)((Double)resources.get("coresForPlayerDamage")).intValue();)
            }

         }
      } else 
      {
         Map<std::string, void*>[] unitInfoNew = (Map[])((ArrayList)settings.get("unitInformation")).toArray(new Map[totalTypes]);

         for(int i = 0; i < unitInfoNew.length; ++i) 
         {
            Map<std::string, void*> unitDict = unitInfoNew[i];
            if (unitDict != null) 
            {
               config.UnitInfo[i] = processUnitInfo(unitDict, i, config.UnitInfo[i]);
            }

         }
      }

   }

   public static HashMap<std::string, void*> getDefaultSettingsPostSeason5(Config.ConfigVariables config, int totalTypes, int rmTypeID, int upgradeTypeID) 
   {
      HashMap<std::string, void*> settings = new HashMap();
      Map<std::string, void*>[] unitInformation = new Map[totalTypes];
      HashMap<std::string, void*> TB = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[0]);
      unitInformation[0] = TB;
      HashMap<std::string, void*> TS = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[1]);
      unitInformation[1] = TS;
      int currentType = 2;
      HashMap<std::string, void*> TE = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[currentType]);
      unitInformation[currentType] = TE;
      currentType = 3;
      HashMap<std::string, void*> SI = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[currentType]);
      unitInformation[currentType] = SI;
      currentType = 4;
      HashMap<std::string, void*> SS = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[currentType]);
      unitInformation[currentType] = SS;
      currentType = 5;
      HashMap<std::string, void*> ST = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[currentType]);
      unitInformation[currentType] = ST;
      HashMap<std::string, void*> RM = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[rmTypeID]);
      unitInformation[rmTypeID] = RM;
      HashMap<std::string, void*> upgrade = SpawnUnitsSystem.UnitConfig.serializeUnitConfig(config.UnitInfo[upgradeTypeID]);
      unitInformation[upgradeTypeID] = upgrade;
      settings.put("unitInformation", unitInformation);
      HashMap<std::string, void*> timingAndReplay = new HashMap();
      timingAndReplay.put("waitTimeManual", config.waitTimeManual);
      timingAndReplay.put("waitTimeBotMax", config.waitTimeBotMax);
      timingAndReplay.put("waitTimeBotSoft", config.waitTimeBotSoft);
      timingAndReplay.put("replaySave", config.replaySave);
      timingAndReplay.put("playWaitTimeBotMax", config.waitTimeBotMax);
      timingAndReplay.put("playWaitTimeBotSoft", config.waitTimeBotSoft);
      timingAndReplay.put("playReplaySave", config.replaySave);
      timingAndReplay.put("waitForever", config.waitForever);
      timingAndReplay.put("storeBotTimes", config.storeBotTimes);
      timingAndReplay.put("waitTimeStartGame", config.waitTimeStartGame);
      timingAndReplay.put("waitTimeEndGame", config.waitTimeEndGame);
      settings.put("timingAndReplay", timingAndReplay);
      HashMap<std::string, void*> resources = new HashMap();
      resources.put("startingHP", config.startingHP);
      resources.put("startingCores", config.startingCores);
      resources.put("startingBits", config.startingBits);
      resources.put("coresPerRound", config.coresPerRound);
      resources.put("bitsPerRound", config.bitsPerRound);
      resources.put("maxBits", config.maxBits);
      resources.put("roundStartBitRamp", config.roundStartBitRamp);
      resources.put("bitRampBitCapGrowthRate", config.bitRampBitCapGrowthRate);
      resources.put("turnIntervalForBitCapSchedule", config.turnIntervalForBitCapSchedule);
      resources.put("turnIntervalForBitSchedule", config.turnIntervalForBitSchedule);
      resources.put("bitGrowthRate", config.bitGrowthRate);
      resources.put("bitDecayPerRound", config.bitDecayPerRound);
      settings.put("resources", resources);
      HashMap<std::string, void*> debug = new HashMap();
      debug.put("printMapString", config.printMapString);
      debug.put("printActStrings", config.printActStrings);
      debug.put("printTStrings", config.printTStrings);
      debug.put("printHitStrings", config.printHitStrings);
      debug.put("printPlayerInputStrings", config.printPlayerInputStrings);
      debug.put("printPlayerGetHitStrings", config.printPlayerGetHitStrings);
      debug.put("printBotErrors", config.printBotErrors);
      settings.put("debug", debug);
      settings.put("seasonCompatibilityModeP1", config.seasonCompatibilityModeP1);
      settings.put("seasonCompatibilityModeP2", config.seasonCompatibilityModeP2);
      return settings;
   }

   public static HashMap<std::string, void*> getDefaultSettingsPreSeason5(Config.ConfigVariables config, int totalTypes, int rmTypeID) 
   {
      HashMap<std::string, void*> settings = new HashMap();
      Map<std::string, void*>[] unitInformation = new Map[totalTypes];
      HashMap<std::string, void*> TB = new HashMap();
      TB.put("cost", config.UnitInfo[0].metalCost);
      TB.put("stability", config.UnitInfo[0].startHealth);
      TB.put("range", config.UnitInfo[0].attackRange);
      TB.put("damage", config.UnitInfo[0].attackDamageWalker);
      TB.put("getHitRadius", config.UnitInfo[0].getHitRadius);
      TB.put("display", config.UnitInfo[0].display);
      TB.put("shorthand", config.UnitInfo[0].shorthand);
      unitInformation[0] = TB;
      HashMap<std::string, void*> TS = new HashMap();
      TS.put("cost", config.UnitInfo[1].metalCost);
      TS.put("stability", config.UnitInfo[1].startHealth);
      TS.put("range", config.UnitInfo[1].shieldRange);
      TS.put("damage", config.UnitInfo[1].attackDamageWalker);
      TS.put("getHitRadius", config.UnitInfo[1].getHitRadius);
      TS.put("shieldAmount", config.UnitInfo[1].shieldPerUnit);
      TS.put("display", config.UnitInfo[1].display);
      TS.put("shorthand", config.UnitInfo[1].shorthand);
      unitInformation[1] = TS;
      HashMap<std::string, void*> TE = new HashMap();
      TE.put("cost", config.UnitInfo[2].metalCost);
      TE.put("stability", config.UnitInfo[2].startHealth);
      TE.put("range", config.UnitInfo[2].attackRange);
      TE.put("damage", config.UnitInfo[2].attackDamageWalker);
      TE.put("getHitRadius", config.UnitInfo[2].getHitRadius);
      TE.put("display", config.UnitInfo[2].display);
      TE.put("shorthand", config.UnitInfo[2].shorthand);
      unitInformation[2] = TE;
      HashMap<std::string, void*> SI = new HashMap();
      SI.put("cost", config.UnitInfo[3].foodCost);
      SI.put("stability", config.UnitInfo[3].startHealth);
      SI.put("range", config.UnitInfo[3].attackRange);
      SI.put("damageF", config.UnitInfo[3].attackDamageTower);
      SI.put("damageI", config.UnitInfo[3].attackDamageWalker);
      SI.put("speed", config.UnitInfo[3].speed);
      SI.put("getHitRadius", config.UnitInfo[3].getHitRadius);
      SI.put("damageToPlayer", config.UnitInfo[3].playerBreachDamage);
      SI.put("display", config.UnitInfo[3].display);
      SI.put("shorthand", config.UnitInfo[3].shorthand);
      unitInformation[3] = SI;
      HashMap<std::string, void*> SS = new HashMap();
      SS.put("cost", config.UnitInfo[4].foodCost);
      SS.put("stability", config.UnitInfo[4].startHealth);
      SS.put("range", config.UnitInfo[4].attackRange);
      SS.put("damageF", config.UnitInfo[4].attackDamageTower);
      SS.put("damageI", config.UnitInfo[4].attackDamageWalker);
      SS.put("speed", config.UnitInfo[4].speed);
      SS.put("getHitRadius", config.UnitInfo[4].getHitRadius);
      SS.put("damageToPlayer", config.UnitInfo[4].playerBreachDamage);
      SS.put("display", config.UnitInfo[4].display);
      SS.put("shorthand", config.UnitInfo[4].shorthand);
      unitInformation[4] = SS;
      HashMap<std::string, void*> ST = new HashMap();
      ST.put("cost", config.UnitInfo[5].foodCost);
      ST.put("stability", config.UnitInfo[5].startHealth);
      ST.put("range", config.UnitInfo[5].attackRange);
      ST.put("damageF", config.UnitInfo[5].attackDamageTower);
      ST.put("damageI", config.UnitInfo[5].attackDamageWalker);
      ST.put("speed", config.UnitInfo[5].speed);
      ST.put("getHitRadius", config.UnitInfo[5].getHitRadius);
      ST.put("damageToPlayer", config.UnitInfo[5].playerBreachDamage);
      ST.put("display", config.UnitInfo[5].display);
      ST.put("shorthand", config.UnitInfo[5].shorthand);
      unitInformation[5] = ST;
      HashMap<std::string, void*> RM = new HashMap();
      RM.put("display", "Remove");
      RM.put("shorthand", "RM");
      unitInformation[rmTypeID] = RM;
      settings.put("unitInformation", unitInformation);
      HashMap<std::string, void*> timingAndReplay = new HashMap();
      timingAndReplay.put("waitTimeManual", config.waitTimeManual);
      timingAndReplay.put("waitTimeBotMax", config.waitTimeBotMax);
      timingAndReplay.put("waitTimeBotSoft", config.waitTimeBotSoft);
      timingAndReplay.put("replaySave", config.replaySave);
      timingAndReplay.put("playWaitTimeBotMax", config.waitTimeBotMax);
      timingAndReplay.put("playWaitTimeBotSoft", config.waitTimeBotSoft);
      timingAndReplay.put("playReplaySave", config.replaySave);
      timingAndReplay.put("waitForever", config.waitForever);
      timingAndReplay.put("storeBotTimes", config.storeBotTimes);
      timingAndReplay.put("waitTimeStartGame", config.waitTimeStartGame);
      timingAndReplay.put("waitTimeEndGame", config.waitTimeEndGame);
      settings.put("timingAndReplay", timingAndReplay);
      HashMap<std::string, void*> resources = new HashMap();
      resources.put("startingHP", config.startingHP);
      resources.put("startingCores", config.startingCores);
      resources.put("startingBits", config.startingBits);
      resources.put("coresPerRound", config.coresPerRound);
      resources.put("bitsPerRound", config.bitsPerRound);
      resources.put("maxBits", config.maxBits);
      resources.put("roundStartBitRamp", config.roundStartBitRamp);
      resources.put("bitRampBitCapGrowthRate", config.bitRampBitCapGrowthRate);
      resources.put("turnIntervalForBitCapSchedule", config.turnIntervalForBitCapSchedule);
      resources.put("turnIntervalForBitSchedule", config.turnIntervalForBitSchedule);
      resources.put("bitGrowthRate", config.bitGrowthRate);
      resources.put("bitDecayPerRound", config.bitDecayPerRound);
      resources.put("coresForPlayerDamage", config.UnitInfo[3].playerBreachDamage);
      settings.put("resources", resources);
      HashMap<std::string, void*> mechanics = new HashMap();
      mechanics.put("selfDestructRadius", config.UnitInfo[3].selfDestructRange);
      mechanics.put("destroyOwnUnitDelay", config.UnitInfo[0].turnsRequiredToRemove);
      mechanics.put("destroyOwnUnitsEnabled", true);
      mechanics.put("destroyOwnUnitRefund", config.UnitInfo[0].refundPercentage);
      mechanics.put("shieldDecayPerFrame", config.UnitInfo[1].shieldDecay);
      mechanics.put("basePlayerHealthDamage", config.UnitInfo[3].playerBreachDamage);
      mechanics.put("damageGrowthBasedOnY", 0);
      mechanics.put("meleeMultiplier", 0);
      mechanics.put("stepsRequiredSelfDestruct", config.UnitInfo[4].selfDestructStepsRequired);
      mechanics.put("rerouteMidRound", true);
      mechanics.put("bitsCanStackOnDeployment", true);
      mechanics.put("firewallBuildTime", 0);
      settings.put("mechanics", mechanics);
      HashMap<std::string, void*> debug = new HashMap();
      debug.put("printMapString", config.printMapString);
      debug.put("printActStrings", config.printActStrings);
      debug.put("printTStrings", config.printTStrings);
      debug.put("printHitStrings", config.printHitStrings);
      debug.put("printPlayerInputStrings", config.printPlayerInputStrings);
      debug.put("printPlayerGetHitStrings", config.printPlayerGetHitStrings);
      debug.put("printBotErrors", config.printBotErrors);
      settings.put("debug", debug);
      return settings;
   }

   public:
   static std::string readFile(std::string path, Charset encoding) throws IOException 
   {
      byte encoded[] = Files.readAllBytes(Paths.get(path));
      return new std::string(encoded, encoding);
   }

   public class ConfigVariables 
   {
      public int seasonCompatibilityModeP1 = 4;
      public int seasonCompatibilityModeP2 = 4;
      public boolean printHitStrings = false;
      public boolean printBotErrors = true;
      public SpawnUnitsSystem.UnitConfig UnitInfo[];
      public unsigned int waitTimeManual = 600000;
      public unsigned int waitTimeBotMax = 10000;
      public unsigned int waitTimeBotSoft = 4000;
      public boolean waitForever = true;
      public unsigned int waitTimeStartGame = 3000;
      public unsigned int waitTimeEndGame = 3000;
      public float startingHP = 30.0F;
      public float startingCores = 40.0F;
      public float startingBits = 5.0F;
      public float coresPerRound = 5.0F;
      public float bitsPerRound = 5.0F;
      public float maxBits = 150.0F;
      public int roundStartBitRamp = 10;
      public float bitRampBitCapGrowthRate = 5.0F;
      public int turnIntervalForBitCapSchedule = 10;
      public int turnIntervalForBitSchedule = 10;
      public float bitGrowthRate = 1.0F;
      public float bitDecayPerRound = 0.25F;
      public boolean printMapString = false;
      public boolean printActStrings = false;
      public boolean printTStrings = false;
      public boolean printPlayerInputStrings = false;
      public boolean printPlayerGetHitStrings = false;
      public boolean storeBotTimes = true;
      public int replaySave = 1;

      public:
      HashMap<std::string, void*> getPlayerPerspectiveConfigString(int playerIndex, int newSeasonConfig, int totalTypes, int rmTypeID, int upgradeTypeID, int totalTypesOldConfig) 
      {
         boolean useNewConfig = playerIndex == 0 ? this.seasonCompatibilityModeP1 >= newSeasonConfig : this.seasonCompatibilityModeP2 >= newSeasonConfig;
         return useNewConfig ? Config.getDefaultSettingsPostSeason5(this, totalTypes, rmTypeID, upgradeTypeID) : Config.getDefaultSettingsPreSeason5(this, totalTypesOldConfig, rmTypeID);
      }

      public:
      ConfigVariable s(int totalTypes) 
      {
         this.UnitInfo = new SpawnUnitsSystem.UnitConfig[totalTypes];
         SpawnUnitsSystem.UnitConfig TB = new SpawnUnitsSystem.UnitConfig();
         TB.unitType = 0;
         TB.metalCost = 1.0F;
         TB.startHealth = 60.0F;
         TB.maxHealth = TB.startHealth;
         TB.getHitRadius = 0.01F;
         TB.display = "Filter";
         TB.shorthand = "FF";
         TB.unitCategory = CategoryType.TOWER;
         TB.refundPercentage = 0.75F;
         TB.turnsRequiredToRemove = 1;
         SpawnUnitsSystem.UnitConfig TBup = new SpawnUnitsSystem.UnitConfig(TB);
         TBup.upgrade = null;
         TBup.upgraded = true;
         TBup.startHealth = 120.0F;
         TBup.maxHealth = TBup.startHealth;
         TB.upgrade = TBup;
         this.UnitInfo[0] = TB;
         SpawnUnitsSystem.UnitConfig TS = new SpawnUnitsSystem.UnitConfig();
         TS.unitType = 1;
         TS.metalCost = 4.0F;
         TS.startHealth = 30.0F;
         TS.maxHealth = TS.startHealth;
         TS.shieldRange = 3.5F;
         TS.getHitRadius = 0.01F;
         TS.shieldPerUnit = 0.0F;
         TS.display = "Encryptor";
         TS.shorthand = "EF";
         TS.unitCategory = CategoryType.TOWER;
         TS.refundPercentage = 0.75F;
         TS.shieldBonusPerY = 0.0F;
         TS.turnsRequiredToRemove = 1;
         TS.shieldDecay = 0.0F;
         SpawnUnitsSystem.UnitConfig TSup = new SpawnUnitsSystem.UnitConfig(TS);
         TSup.upgrade = null;
         TSup.upgraded = true;
         TSup.shieldRange = 7.0F;
         TSup.shieldPerUnit = 4.0F;
         TS.upgrade = TSup;
         this.UnitInfo[1] = TS;
         SpawnUnitsSystem.UnitConfig TE = new SpawnUnitsSystem.UnitConfig();
         TE.unitType = 2;
         TE.metalCost = 6.0F;
         TE.startHealth = 75.0F;
         TE.maxHealth = TE.startHealth;
         TE.attackRange = 3.5F;
         TE.attackDamageWalker = 16.0F;
         TE.getHitRadius = 0.01F;
         TE.display = "Destructor";
         TE.shorthand = "DF";
         TE.unitCategory = CategoryType.TOWER;
         TE.refundPercentage = 0.75F;
         TE.turnsRequiredToRemove = 1;
         SpawnUnitsSystem.UnitConfig TEup = new SpawnUnitsSystem.UnitConfig(TE);
         TEup.upgrade = null;
         TEup.upgraded = true;
         TEup.attackDamageWalker = 32.0F;
         TE.upgrade = TEup;
         this.UnitInfo[2] = TE;
         SpawnUnitsSystem.UnitConfig SI = new SpawnUnitsSystem.UnitConfig();
         SI.unitType = 3;
         SI.foodCost = 1.0F;
         SI.startHealth = 15.0F;
         SI.maxHealth = SI.startHealth;
         SI.attackRange = 3.5F;
         SI.attackDamageTower = 2.0F;
         SI.attackDamageWalker = 2.0F;
         SI.speed = 1.0F;
         SI.getHitRadius = 0.01F;
         SI.playerBreachDamage = 1.0F;
         SI.display = "Ping";
         SI.shorthand = "PI";
         SI.unitCategory = CategoryType.WALKER;
         SI.selfDestructDamageWalker = 15.0F;
         SI.selfDestructDamageTower = 15.0F;
         SI.metalForBreach = 1.0F;
         SI.selfDestructRange = 1.5F;
         SI.selfDestructStepsRequired = 5;
         this.UnitInfo[3] = SI;
         SpawnUnitsSystem.UnitConfig SS = new SpawnUnitsSystem.UnitConfig();
         SS.unitType = 4;
         SS.foodCost = 3.0F;
         SS.startHealth = 5.0F;
         SS.maxHealth = SS.startHealth;
         SS.attackRange = 4.5F;
         SS.attackDamageTower = 8.0F;
         SS.attackDamageWalker = 8.0F;
         SS.speed = 0.5F;
         SS.getHitRadius = 0.01F;
         SS.playerBreachDamage = 1.0F;
         SS.display = "EMP";
         SS.shorthand = "EI";
         SS.unitCategory = CategoryType.WALKER;
         SS.selfDestructDamageWalker = 5.0F;
         SS.selfDestructDamageTower = 5.0F;
         SS.metalForBreach = 1.0F;
         SS.selfDestructRange = 1.5F;
         SS.selfDestructStepsRequired = 5;
         this.UnitInfo[4] = SS;
         SpawnUnitsSystem.UnitConfig ST = new SpawnUnitsSystem.UnitConfig();
         ST.unitType = 5;
         ST.foodCost = 1.0F;
         ST.startHealth = 40.0F;
         ST.maxHealth = ST.startHealth;
         ST.attackRange = 4.5F;
         ST.attackDamageWalker = 20.0F;
         ST.speed = 0.25F;
         ST.getHitRadius = 0.01F;
         ST.playerBreachDamage = 1.0F;
         ST.display = "Scrambler";
         ST.shorthand = "SI";
         ST.unitCategory = CategoryType.WALKER;
         ST.selfDestructDamageWalker = 40.0F;
         ST.selfDestructDamageTower = 40.0F;
         ST.metalForBreach = 1.0F;
         ST.selfDestructRange = 1.5F;
         ST.selfDestructStepsRequired = 5;
         this.UnitInfo[5] = ST;
         SpawnUnitsSystem.UnitConfig RM = new SpawnUnitsSystem.UnitConfig();
         RM.unitType = 6;
         RM.display = "Remove";
         RM.shorthand = "RM";
         this.UnitInfo[6] = RM;
         SpawnUnitsSystem.UnitConfig UP = new SpawnUnitsSystem.UnitConfig();
         UP.unitType = 7;
         UP.display = "Upgrade";
         UP.shorthand = "UP";
         this.UnitInfo[7] = UP;
      }

   }
};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}