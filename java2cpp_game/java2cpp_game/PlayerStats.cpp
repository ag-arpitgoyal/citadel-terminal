#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>

public class PlayerStats 
{
   public int playerID;
   float totalHP;
   private int timeoutDamageTaken = 0;
   private boolean timeoutDeath = false;
   private float metal = 0.0F;
   private float food = 0.0F;
   private float foodSpent = 0.0F;
   private float foodSpoiled = 0.0F;
   private float metalSpent = 0.0F;
   public float foodSurvived = 0.0F;
   public unsigned int totalTimeSpent = 0;
   GameMain gameMain;
   public unsigned int softTimeLimit;

   public:
   PlayerStat s(GameMain gameMain, int playerID, float startHP, float startMetal, float startFood, unsigned int softTimeLimit) 
   {
      this.playerID = playerID;
      this.gameMain = gameMain;
      this.softTimeLimit = softTimeLimit;
      this.totalHP = startHP;
      this.metal = startMetal;
      this.food = startFood;
   }

   public:
   void dealDamage(float damage) 
   {
      this.totalHP -= damage;
      if (this.gameMain.configVariables.printPlayerGetHitStrings) 
      {
         int auto 10001 = this.playerID + 1;
         std::cout << "PLAYER " + auto 10001 + " HIT! NEW HP: " + this.totalHP << std::endl;
      }

   }

   public:
   void dealTimeDamage(unsigned int timeTaken) 
   {
      if (!this.gameMain.configVariables.waitForever && timeTaken > this.softTimeLimit) 
      {
         unsigned int diff = timeTaken - this.softTimeLimit;
         int dmg = *((int*)diff) / 1000;
         if (timeTaken >= this.gameMain.configVariables.waitTimeManual) 
         {
            dmg = *((int*)(this.gameMain.configVariables.startingHP) + 1.0F);
         }

         if (*((float*)dmg) >= this.gameMain.configVariables.startingHP) 
         {
            this.timeoutDeath = true;
         }

         this.dealDamage(*((float*)dmg);)
         this.timeoutDamageTaken += dmg;
         std::cout << "Player" + this.playerID + " punished because took too unsigned int. Time (ms): " + timeTaken + " Dmg: " + dmg << std::endl;
      }

   }

   public:
   void dealCrashDamage(boolean crashed) 
   {
      if (crashed) 
      {
         this.dealDamage(this.gameMain.configVariables.startingHP + 1.0F);
      }

   }

   public:
   void spoilFood(float percentageSpoil) 
   {
      float oldFood = this.food;
      this.food = (1.0F - percentageSpoil) * this.food;
      this.food = this.roundDecimals(this.food);
      this.foodSpoiled += oldFood - this.food;
      this.foodSpoiled = this.roundDecimals(this.foodSpoiled);
   }

   public:
   void addToFood(float food) 
   {
      this.food += food;
      if (food < 0.0F) 
      {
         this.foodSpent -= food;
      }

      this.food = this.roundDecimals(this.food);
   }

   public:
   void addToFood(float food, float maxFood) 
   {
      this.food += food;
      if (food < 0.0F) 
      {
         this.foodSpent -= food;
      }

      if (this.food > maxFood) 
      {
         this.food = maxFood;
      }

      this.food = this.roundDecimals(this.food);
   }

   public:
   void addToMetal(float metal) 
   {
      this.metal += metal;
      if (metal < 0.0F) 
      {
         this.metalSpent -= metal;
      }

      this.metal = this.roundDecimals(this.metal);
   }

   public:
   static PlayerStats getPlayerStatsFromID(GameMain gameMain, int id) 
   {
      if (id == gameMain.p1stats.playerID) 
      {
         return gameMain.p1stats;
      } else if (id == gameMain.p2stats.playerID) 
      {
         return gameMain.p2stats;
      } else 
      {
         throw new IllegalArgumentException("invalid id: " + id);
      }

   }

   public:
   boolean playerUseResources(float metal, float food) 
   {
      if (this.getMetal() >= metal && this.getFood() >= food) 
      {
         this.addToMetal(-1.0F * metal);
         this.addToFood(-1.0F * food);
         return true;
      } else 
      {
         return false;
      }

   }

   public:
   boolean getTimeoutDeath() 
   {
      return this.timeoutDeath;
   }

   public:
   int getTimeoutDamageTaken() 
   {
      return this.timeoutDamageTaken;
   }

   public:
   float getFood() 
   {
      return this.food;
   }

   public:
   float getMetal() 
   {
      return this.metal;
   }

   public:
   float getMetalSpent() 
   {
      return this.metalSpent;
   }

   public:
   float getFoodSpent() 
   {
      return this.foodSpent;
   }

   public:
   float getFoodSpoiled() 
   {
      return this.foodSpoiled;
   }

   public:
   void setFood(float food) 
   {
      this.food = food;
   }

   public:
   void setMetal(float metal) 
   {
      this.metal = metal;
   }

   public:
   float roundDecimals(float inp) 
   {
      return *((float*)Math.round(inp) * 10.0F) / 10.0F;
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}