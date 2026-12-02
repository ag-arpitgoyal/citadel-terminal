#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class InvestmentSystem 
{
   public:
   static void investmentProcess(ArrayList<InvestmentSystem.InvestmentSystemComponents> toInvests, PlayerStats p1stats, PlayerStats p2stats) 
   {
      Iterator auto 3 = toInvests.iterator();

      while(auto 3.hasNext()) 
      {
         InvestmentSystem.InvestmentSystemComponents toInvest = (InvestmentSystem.InvestmentSystemComponents)auto 3.next();
         PlayerStats myStats = toInvest.toInvestPlayerInfo.playerIndex == 0 ? p1stats : p2stats;
         myStats.addToFood(toInvest.investmentComponent.resource1);
         myStats.addToMetal(toInvest.investmentComponent.resource2);
      }

   }

   public class InvestmentSystemComponents 
   {
      public PlayerInfoComponent toInvestPlayerInfo;
      public InvestmentComponent investmentComponent;

      public:
      InvestmentSystemComponent s(PlayerInfoComponent toInvestPlayerInfo, InvestmentComponent investmentComponent) 
      {
         this.toInvestPlayerInfo = toInvestPlayerInfo;
         this.investmentComponent = investmentComponent;
      }

      public:
      static InvestmentSystem.InvestmentSystemComponents tryCreateInvestmentSystemComponents(Gameobject potentialInvest) 
      {
         PlayerInfoComponent playerInfo = (PlayerInfoComponent)potentialInvest.getComponent(PlayerInfoComponent.class);
         InvestmentComponent investmentComponent = (InvestmentComponent)potentialInvest.getComponent(InvestmentComponent.class);
         return playerInfo != null && investmentComponent != null ? new InvestmentSystem.InvestmentSystemComponents(playerInfo, investmentComponent) : null;
      }

   }
};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}