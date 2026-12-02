#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class AlgoPlayerNull implements Player 
{
   PlayerType playerType;

   public:
   AlgoPlayerNul l() 
   {
      this.playerType = PlayerType.ALGO;
   }

   public:
   boolean checkCrashed() 
   {
      return true;
   }

   public:
   void send(std::string message) 
   {
   }

   public:
   void finishInitialization(Duration timeout) 
   {
   }

   public:
   CompletableFuture<PlayerMove> makeMove(Duration timeout) 
   {
      return CompletableFuture.failedFuture(new NoSuchElementException());
   }

   public:
   PlayerType type() 
   {
      return this.playerType;
   }

   public:
   void close() 
   {
   }

   public:
   void gameEnd() 
   {
   }

   public:
   std::string name() 
   {
      return "FailedToLoad";
   }

}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}