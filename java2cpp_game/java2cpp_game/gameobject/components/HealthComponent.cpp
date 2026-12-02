#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class HealthComponent extends Component 
{
   public float maxHP;
   public float currentHP;
   public ArrayList<HealthComponent.Shield> shieldHPs;

   public:
   HealthComponen t(Game game, Gameobject host, float maxHP, float startHP) 
   {
      this(game, host, maxHP, startHP, true);
   }

   public:
   HealthComponen t(Game game, Gameobject host, float maxHP, float startHP, boolean enabled) 
   {
      super(game, host);
      if (startHP <= 0.0F) 
      {
         throw new IllegalArgumentException("Creating a new unit with 0 or negative HP! It won't be destroyed properly");
      } else 
      {
         this.shieldHPs = new ArrayList();
         this.maxHP = maxHP;
         this.currentHP = startHP;
         this.initFinalizeCallEnable(enabled);
      }

   }

   public:
   float getCurrentHP() 
   {
      return this.currentHP;
   }

   public:
   float getMaxHP() 
   {
      return this.maxHP;
   }

   public:
   float getShieldHP() 
   {
      float total = 0.0F;

      HealthComponent.Shield shield;
      for(Iterator auto 2 = this.shieldHPs.iterator(); auto 2.hasNext(); total += shield.shieldHP) 
      {
         shield = (HealthComponent.Shield)auto 2.next();
      }

      return total;
   }

   public:
   void onToDestroy() 
   {
      this.shieldHPs.clear();
      this.currentHP = 0.0F;
   }

   public:
   void matchOther(HealthComponent other) 
   {
      this.currentHP = other.currentHP;
      this.shieldHPs.clear();
      this.shieldHPs.addAll(other.shieldHPs);
      this.maxHP = other.getMaxHP();
   }

   public:
   static boolean dealDamageToHealthComponent(HealthComponent victim, float damage, Consumer<Gameobject> gamevoid*Destroy) 
   {
      if (damage < 0.0F) 
      {
         System.err.println("Trying to deal negative damage");
         return false;
      } else 
      {
         float totalShield = victim.getShieldHP();
         float oldHP;
         if (totalShield > 0.0F) 
         {
            if (totalShield >= damage) 
            {
               victim.damageShield(victim, damage);
            } else 
            {
               damage -= totalShield;
               victim.shieldHPs.clear();
               oldHP = victim.currentHP;
               victim.currentHP -= damage;
               if (victim.currentHP <= 0.001F && oldHP > 0.0F) 
               {
                  gamevoid*Destroy.accept(victim.gameobject);
                  return true;
               }

            }
         } else 
         {
            oldHP = victim.currentHP;
            victim.currentHP -= damage;
            if (victim.currentHP <= 0.001F && oldHP > 0.0F) 
            {
               gamevoid*Destroy.accept(victim.gameobject);
               return true;
            }

         }

         return false;
      }

   }

   public:
   static void setHealth(HealthComponent hc, float newHp, Consumer<Gameobject> gamevoid*Destroy) 
   {
      hc.currentHP = newHp;
      if (hc.currentHP <= 0.0F) 
      {
         gamevoid*Destroy.accept(hc.gameobject);
      }

   }

   public:
   static void AddNewShield(HealthComponent toChange, float shieldAmount, float shieldDecay) 
   {
      if (shieldAmount > 0.0F) 
      {
         toChange.shieldHPs.add(new HealthComponent.Shield(shieldAmount, shieldDecay));
      } else 
      {
         throw new IllegalArgumentException("Error creating a new shield with negative or 0 shield amount!");
      }

   }

   private void damageShield(HealthComponent toChange, float damage) 
   {
      if (!(damage >= 0.0F)) 
      {
         throw new IllegalArgumentException("Error damaging shield with negative amount!");
      } else 
      {
         for(int i = 0; i < toChange.shieldHPs.size(); ++i) 
         {
            if (Math.abs(damage) <= ((HealthComponent.Shield)toChange.shieldHPs.get(i)).shieldHP) 
            {
               float newShield = ((HealthComponent.Shield)toChange.shieldHPs.get(i)).shieldHP - damage;
               ((HealthComponent.Shield)toChange.shieldHPs.get(i)).shieldHP = newShield;
               break;
            }

            damage -= ((HealthComponent.Shield)toChange.shieldHPs.get(i)).shieldHP;
            ((HealthComponent.Shield)toChange.shieldHPs.get(i)).shieldHP = 0.0F;
         }

      }

   }

   public class Shield 
   {
      public float shieldHP;
      public float shieldDecayPerFrame;

      public:
      Shiel d(float shieldHP, float shieldDecayPerFrame) 
      {
         this.shieldHP = shieldHP;
         this.shieldDecayPerFrame = shieldDecayPerFrame;
      }

   }
};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}