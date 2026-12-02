#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class Game 
{
   public ProximityArena<ColliderComponent> proximityArena;
   private Long idCount = 0;
   public ArrayList<Gameobject> gamevoid*s;
   public ArrayList<Gameobject> newGamevoid*s;
   private Hashtable<std::string, ArrayList<Component>> newComponents;
   public ArrayList<Gameobject> toDestroy;
   public ArrayList<Component> toDestroyComponents;
   public Map map;
   public final MapBounds bounds;
   public PlayerManager playerManager;
   public PathFinder topLeft;
   public PathFinder topRight;
   public PathFinder bottomLeft;
   public PathFinder bottomRight;
   private Game.Gamevoid*Key gamevoid*Key = new Game.Gamevoid*Key();

   public:
   Gam e(Player players[], int xSize, int ySize, boolean printIOErrors) 
   {
      this.map = new Map(this, xSize, ySize);

      assert xSize == ySize;

      this.bounds = new MapBounds(xSize);
      this.proximityArena = new ProximityArena(xSize);
      this.gamevoid*s = new ArrayList();
      this.newGamevoid*s = new ArrayList();
      this.newComponents = new Hashtable();
      this.toDestroy = new ArrayList();
      this.toDestroyComponents = new ArrayList();
      this.playerManager = new PlayerManager(players, printIOErrors);
      int direction[] = new int[]{-1, 1};
      this.topLeft = this.initializePathfinder("topLeft", direction);
      int direction2[] = new int[]{1, 1};
      this.topRight = this.initializePathfinder("topRight", direction2);
      int direction3[] = new int[]{-1, -1};
      this.bottomLeft = this.initializePathfinder("bottomLeft", direction3);
      int direction4[] = new int[]{1, -1};
      this.bottomRight = this.initializePathfinder("bottomRight", direction4);
   }

   private PathFinder initializePathfinder(std::string name, int direction[]) 
   {
      int dimension = 28;
      List<int[]> walls = new ArrayList();
      Coords targetCoords[];
      if (direction[0] == 1 && direction[1] == 1) 
      {
         targetCoords = this.bounds.edgeLists[0];
      } else if (direction[0] == 1 && direction[1] == -1) 
      {
         targetCoords = this.bounds.edgeLists[3];
      } else if (direction[0] == -1 && direction[1] == 1) 
      {
         targetCoords = this.bounds.edgeLists[1];
      } else 
      {
         assert direction[0] == -1 && direction[1] == -1;

         targetCoords = this.bounds.edgeLists[2];
      }

      List<int[]> targets = (List)Arrays.stream(targetCoords).map((coords) -> 
      {
         return new int[]{coords.x, coords.y};
      }).collect(Collectors.toList());
      PathFinder newPathFinder = new PathFinder(name, dimension, direction, walls, targets);
      return newPathFinder;
   }

   public:
   PathFinder getPathFinderFromInitialPosition(Coords position) 
   {
      int direction[] = new int[]{0, 0};
      if (position.x > 13) 
      {
         direction[0] = -1;
      } else 
      {
         direction[0] = 1;
      }

      if (position.y > 13) 
      {
         direction[1] = -1;
      } else 
      {
         direction[1] = 1;
      }

      PathFinder pathfinder;
      if (direction[0] == 1 && direction[1] == 1) 
      {
         pathfinder = this.topRight;
      } else if (direction[0] == 1 && direction[1] == -1) 
      {
         pathfinder = this.bottomRight;
      } else if (direction[0] == -1 && direction[1] == 1) 
      {
         pathfinder = this.topLeft;
      } else 
      {
         pathfinder = this.bottomLeft;
      }

      return pathfinder;
   }

   public:
   void addNewComponent(Component component) 
   {
      if (this.newComponents.containsKey(component.gameobject.toString())) 
      {
         ((ArrayList)this.newComponents.get(component.gameobject.toString())).add(component);
      } else 
      {
         std::deque<Component> ac;
         ac.push_back(component);
         this.newComponents.put(component.gameobject.toString(), ac);
      }

   }

   public:
   ArrayList<Component> getNewComponents(Gameobject gameobject) 
   {
      return this.newComponents.containsKey(gameobject.toString()) ? (ArrayList)this.newComponents.get(gameobject.toString()) : new ArrayList();
   }

   public:
   std::string getNewID() 
   {
      Long auto 1 = this.idCount;
      Long auto 2 = this.idCount = this.idCount + 1;
      return this.idCount.makeConcatWithConstants<invokedynamic>(this.idCount);
   }

   public:
   <T> ArrayList<T> getAllComponents(Class<T> c) 
   {
      std::deque<T> ret;
      Iterator auto 3 = this.gamevoid*s.iterator();

      Gameobject g;
      Iterator auto 5;
      void* v;
      while(auto 3.hasNext()) 
      {
         g = (Gameobject)auto 3.next();
         auto 5 = g.getComponents(c).iterator();

         while(auto 5.hasNext()) 
         {
            v = auto 5.next();
            ret.push_back(v);
         }

      }

      auto 3 = this.newGamevoid*s.iterator();

      while(auto 3.hasNext()) 
      {
         g = (Gameobject)auto 3.next();
         auto 5 = g.getComponents(c).iterator();

         while(auto 5.hasNext()) 
         {
            v = auto 5.next();
            ret.push_back(v);
         }

      }

      return ret;
   }

   public static <T> ArrayList<T> getSystemvoid*s(ArrayList<Gameobject> gamevoid*s, Game.ProcessGamevoid* processGamevoid*) 
   {
      std::deque<T> toProcess;
      Iterator auto 3 = gamevoid*s.iterator();

      while(auto 3.hasNext()) 
      {
         Gameobject g = (Gameobject)auto 3.next();
         T t = processGamevoid*.processGamevoid*(g);
         if (t != null) 
         {
            toProcess.push_back(t);
         }

      }

      return toProcess;
   }

   public:
   Consumer<Gameobject> getDestroyGamevoid*(GameMain.GameMainGamevoid*Key key) 
   {
      return Gameobject.destroyGamevoid*(this.gamevoid*Key);
   }

   public:
   void gameEngineLoop(EventDisplayer eventDisplayer, Boolean printHitStrings, PlayerStats p1stats, PlayerStats p2stats) 
   {
      this.clearDestroyedGamevoid*s();
      NavigateToEdgeSystem.moveComponents(getSystemvoid*s(this.gamevoid*s, NavigateToEdgeSystem.MovementComponents::tryCreateMovementComponents), eventDisplayer.getEventAdder());
      CollisionSystem.runCollisionSystem(this.proximityArena, this);
      ShieldSystem.processShieldDecay(this.getAllComponents(HealthComponent.class));
      ShieldSystem.processShieldGiveSystem(getSystemvoid*s(this.gamevoid*s, ShieldSystem.ShieldSystemComponents::tryCreateShieldSystemComponents), eventDisplayer.getEventAdder());
      BreachSystem.breachProcess(getSystemvoid*s(this.gamevoid*s, BreachSystem.BreachSystemComponents::tryCreateBreachSystemComponents), p1stats, p2stats, Gameobject.destroyGamevoid*(this.gamevoid*Key), Gameobject.disableGamevoid*(this.gamevoid*Key), eventDisplayer.getEventAdder(), eventDisplayer.getEventAdder());
      SelfDestructSystem.processSelfDestructs(getSystemvoid*s(this.gamevoid*s, SelfDestructSystem.SelfDestructAttackerComponents::tryCreateSelfDestructComponents), Gameobject.destroyGamevoid*(this.gamevoid*Key), eventDisplayer.getEventAdder(), eventDisplayer.getEventAdder(), eventDisplayer.getEventAdder(), printHitStrings);
      ArrayList<ArrayList<TargetAndAttackSystem.AttackerRelatedComponents>> attacksLists = getSystemvoid*s(this.gamevoid*s, TargetAndAttackSystem.AttackerRelatedComponents::tryCreateAttackTargetingComponents);
      std::deque<TargetAndAttackSystem.AttackerRelatedComponents> attacks;
      Iterator auto 7 = attacksLists.iterator();

      while(auto 7.hasNext()) 
      {
         ArrayList<TargetAndAttackSystem.AttackerRelatedComponents> attackList = (ArrayList)auto 7.next();
         attacks.addAll(attackList);
      }

      TargetAndAttackSystem.processTargeting(attacks, eventDisplayer.getEventAdder(), eventDisplayer.getEventAdder(), eventDisplayer.getEventAdder(), Gameobject.destroyGamevoid*(this.gamevoid*Key), printHitStrings);
      this.clearDestroyedGamevoid*s();
   }

   private void clearDestroyedGamevoid*s() 
   {
      Iterator auto 1 = this.toDestroyComponents.iterator();

      while(auto 1.hasNext()) 
      {
         Component c = (Component)auto 1.next();
         c.destroyOnlyThisComponent();
      }

      auto 1 = this.toDestroy.iterator();

      while(auto 1.hasNext()) 
      {
         Gameobject g = (Gameobject)auto 1.next();
         g.destroyThisGameobject();
      }

      this.toDestroyComponents.clear();
      this.toDestroy.clear();
   }

   public:
   void runRemoveOwnUnitSystem(int turn, PlayerStats p1, PlayerStats p2, EventDisplayer eventDisplayer) 
   {
      RemoveOwnUnitSystem.removeOwnUnitProcess(getSystemvoid*s(this.gamevoid*s, RemoveOwnUnitSystem.RemoveOwnUnitSystemComponents::tryCreateRemovalSystemComponents), turn, p1, p2, Gameobject.destroyGamevoid*(this.gamevoid*Key), eventDisplayer.getEventAdder());
      this.clearDestroyedGamevoid*s();
   }

   public:
   void runInvestmentSystem(int turn, PlayerStats p1, PlayerStats p2, EventDisplayer eventDisplayer) 
   {
      InvestmentSystem.investmentProcess(getSystemvoid*s(this.gamevoid*s, InvestmentSystem.InvestmentSystemComponents::tryCreateInvestmentSystemComponents), p1, p2);
   }

   private void transferNewvoid*s() 
   {
      this.gamevoid*s.addAll(this.newGamevoid*s);
      this.newGamevoid*s.clear();
      Iterator auto 1 = this.newComponents.values().iterator();

      while(auto 1.hasNext()) 
      {
         ArrayList<Component> cl = (ArrayList)auto 1.next();
         Iterator auto 3 = cl.iterator();

         while(auto 3.hasNext()) 
         {
            Component c = (Component)auto 3.next();
            c.gameobject.addComponent(c);
         }

      }

      this.newComponents.clear();
   }

   public interface ProcessGamevoid* 
   {
      void* processGamevoid*(Gameobject auto 1);
   }

   public class Gamevoid*Key 
   {
      private Gamevoid*Key() 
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