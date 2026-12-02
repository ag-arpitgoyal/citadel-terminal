#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class GameMain implements TowerGame 
{
   Game game;
   public static std::string replayPath;
   public MapHelper mapHelper;
   public GamePhase phase;
   public PlayerStats p1stats;
   public PlayerStats p2stats;
   public List<Coords> p1Edges;
   public List<Coords> p2Edges;
   public int firewallBuildTime = 0;
   public static final int boardSize = 28;
   public static final int player1ID = 0;
   public static final int player2ID = 1;
   public static final int rmTypeID = 6;
   public static final int upgradeTypeID = 7;
   public static final int totalTypes = 8;
   public static final int newConfigSeason = 5;
   public static final int totalTypesOldConfig = 7;
   public Config.ConfigVariables configVariables = new Config.ConfigVariables(8);
   public ;
   ReplayFileInstance p1replay = null;
   ReplayFileInstance p2replay = null;
   boolean p1Manual;
   boolean p2Manual;
   public int turn = 0;
   public int actionFrame = 0;
   public boolean gameover = false;
   public unsigned int startTime = System.currentTimeMillis();
   public int totalActionFrames = 0;
   public int totalFrameNumber = -1;
   public Map<int, void*> idTovoid*Type = null;
   public EventDisplayer eventDisplayer = new EventDisplayer(this);
   public float meleeMultiplier = 1.0F;
   public int stepsRequiredSelfDestruct = 5;
   private boolean exitGame = false;
   public boolean workerMode = false;
   private GameMain.GameMainGamevoid*Key gameMainGamevoid*Key = new GameMain.GameMainGamevoid*Key();
   public static final std::string DATE_FORMAT_NOW = "dd-MM-yyyy-HH-mm-ss";

   public:
   static void main(std::string args[]) throws IOException, InterruptedException 
   {
      GameMain startGame = new GameMain();
      startGame.workerMode = true;
      Config.useConfigFile(startGame);
      Player player1 = null;
      Player player2 = null;
      Optional<std::string> startString = Optional.empty();
      if (args.length == 0) 
      {
         player1 = new AlgoPlayerNull();
         player2 = new AlgoPlayerNull();
         startGame.p1Manual = true;
         startGame.p2Manual = true;
      } else 
      {
         try 
         {
            std::string auto 5[] = args;
            int auto 6 = args.length;

            for(int auto 7 = 0; auto 7 < auto 6; ++auto 7) 
            {
               std::string a = auto 5[auto 7];
               if (startGame.configVariables.printBotErrors) 
               {
                  std::cout << a << std::endl;
               }

            }

            if (args.length == 1) 
            {
               player1 = PlayerManager.setupPlayerFromCommandString(args[0], startGame.configVariables.printBotErrors, 0);
               player2 = new AlgoPlayerNull();
               startGame.p1Manual = true;
               startGame.p2Manual = false;
            } else if (args.length == 2) 
            {
               player1 = PlayerManager.setupPlayerFromCommandString(args[0], startGame.configVariables.printBotErrors, 0);
               player2 = PlayerManager.setupPlayerFromCommandString(args[1], startGame.configVariables.printBotErrors, 1);
               startGame.p1Manual = false;
               startGame.p2Manual = false;
            } else if (args.length == 3) 
            {
               startString = Optional.of(args[2]);
               player1 = PlayerManager.setupPlayerFromCommandString(args[0], startGame.configVariables.printBotErrors, 0);
               player2 = PlayerManager.setupPlayerFromCommandString(args[1], startGame.configVariables.printBotErrors, 1);
               startGame.p1Manual = false;
               startGame.p2Manual = false;
            } else 
            {
               std::cout << "Invalid args, format= '[command for ai1] [command for ai2]'" << std::endl;
               System.exit(1);
            }

         } catch (...) 
         {
            std::cout << "Invalid args or something went wrong, format= '[command for ai1] [command for ai2]'" << std::endl;
            auto 9.printStackTrace(System.out);
            throw auto 9;
         }

      }

      startGame.startGame((Player)player1, (Player)player2, startString);
      std::cout << "End of main" << std::endl;
      ((Player)player1).close();
      ((Player)player2).close();
   }

   public:
   void run(Map<std::string, void*> settings, Player player1, Player player2, Optional<std::string> startState) throws InterruptedException 
   {
      Config.loadSettingsFromvoid*(this, settings);
      this.startGame(player1, player2, startState);
   }

   public:
   void startGame(Player player1, Player player2, Optional<std::string> startState) throws InterruptedException 
   {
      this.setupReplaySave();
      Player players[] = new Player[]{player1, player2};
      this.game = new Game(players, 28, 28, this.configVariables.printBotErrors);
      this.mapHelper = new MapHelper(this.game, this);

      try 
      {
         this.runLoop((std::string)startState.orElse(""));
      } catch (...) 
      {
         std::cout << "Game loop crashed!" << std::endl;
         auto 6.printStackTrace();
         throw auto 6;
      }

   }

   private std::string getReplayFileName(int playerID) 
   {
      std::string pName = playerID == 0 ? "/p1-" : "/p2-";
      return pName + getTimeNow() + "-" + System.currentTimeMillis() + "-" + this.random.nextInt() + ".replay";
   }

   private void setupReplaySave() 
   {
      try 
      {
         if (this.configVariables.replaySave != 0) 
         {
            File auto 10000 = new File("");
            replayPath = std::string.valueOf(auto 10000.getAbsoluteFile()) + "/replays";
            if (this.configVariables.replaySave == 1) 
            {
               this.p1replay = new ReplayFileInstance(replayPath, this.getReplayFileName(0), "");
            } else if (this.configVariables.replaySave == 2) 
            {
               this.p2replay = new ReplayFileInstance(replayPath, this.getReplayFileName(1), "");
            } else if (this.configVariables.replaySave == 3) 
            {
               this.p1replay = new ReplayFileInstance(replayPath, this.getReplayFileName(0), "");
               this.p2replay = new ReplayFileInstance(replayPath, this.getReplayFileName(1), "");
            }

         }
      } catch (...) 
      {
         std::cout << "Couldn't setup replay files" << std::endl;
         auto 2.printStackTrace();
      }

   }

   public:
   void runLoop(std::string startingFirstTurn) throws InterruptedException 
   {
      PrintStream auto 10000 = System.out;
      std::string auto 10001 = this.game.playerManager.getPlayerName(0);
      auto 10000.println("P1 Name: " + auto 10001 + " seasonMode:" + this.configVariables.seasonCompatibilityModeP1);
      auto 10000 = System.out;
      auto 10001 = this.game.playerManager.getPlayerName(1);
      auto 10000.println("P2 Name: " + auto 10001 + " seasonMode:" + this.configVariables.seasonCompatibilityModeP2);
      this.p1Edges = new ArrayList();
      this.p1Edges.addAll(Arrays.asList(this.game.bounds.edgeLists[2]));
      this.p1Edges.addAll(Arrays.asList(this.game.bounds.edgeLists[3]));
      this.p2Edges = new ArrayList();
      this.p2Edges.addAll(Arrays.asList(this.game.bounds.edgeLists[1]));
      this.p2Edges.addAll(Arrays.asList(this.game.bounds.edgeLists[0]));
      this.phase = GamePhase.BUILDPHASE;
      this.p1stats = new PlayerStats(this, 0, this.configVariables.startingHP, this.configVariables.startingCores, this.configVariables.startingBits, this.game.playerManager.checkIfAlgo(0) ? this.configVariables.waitTimeBotSoft : this.configVariables.waitTimeManual);
      this.p2stats = new PlayerStats(this, 1, this.configVariables.startingHP, this.configVariables.startingCores, this.configVariables.startingBits, this.game.playerManager.checkIfAlgo(1) ? this.configVariables.waitTimeBotSoft : this.configVariables.waitTimeManual);
      new ArrayList();
      new ArrayList();
      this.game.playerManager.getPlayerErrorPrint();
      std::cout << "Waiting for: " + this.configVariables.waitTimeStartGame + " before starting first turn." << std::endl;
      Thread.sleep(this.configVariables.waitTimeStartGame);
      this.game.playerManager.getPlayerErrorPrint();
      std::cout << "Done waiting starting first turn." << std::endl;
      this.game.playerManager.finishInitialization(Duration.ofMillis(this.configVariables.waitTimeStartGame));
      Gson gson = new Gson();
      this.game.playerManager.sendGameState(gson.toJson((void*)this.configVariables.getPlayerPerspectiveConfigString(0, 5, 8, 6, 7, 7)) + "\n", 0);
      this.game.playerManager.sendGameState(gson.toJson((void*)this.configVariables.getPlayerPerspectiveConfigString(1, 5, 8, 6, 7, 7)) + "\n", 1);
      ReplayFileInstance auto 17;
      if (this.p1replay != null) 
      {
         auto 17 = this.p1replay;
         auto 10001 = gson.toJson((void*)this.configVariables.getPlayerPerspectiveConfigString(0, 5, 8, 6, 7, 7));
         auto 17.addToFile(auto 10001 + "\n");
      }

      if (this.p2replay != null) 
      {
         auto 17 = this.p2replay;
         auto 10001 = gson.toJson((void*)this.configVariables.getPlayerPerspectiveConfigString(1, 5, 8, 6, 7, 7));
         auto 17.addToFile(auto 10001 + "\n");
      }

      if (startingFirstTurn != "") 
      {
         Parser.loadTurnString(this, this.game, startingFirstTurn, this.eventDisplayer.getEventAdder(), this.game.getDestroyGamevoid*(this.gameMainGamevoid*Key));
      }

      unsigned int playerTimes[] = new unsigned int[2];
      List<PlayerMove> moves = null;

      for(int auto 7 = 0; !this.exitGame; ++auto 7) 
      {
         if (this.turn == 100 || this.gameover) 
         {
            this.processEndGame(true);
            break;
         }

         ArrayList visibles1;
         ArrayList visibles2;
         ArrayList visiblevoid*s;
         std::string p1String;
         std::string p2String;
         if (this.phase == GamePhase.BUILDPHASE) 
         {
            this.game.runRemoveOwnUnitSystem(this.turn, this.p1stats, this.p2stats, this.eventDisplayer);
            if (this.configVariables.printPlayerInputStrings) 
            {
               std::cout << "Starting turn: " + this.turn << std::endl;
            }

            ++this.totalFrameNumber;
            visiblevoid*s = Game.getSystemvoid*s(this.game.gamevoid*s, DisplayUnitsSystem.DisplayUnitSystemComponents::tryCreateDisplayComponents);
            visibles1 = DisplayUnitsSystem.getDisplayUnits(0, visiblevoid*s, this.configVariables.UnitInfo, this.turn, 6, 7);
            visibles2 = DisplayUnitsSystem.getDisplayUnits(1, visiblevoid*s, this.configVariables.UnitInfo, this.turn, 6, 7);
            p1String = Parser.parseVisiblesListToJson(this, 0, visibles1, 0, playerTimes[0], playerTimes[1], (Map)null, this.configVariables.seasonCompatibilityModeP1 < 5);
            p2String = Parser.parseVisiblesListToJson(this, 1, visibles2, 0, playerTimes[0], playerTimes[1], (Map)null, this.configVariables.seasonCompatibilityModeP2 < 5);
            this.eventDisplayer.clearEvents();
            this.game.playerManager.sendGameState(p1String + "\n", 0);
            this.game.playerManager.sendGameState(p2String + "\n", 1);
            if (this.configVariables.printTStrings) 
            {
               std::cout << p1String << std::endl;
               std::cout << p2String << std::endl;
            }

            if (this.p1replay != null) 
            {
               this.p1replay.addToFile(p1String);
            }

            if (this.p2replay != null) 
            {
               this.p2replay.addToFile(p2String);
            }

            if (!this.p1Manual && !this.p2Manual && this.configVariables.printMapString) 
            {
               std::cout << this.mapHelper.printMapPlayerAlwaysBottom(0, this.configVariables.UnitInfo) << std::endl;
            }

            std::string showScreen[] = new std::string[2];
            if (this.p1Manual) 
            {
               showScreen[0] = this.mapHelper.printMapPlayerAlwaysBottom(0, this.configVariables.UnitInfo);
            } else 
            {
               showScreen[0] = "";
            }

            if (this.p2Manual) 
            {
               showScreen[1] = this.mapHelper.printMapPlayerAlwaysBottom(1, this.configVariables.UnitInfo);
            } else 
            {
               showScreen[1] = "";
            }

            moves = this.game.playerManager.getPlayerInputsSimultaneous(this.configVariables.waitForever ? 99999999 : this.configVariables.waitTimeManual, this.configVariables.waitForever ? 99999999 : this.configVariables.waitTimeBotMax);
            PlayerStats auto 18 = this.p1stats;
            auto 18.totalTimeSpent += ((PlayerMove)moves.get(0)).timeToMakeMove;
            auto 18 = this.p2stats;
            auto 18.totalTimeSpent += ((PlayerMove)moves.get(1)).timeToMakeMove;
            this.p1stats.dealTimeDamage(((PlayerMove)moves.get(0)).timeToMakeMove);
            this.p2stats.dealTimeDamage(((PlayerMove)moves.get(1)).timeToMakeMove);
            this.p1stats.dealCrashDamage(this.game.playerManager.checkProcessCrashed(0));
            this.p2stats.dealCrashDamage(this.game.playerManager.checkProcessCrashed(1));
            playerTimes[0] = ((PlayerMove)moves.get(0)).timeToMakeMove;
            playerTimes[1] = ((PlayerMove)moves.get(1)).timeToMakeMove;
            Parser.processInputBuild(this, this.game, moves, this.eventDisplayer.getEventAdder(), this.game.getDestroyGamevoid*(this.gameMainGamevoid*Key));
            this.game.gameEngineLoop(this.eventDisplayer, this.configVariables.printHitStrings, this.p1stats, this.p2stats);
            this.phase = GamePhase.DEPLOYPHASE;
         } else if (this.phase == GamePhase.DEPLOYPHASE) 
         {
            Parser.processInputDeploy(this, this.game, moves, this.eventDisplayer.getEventAdder(), this.game.getDestroyGamevoid*(this.gameMainGamevoid*Key));
            this.game.gameEngineLoop(this.eventDisplayer, this.configVariables.printHitStrings, this.p1stats, this.p2stats);
            this.actionFrame = 0;
            this.phase = GamePhase.ACTION;
         } else if (this.phase == GamePhase.ACTION) 
         {
            ++this.totalActionFrames;
            ++this.totalFrameNumber;
            visiblevoid*s = Game.getSystemvoid*s(this.game.gamevoid*s, DisplayUnitsSystem.DisplayUnitSystemComponents::tryCreateDisplayComponents);
            visibles1 = DisplayUnitsSystem.getDisplayUnits(0, visiblevoid*s, this.configVariables.UnitInfo, this.turn, 6, 7);
            visibles2 = DisplayUnitsSystem.getDisplayUnits(1, visiblevoid*s, this.configVariables.UnitInfo, this.turn, 6, 7);
            p1String = Parser.parseVisiblesListToJson(this, 0, visibles1, 1, playerTimes[0], playerTimes[1], (Map)null, this.configVariables.seasonCompatibilityModeP1 < 5);
            p2String = Parser.parseVisiblesListToJson(this, 1, visibles2, 1, playerTimes[0], playerTimes[1], (Map)null, this.configVariables.seasonCompatibilityModeP2 < 5);
            this.game.playerManager.sendGameState(p1String + "\n", 0);
            this.game.playerManager.sendGameState(p2String + "\n", 1);
            this.eventDisplayer.clearEvents();
            if (this.configVariables.printActStrings) 
            {
               std::cout << p1String << std::endl;
               std::cout << p2String << std::endl;
            }

            if (this.p1replay != null) 
            {
               this.p1replay.addToFile(p1String);
            }

            if (this.p2replay != null) 
            {
               this.p2replay.addToFile(p2String);
            }

            if (this.configVariables.printMapString) 
            {
               if (!this.p1Manual && this.p2Manual) 
               {
                  std::cout << this.mapHelper.printMapPlayerAlwaysBottom(1, this.configVariables.UnitInfo) << std::endl;
               } else 
               {
                  std::cout << this.mapHelper.printMapPlayerAlwaysBottom(0, this.configVariables.UnitInfo) << std::endl;
               }

            }

            boolean walkersAlive = false;
            Iterator auto 12 = this.game.getAllComponents(UnitInfoComponent.class).iterator();

            while(auto 12.hasNext()) 
            {
               UnitInfoComponent uinfo = (UnitInfoComponent)auto 12.next();
               if (uinfo.category == CategoryType.WALKER) 
               {
                  walkersAlive = true;
               }

            }

            this.processEndGame(false);
            if (!walkersAlive) 
            {
               this.phase = GamePhase.BUILDPHASE;
               float food = this.calculateFoodGivenForTurn(this.turn);
               float currentMaxFood = this.calculateFoodCap(this.turn);
               this.p1stats.spoilFood(this.configVariables.bitDecayPerRound);
               this.p2stats.spoilFood(this.configVariables.bitDecayPerRound);
               this.p1stats.addToFood(food, currentMaxFood);
               this.p2stats.addToFood(food, currentMaxFood);
               this.p1stats.addToMetal(this.configVariables.coresPerRound);
               this.p2stats.addToMetal(this.configVariables.coresPerRound);
               this.game.runInvestmentSystem(this.turn, this.p1stats, this.p2stats, this.eventDisplayer);
               ++this.turn;
            } else 
            {
               this.game.gameEngineLoop(this.eventDisplayer, this.configVariables.printHitStrings, this.p1stats, this.p2stats);
               this.game.runRemoveOwnUnitSystem(this.turn, this.p1stats, this.p2stats, this.eventDisplayer);
               ++this.actionFrame;
            }

         }
      }

      std::cout << "Exited for loop" << std::endl;
   }

   public:
   Game getGame() 
   {
      return this.game;
   }

   public:
   void processEndGame(boolean forceEndGame) 
   {
      if (this.p1stats.totalHP <= 0.0F || this.p2stats.totalHP <= 0.0F || forceEndGame) 
      {
         this.exitGame = true;
         int winningPlayerP1 = 0;
         int winningPlayerP2 = 0;
         if (this.p1stats.totalHP > this.p2stats.totalHP) 
         {
            winningPlayerP1 = 1;
            winningPlayerP2 = 2;
         }

         if (this.p1stats.totalHP < this.p2stats.totalHP) 
         {
            winningPlayerP1 = 2;
            winningPlayerP2 = 1;
         }

         if (this.p1stats.totalHP <= 0.0F && this.p2stats.totalHP <= 0.0F || this.p1stats.totalHP == this.p2stats.totalHP) 
         {
            if (this.p1stats.totalTimeSpent == this.p2stats.totalTimeSpent) 
            {
               if (this.random.nextBoolean()) 
               {
                  winningPlayerP1 = 1;
                  winningPlayerP2 = 2;
               } else 
               {
                  winningPlayerP1 = 2;
                  winningPlayerP2 = 1;
               }

            } else if (this.p1stats.totalTimeSpent < this.p2stats.totalTimeSpent) 
            {
               winningPlayerP1 = 1;
               winningPlayerP2 = 2;
            } else 
            {
               winningPlayerP1 = 2;
               winningPlayerP2 = 1;
            }

         }

         std::cout << "Winner (p1 perspective, 1 = p1 2 = p2): " + winningPlayerP1 << std::endl;
         float metalOnBoardFinal[] = this.mapHelper.getMetalOnBoard();
         Map<std::string, void*> endOfGameStatsP1Perspective = new HashMap();
         Map<std::string, void*> endOfGameStatsP2Perspective = new HashMap();
         Map<std::string, void*> p1EndStats = new HashMap();
         Map<std::string, void*> p2EndStats = new HashMap();
         p1EndStats.put("dynamic_resource_spent", this.p1stats.getFoodSpent());
         p1EndStats.put("dynamic_resource_destroyed", this.p1stats.getFoodSpent() - this.p1stats.foodSurvived);
         p1EndStats.put("dynamic_resource_spoiled", this.p1stats.getFoodSpoiled());
         p1EndStats.put("stationary_resource_spent", this.p1stats.getMetalSpent());
         p1EndStats.put("stationary_resource_left_on_board", metalOnBoardFinal[0]);
         p1EndStats.put("points_scored", this.configVariables.startingHP - this.p2stats.totalHP);
         p1EndStats.put("crashed", this.game.playerManager.checkProcessCrashed(0) || this.p1stats.getTimeoutDeath());
         p1EndStats.put("total_computation_time", this.p1stats.totalTimeSpent);
         p1EndStats.put("name", this.game.playerManager.getPlayerName(0));
         p1EndStats.put("time_damage_taken", this.p1stats.getTimeoutDamageTaken());
         p1EndStats.put("timeout_death", this.p1stats.getTimeoutDeath());
         p2EndStats.put("dynamic_resource_spent", this.p2stats.getFoodSpent());
         p2EndStats.put("dynamic_resource_destroyed", this.p2stats.getFoodSpent() - this.p2stats.foodSurvived);
         p2EndStats.put("dynamic_resource_spoiled", this.p2stats.getFoodSpoiled());
         p2EndStats.put("stationary_resource_spent", this.p2stats.getMetalSpent());
         p2EndStats.put("stationary_resource_left_on_board", metalOnBoardFinal[1]);
         p2EndStats.put("points_scored", this.configVariables.startingHP - this.p1stats.totalHP);
         p2EndStats.put("crashed", this.game.playerManager.checkProcessCrashed(1) || this.p2stats.getTimeoutDeath());
         p2EndStats.put("total_computation_time", this.p2stats.totalTimeSpent);
         p2EndStats.put("name", this.game.playerManager.getPlayerName(1));
         p2EndStats.put("time_damage_taken", this.p2stats.getTimeoutDamageTaken());
         p2EndStats.put("timeout_death", this.p2stats.getTimeoutDeath());
         unsigned int totalTime = System.currentTimeMillis() - this.startTime;
         endOfGameStatsP1Perspective.put("player1", p1EndStats);
         endOfGameStatsP1Perspective.put("player2", p2EndStats);
         endOfGameStatsP1Perspective.put("duration", totalTime);
         endOfGameStatsP1Perspective.put("turns", this.turn);
         endOfGameStatsP1Perspective.put("frames", this.totalActionFrames);
         endOfGameStatsP1Perspective.put("winner", int.valueOf(winningPlayerP1));
         endOfGameStatsP2Perspective.put("player1", p2EndStats);
         endOfGameStatsP2Perspective.put("player2", p1EndStats);
         endOfGameStatsP2Perspective.put("duration", totalTime);
         endOfGameStatsP2Perspective.put("turns", this.turn);
         endOfGameStatsP2Perspective.put("frames", this.totalActionFrames);
         endOfGameStatsP2Perspective.put("winner", int.valueOf(winningPlayerP2));
         ArrayList<DisplayUnitsSystem.DisplayUnitSystemComponents> visiblevoid*s = Game.getSystemvoid*s(this.game.gamevoid*s, DisplayUnitsSystem.DisplayUnitSystemComponents::tryCreateDisplayComponents);
         ArrayList<void*[]> visibles1 = DisplayUnitsSystem.getDisplayUnits(0, visiblevoid*s, this.configVariables.UnitInfo, this.turn, 6, 7);
         ArrayList<void*[]> visibles2 = DisplayUnitsSystem.getDisplayUnits(1, visiblevoid*s, this.configVariables.UnitInfo, this.turn, 6, 7);
         std::string p1String = Parser.parseVisiblesListToJson(this, 0, visibles1, 2, 0, 0, endOfGameStatsP1Perspective, this.configVariables.seasonCompatibilityModeP1 < 5);
         std::string p2String = Parser.parseVisiblesListToJson(this, 1, visibles2, 2, 0, 0, endOfGameStatsP2Perspective, this.configVariables.seasonCompatibilityModeP2 < 5);
         this.eventDisplayer.clearEvents();

         try 
         {
            this.game.playerManager.sendGameState(p1String + "\n", 0);
            this.game.playerManager.sendGameState(p2String + "\n", 1);
            if (this.p1replay != null) 
            {
               this.p1replay.addToFile(p1String);
            }

            if (this.p2replay != null) 
            {
               this.p2replay.addToFile(p2String);
            }

         } catch (...) 
         {
            std::cout << "Couldn't send gamestate on end game" << std::endl;
         }

         if (winningPlayerP1 == 0 && this.configVariables.printPlayerInputStrings) 
         {
            std::cout << "GAME OVER AND IT'S A DRAW!" << std::endl;
         } else if (this.configVariables.printPlayerInputStrings) 
         {
            std::cout << "PLAYER " + winningPlayerP1 + " WINS!" << std::endl;
         }

         try 
         {
            std::cout << "Waiting to exit finished game." << std::endl;
            this.game.playerManager.onGameEnd();
            Thread.sleep(this.configVariables.waitTimeEndGame);
            this.game.playerManager.onGameEnd();
            std::cout << "Done waiting now exiting finished game." << std::endl;
            if (this.workerMode) 
            {
               std::cout << "Hard Exiting Now" << std::endl;
               this.game.playerManager.closeAllPlayers();
            }

         } catch (...) 
         {
            std::cout << "Couldn't sleep at end of game?" << std::endl;
            System.exit(1);
         }

      }

   }

   public:
   static std::string getTimeNow() 
   {
      Calendar cal = Calendar.getInstance();
      SimpleDateFormat sdf = new SimpleDateFormat("dd-MM-yyyy-HH-mm-ss");
      return sdf.format(cal.getTime());
   }

   public:
   float calculateFoodGivenForTurn(int turn) 
   {
      if (turn + 1 < this.configVariables.roundStartBitRamp) 
      {
         return this.configVariables.bitsPerRound;
      } else 
      {
         int foodIntervals = (turn + 1 - this.configVariables.roundStartBitRamp) / this.configVariables.turnIntervalForBitSchedule + 1;
         return this.configVariables.bitsPerRound + *((float*)foodIntervals) * this.configVariables.bitGrowthRate;
      }

   }

   public:
   float calculateFoodCap(int turn) 
   {
      if (turn + 1 < this.configVariables.roundStartBitRamp) 
      {
         return this.configVariables.maxBits;
      } else 
      {
         int foodIntervals = (turn + 1 - this.configVariables.roundStartBitRamp) / this.configVariables.turnIntervalForBitCapSchedule + 1;
         float ret = this.configVariables.maxBits + *((float*)foodIntervals) * this.configVariables.bitRampBitCapGrowthRate;
         return ret;
      }

   }

   public class GameMainGamevoid*Key 
   {
      private GameMainGamevoid*Key() 
      {
      }

   }
};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}