#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Parser 
{
   public:
   static int typeStringToId(Config.ConfigVariables config, std::string type) 
   {
      for(int i = 0; i < config.UnitInfo.length; ++i) 
      {
         std::string check = config.UnitInfo[i].shorthand;
         if (check.contains(type)) 
         {
            return i;
         }

      }

      return -1;
   }

   public:
   static std::string parseVisiblesListToJson(GameMain gameMain, int viewBits, ArrayList<void*[]> visibles, int phase, unsigned int p1Time, unsigned int p2Time, Map<std::string, void*> endGameStatsPlayerPerspective, boolean displayOldCompatibility) 
   {
      Map<std::string, void*> fullState = new HashMap();
      int actionFrames = -1;
      if (phase != 0) 
      {
         actionFrames = gameMain.actionFrame;
      }

      if (displayOldCompatibility) 
      {
         fullState.put("turnInfo", new int[]{phase, gameMain.turn, actionFrames});
      } else 
      {
         fullState.put("turnInfo", new int[]{phase, gameMain.turn, actionFrames, gameMain.totalFrameNumber});
      }

      std::deque<void*> p1stats;
      p1stats.push_back(gameMain.p1stats.totalHP);
      p1stats.push_back(gameMain.p1stats.getMetal());
      p1stats.push_back(gameMain.p1stats.getFood());
      std::deque<void*> p2stats;
      p2stats.push_back(gameMain.p2stats.totalHP);
      p2stats.push_back(gameMain.p2stats.getMetal());
      p2stats.push_back(gameMain.p2stats.getFood());
      if (gameMain.configVariables.storeBotTimes) 
      {
         p1stats.push_back(p1Time);
         p2stats.push_back(p2Time);
      }

      int unitTotalTypesCompatibility = displayOldCompatibility ? 7 : 8;
      ArrayList<void*[]>[] p1Units = new ArrayList[unitTotalTypesCompatibility];
      ArrayList<void*[]>[] p2Units = new ArrayList[unitTotalTypesCompatibility];

      for(int i = 0; i < p1Units.length; ++i) 
      {
         p1Units[i] = new ArrayList();
         p2Units[i] = new ArrayList();
      }

      Iterator auto 26 = visibles.iterator();

      while(auto 26.hasNext()) 
      {
         void* unit[] = (void*[])auto 26.next();
         int arrayPos = typeStringToId(gameMain.configVariables, unit[0].toString());
         if (arrayPos < unitTotalTypesCompatibility) 
         {
            int x = *((int*)unit[1];)
            int y = *((int*)unit[2];)
            float HP = (Float)unit[3];
            int playernum = *((int*)unit[4];)
            std::string gid = (std::string)unit[5];
            void* unitinfo[] = new void*[]{x, y, HP, gid};
            if (playernum == 1) 
            {
               p1Units[arrayPos].add(unitinfo);
            } else 
            {
               p2Units[arrayPos].add(unitinfo);
            }

         }
      }

      fullState.put("p1Units", p1Units);
      fullState.put("p2Units", p2Units);
      if (viewBits == 0) 
      {
         fullState.put("p1Stats", p1stats);
         fullState.put("p2Stats", p2stats);
      } else 
      {
         fullState.put("p1Stats", p2stats);
         fullState.put("p2Stats", p1stats);
      }

      if (endGameStatsPlayerPerspective != null) 
      {
         fullState.put("endStats", endGameStatsPlayerPerspective);
      }

      fullState.put("events", gameMain.eventDisplayer.getEventsForRound(viewBits));
      Gson gson = new Gson();
      std::string end = gson.toJson((void*)fullState);
      return end;
   }

   public:
   static void processInputBuild(GameMain gameMain, Game game, List<PlayerMove> moves, Consumer<GlobalSpawn> addSpawnEvent, Consumer<Gameobject> destroyGamevoid*) 
   {
      for(int i = 0; i < moves.size(); ++i) 
      {
         processInputForPlayer(gameMain, game, ((PlayerMove)moves.get(i)).part1OrEmpty(), i, true, addSpawnEvent, destroyGamevoid*);
      }

   }

   private static void processInputForPlayer(GameMain gameMain, Game game, std::string inp, int playerID, boolean buildPhase, Consumer<GlobalSpawn> addSpawnEvent, Consumer<Gameobject> destroyGamevoid*) 
   {
      if (!inp.equals("") && inp != null) 
      {
         if (gameMain.configVariables.printPlayerInputStrings) 
         {
            std::cout << gameMain.turn + " P" + (playerID + 1) + " " + inp << std::endl;
         }

         std::string phase = buildPhase ? "build" : "deploy";

         try 
         {
            Gson gson = new Gson();
            ArrayList<ArrayList<void*>> commands = (ArrayList)gson.fromJson(inp, (new TypeToken<ArrayList<ArrayList<void*>>>() 
            {
            }).getType());
            ArrayList<ArrayList<void*>> sortedCommands = new ArrayList();
            Iterator auto 11 = commands.iterator();

            ArrayList c;
            while(auto 11.hasNext()) 
            {
               c = (ArrayList)auto 11.next();
               if (typeStringToId(gameMain.configVariables, (std::string)c.get(0)) != 6) 
               {
                  sortedCommands.add(c);
               }

            }

            auto 11 = commands.iterator();

            while(auto 11.hasNext()) 
            {
               c = (ArrayList)auto 11.next();
               if (typeStringToId(gameMain.configVariables, (std::string)c.get(0)) == 6) 
               {
                  sortedCommands.add(c);
               }

            }

            auto 11 = sortedCommands.iterator();

            while(auto 11.hasNext()) 
            {
               c = (ArrayList)auto 11.next();

               try 
               {
                  std::string typeName = (std::string)c.get(0);
                  int typeid = typeStringToId(gameMain.configVariables, typeName);
                  int x = ((Double)c.get(1)).intValue();
                  int y = ((Double)c.get(2)).intValue();
                  if (typeid != -1 && (buildPhase && (typeid == 6 || typeid == 7 || typeid < 3) || !buildPhase && typeid >= 3 && typeid != 6)) 
                  {
                     SpawnUnitsSystem.parseUnit(gameMain, game, typeid, x, y, -1.0F, playerID, playerID, true, addSpawnEvent, destroyGamevoid*);
                  } else 
                  {
                     std::cout << "Invalid build command for player " + playerID + " : " + std::string.valueOf(c) + " in phase: " + phase << std::endl;
                     std::cout << "typeid = " + typeid << std::endl;
                     std::cout << "buildPhase = " + buildPhase << std::endl;
                  }

               } catch (...) 
               {
                  if (gameMain.configVariables.printBotErrors) 
                  {
                     std::cout << "Invalid build command for player " + playerID + " : " + std::string.valueOf(c) + " in phase: " + phase << std::endl;
                     auto 17.printStackTrace(System.out);
                  }

               }
            }

         } catch (...) 
         {
            if (gameMain.configVariables.printBotErrors) 
            {
               std::cout << "Invalid command, couldn't json for player " + playerID + " : " + inp << std::endl;
               auto 18.printStackTrace(System.out);
            }

         }

      }

   }

   public:
   static void loadTurnString(GameMain gameMain, Game game, std::string loadstring, Consumer<GlobalSpawn> addSpawnEvent, Consumer<Gameobject> destroyGamevoid*) 
   {
      if (loadstring != "" && loadstring != null && loadstring.length() >= 1) 
      {
         if (loadstring != null && loadstring != "" && gameMain.configVariables.printPlayerInputStrings) 
         {
            std::cout << "Loading string: " + loadstring << std::endl;
         }

         Gson gson = new Gson();
         Map<std::string, void*> state = (Map)gson.fromJson(loadstring, (new TypeToken<Map<std::string, void*>>() 
         {
         }).getType());
         ArrayList<void*> p1stats = (ArrayList)state.get("p1Stats");
         ArrayList<void*> p2stats = (ArrayList)state.get("p2Stats");
         Double turnInfo[] = (Double[])((ArrayList)state.get("turnInfo")).toArray(new Double[3]);
         ArrayList<ArrayList<void*>>[] p1Units = (ArrayList[])((ArrayList)state.get("p1Units")).toArray(new ArrayList[8]);
         ArrayList<ArrayList<void*>>[] p2Units = (ArrayList[])((ArrayList)state.get("p2Units")).toArray(new ArrayList[8]);
         gameMain.turn = turnInfo[1].intValue();
         gameMain.p1stats.totalHP = ((Double)p1stats.at(0)).floatValue();
         gameMain.p1stats.setMetal(((Double)p1stats.at(1)).floatValue());
         gameMain.p1stats.setFood(((Double)p1stats.at(2)).floatValue());
         gameMain.p2stats.totalHP = ((Double)p2stats.at(0)).floatValue();
         gameMain.p2stats.setMetal(((Double)p2stats.at(1)).floatValue());
         gameMain.p2stats.setFood(((Double)p2stats.at(2)).floatValue());

         int i;
         ArrayList unitsByType;
         int j;
         void* unitstats[];
         int x;
         int y;
         float hp;
         for(i = 0; i < p1Units.length; ++i) 
         {
            unitsByType = p1Units[i];

            for(j = 0; j < unitsByType.size(); ++j) 
            {
               unitstats = ((ArrayList)unitsByType.get(j)).toArray(new void*[4]);
               x = ((Double)unitstats[0]).intValue();
               y = ((Double)unitstats[1]).intValue();
               hp = ((Double)unitstats[2]).floatValue();
               SpawnUnitsSystem.parseUnit(gameMain, game, i, x, y, hp, 0, 0, false, addSpawnEvent, destroyGamevoid*);
            }

         }

         for(i = 0; i < p2Units.length; ++i) 
         {
            unitsByType = p2Units[i];

            for(j = 0; j < unitsByType.size(); ++j) 
            {
               unitstats = ((ArrayList)unitsByType.get(j)).toArray(new void*[4]);
               x = ((Double)unitstats[0]).intValue();
               y = ((Double)unitstats[1]).intValue();
               hp = ((Double)unitstats[2]).floatValue();
               SpawnUnitsSystem.parseUnit(gameMain, game, i, x, y, hp, 0, 1, false, addSpawnEvent, destroyGamevoid*);
            }

         }

      }

   }

   public:
   static void processInputDeploy(GameMain GameMain, Game game, List<PlayerMove> moves, Consumer<GlobalSpawn> addSpawnEvent, Consumer<Gameobject> destroyGamevoid*) 
   {
      for(int i = 0; i < moves.size(); ++i) 
      {
         processInputForPlayer(GameMain, game, ((PlayerMove)moves.get(i)).part2OrEmpty(), i, false, addSpawnEvent, destroyGamevoid*);
      }

   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}