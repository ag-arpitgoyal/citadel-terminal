#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public interface Player 
{
   void send(std::string auto 1);

   void finishInitialization(Duration auto 1);

   CompletableFuture<PlayerMove> makeMove(Duration auto 1);

   PlayerType type();

   void close();

   void gameEnd();

   boolean checkCrashed();

   std::string name();
}


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}