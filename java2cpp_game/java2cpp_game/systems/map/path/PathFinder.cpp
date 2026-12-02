#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public final class PathFinder 
{
   private static final byte INVALID = 0;
   private static final byte OPEN = 1;
   private static final byte WALL = 2;
   private static final byte NONE = 0;
   private static final byte LEFT = 1;
   private static final byte RIGHT = 2;
   private static final byte DOWN = 3;
   private static final byte UP = 4;
   private static final int NUM_NEIGHBORS = 4;
   private static final int NEIGHBOR_X[] = new int[]{1, -1, 0, 0};
   private static final int NEIGHBOR_Y[] = new int[]{0, 0, 1, -1};
   private static final byte PARENT_DIRECTION[] = new byte[]{1, 2, 3, 4};
   private final int dimension;
   private final std::string name;
   private final int size;
   private final int direction[];
   private final List<int[]> perfectList;
   private byte status[];
   private short parentDirection[];
   private short pathlength[];
   private int idealness[];
   private int visited[];
   private boolean explored[];
   private boolean perfectLookup[];
   private CoordQueue currentQueue;
   private CoordQueue frontierQueue;
   private CoordQueue startSearchAt;
   private int searchedBestIdealness;
   private int searchedCurrPathlength;
   boolean boardInvalid;
   private CoordQueue requiresValidation;
   private CoordQueue possibleSteps;

   public:
   PathFinde r(std::string name, int dimension, int direction[], List<int[]> walls, List<int[]> perfect) 
   {
      this.name = name;
      this.dimension = dimension;
      this.size = dimension * dimension;
      this.direction = direction;
      this.perfectList = perfect;
      this.status = new byte[this.size];
      this.parentDirection = new short[this.size];
      this.pathlength = new short[this.size];
      this.idealness = new int[this.size];
      this.visited = new int[this.size];
      this.explored = new boolean[this.size];
      this.perfectLookup = new boolean[this.size];
      this.currentQueue = new CoordQueue();
      this.frontierQueue = new CoordQueue();
      this.startSearchAt = new CoordQueue();
      this.boardInvalid = true;
      this.requiresValidation = new CoordQueue();
      this.possibleSteps = new CoordQueue();

      for(int i = 0; i < dimension / 2; ++i) 
      {
         for(int j = 0; j < dimension / 2; ++j) 
         {
            if (i + j < dimension / 2 - 1) 
            {
               this.status[this.index(i, j)] = 2;
               this.status[this.index(dimension - i - 1, j)] = 2;
               this.status[this.index(dimension - i - 1, dimension - j - 1)] = 2;
               this.status[this.index(i, dimension - j - 1)] = 2;
            }

         }
      }

      Iterator auto 8;
      int coords[];
      for(auto 8 = perfect.iterator(); auto 8.hasNext(); this.idealness[this.index(coords[0], coords[1])] = int.MAX_VALUE) 
      {
         coords = (int[])auto 8.next();
         this.perfectLookup[this.index(coords[0], coords[1])] = true;
         this.status[this.index(coords[0], coords[1])] = 1;
         this.pathlength[this.index(coords[0], coords[1])] = 0;
      }

      for(auto 8 = walls.iterator(); auto 8.hasNext(); this.status[this.index(coords[0], coords[1])] = 2) 
      {
         coords = (int[])auto 8.next();
      }

   }

   public:
   void put(int targetX, int targetY) 
   {
      if (this.status[this.index(targetX, targetY)] != 2) 
      {
         this.status[this.index(targetX, targetY)] = 2;

         int cellX;
         int cellY;
         for(cellX = 0; cellX < 4; ++cellX) 
         {
            cellY = NEIGHBOR_X[cellX] + targetX;
            int neighborY = NEIGHBOR_Y[cellX] + targetY;
            if (this.status[this.index(cellY, neighborY)] == 1) 
            {
               this.currentQueue.push(cellY, neighborY);
            }

         }

         this.zero(this.explored);

         while(true) 
         {
            int i;
            int neighborX;
            int neighborY;
            boolean found;
            do 
            {
               do 
               {
                  if (!this.currentQueue.next()) 
                  {
                     return;
                  }

                  cellX = this.currentQueue.currX;
                  cellY = this.currentQueue.currY;
               } while(this.status[this.index(cellX, cellY)] == 1 && this.pathlength[this.index(cellX, cellY)] == 0);

               found = false;

               for(i = 0; i < 4; ++i) 
               {
                  neighborX = NEIGHBOR_X[i] + cellX;
                  neighborY = NEIGHBOR_Y[i] + cellY;
                  if (this.status[this.index(neighborX, neighborY)] == 1 && this.pathlength[this.index(neighborX, neighborY)] == this.pathlength[this.index(cellX, cellY)] - 1) 
                  {
                     found = true;
                     break;
                  }

               }
            } while(found);

            this.status[this.index(cellX, cellY)] = 0;

            for(i = 0; i < 4; ++i) 
            {
               neighborX = NEIGHBOR_X[i] + cellX;
               neighborY = NEIGHBOR_Y[i] + cellY;
               if (this.status[this.index(neighborX, neighborY)] == 1 && !this.explored[this.index(neighborX, neighborY)]) 
               {
                  this.explored[this.index(neighborX, neighborY)] = true;
                  this.currentQueue.push(neighborX, neighborY);
               }

            }
         }

      }
   }

   public:
   void remove(int targetX, int targetY) 
   {
      if (this.status[this.index(targetX, targetY)] == 2) 
      {
         if (this.idealness(targetX, targetY) == int.MAX_VALUE) 
         {
            this.status[this.index(targetX, targetY)] = 1;
            this.pathlength[this.index(targetX, targetY)] = 0;
            this.idealness[this.index(targetX, targetY)] = int.MAX_VALUE;
         } else 
         {
            this.status[this.index(targetX, targetY)] = 0;
         }

         if (!this.boardInvalid) 
         {
            this.boardInvalid = true;

            for(int i = 0; i < this.dimension; ++i) 
            {
               for(int j = 0; j < this.dimension; ++j) 
               {
                  if (this.status[this.index(i, j)] == 1 && this.idealness(i, j) != int.MAX_VALUE) 
                  {
                     this.status[this.index(i, j)] = 0;
                  }

               }
            }

         }

      }

   }

   private void validate(CoordQueue targets) 
   {
      while(targets.next()) 
      {
         int targetX = targets.currX;
         int targetY = targets.currY;
         if (this.status[this.index(targetX, targetY)] != 1) 
         {
            this.boardInvalid = false;
            this.idealnessSearch(targetX, targetY);
            short currentPathLength = (short)this.searchedCurrPathlength;
            this.currentQueue.drain();
            this.frontierQueue.drain();

            while(this.startSearchAt.next()) 
            {
               this.currentQueue.push(this.startSearchAt.currX, this.startSearchAt.currY);
            }

            int debug = false;
            this.zero(this.explored);

            while(this.currentQueue.size() != 0) 
            {
               label53:
               while(true) 
               {
                  int cellX;
                  int cellY;
                  int cellIndex;
                  do 
                  {
                     if (!this.currentQueue.next()) 
                     {
                        break label53;
                     }

                     cellX = this.currentQueue.currX;
                     cellY = this.currentQueue.currY;
                     cellIndex = this.index(cellX, cellY);
                  } while(this.status[cellIndex] == 1 && this.pathlength[cellIndex] < currentPathLength);

                  this.idealness[cellIndex] = this.searchedBestIdealness;
                  this.status[cellIndex] = 1;
                  this.pathlength[cellIndex] = currentPathLength;
                  if (cellIndex == this.index(targetX, targetY)) 
                  {
                     this.currentQueue.drain();
                     this.frontierQueue.drain();
                     break;
                  }

                  short mask = this.parentDirection[this.index(cellX, cellY)];
                  if (isDirectionInMap(mask, (short)1)) 
                  {
                     this.handleParent(cellX - 1, cellY);
                  }

                  if (isDirectionInMap(mask, (short)4)) 
                  {
                     this.handleParent(cellX, cellY + 1);
                  }

                  if (isDirectionInMap(mask, (short)2)) 
                  {
                     this.handleParent(cellX + 1, cellY);
                  }

                  if (isDirectionInMap(mask, (short)3)) 
                  {
                     this.handleParent(cellX, cellY - 1);
                  }

               }

               ++currentPathLength;
               this.swapQueues();
            }

         }
      }

   }

   private void handleParent(int x, int y) 
   {
      if (!this.explored[this.index(x, y)]) 
      {
         this.explored[this.index(x, y)] = true;
         this.frontierQueue.push(x, y);
      }

   }

   private int idealness(int x, int y) 
   {
      if (this.perfectLookup[this.index(x, y)]) 
      {
         return int.MAX_VALUE;
      } else 
      {
         int xIdealness;
         if (this.direction[0] == 1) 
         {
            xIdealness = x;
         } else 
         {
            xIdealness = this.dimension - x - 1;
         }

         int yIdealness;
         if (this.direction[1] == 1) 
         {
            yIdealness = y;
         } else 
         {
            yIdealness = this.dimension - y - 1;
         }

         assert (xIdealness & -65536) == 0;

         assert (yIdealness & -65536) == 0;

         return yIdealness << 16 | xIdealness;
      }

   }

   private void extractIdealnessCoords(int idealness, CoordQueue into) 
   {
      if (idealness == int.MAX_VALUE) 
      {
         Iterator auto 3 = this.perfectList.iterator();

         while(auto 3.hasNext()) 
         {
            int coords[] = (int[])auto 3.next();
            into.push(coords[0], coords[1]);
         }

      } else 
      {
         int xIdealness = idealness & '\uffff';
         int yIdealness = (idealness & -65536) >> 16;
         int x;
         if (this.direction[0] == 1) 
         {
            x = xIdealness;
         } else 
         {
            x = this.dimension - xIdealness;
         }

         int y;
         if (this.direction[1] == 1) 
         {
            y = yIdealness;
         } else 
         {
            y = this.dimension - yIdealness;
         }

         into.push(x, y);
      }

   }

   private int getMinDistanceFromIdealness(int idealness, int x, int y) 
   {
      CoordQueue targets = new CoordQueue();
      this.extractIdealnessCoords(idealness, targets);
      int debugx = false;
      int debugy = false;
      int bestDistance = int.MAX_VALUE;
      int numTargets = targets.size();

      for(int i = 0; i < numTargets; ++i) 
      {
         targets.next();
         int distance = Math.abs(targets.currX - x) + Math.abs(targets.currY - y);
         if (distance < bestDistance) 
         {
            int debugx = targets.currX;
            int debugy = targets.currY;
            bestDistance = distance;
         }

         targets.push(targets.currX, targets.currY);
      }

      return bestDistance;
   }

   private void idealnessSearch(int targetX, int targetY) 
   {
      this.zero(this.explored);
      this.zero(this.visited);
      this.zero(this.parentDirection);
      this.startSearchAt.drain();
      this.searchedBestIdealness = int.MIN_VALUE;
      this.searchedCurrPathlength = 0;
      this.currentQueue.push(targetX, targetY);
      this.explored[this.index(targetX, targetY)] = true;
      int distanceExplored = 0;
      int currentBest = int.MAX_VALUE;
      boolean openFound = false;
      this.visited[this.index(targetX, targetY)] = 0;

      while(this.currentQueue.size() != 0) 
      {
         while(true) 
         {
            int cellX;
            int cellY;
            int currentIdealness;
            while(true) 
            {
               if (!this.currentQueue.next()) 
               {
                  ++distanceExplored;
                  this.swapQueues();
               } else 
               {
                  cellX = this.currentQueue.currX;
                  cellY = this.currentQueue.currY;
                  currentIdealness = this.idealness[this.index(cellX, cellY)];
                  if (!openFound) 
                  {
                     break;
                  }

                  if (this.status[this.index(cellX, cellY)] == 0) 
                  {
                     if (this.getMinDistanceFromIdealness(this.searchedBestIdealness, cellX, cellY) + distanceExplored >= currentBest) 
                     {
                        continue;
                     }

                     break;
                  } else if (this.status[this.index(cellX, cellY)] != 1 || this.pathlength[this.index(cellX, cellY)] + distanceExplored <= currentBest) 
                  {
                     break;
                  }

               }
            }

            int cellIdealness;
            if (this.status[this.index(cellX, cellY)] == 1) 
            {
               int currentPathlength = this.pathlength[this.index(cellX, cellY)];
               if (openFound && distanceExplored + currentPathlength >= currentBest) 
               {
                  if (distanceExplored + currentPathlength == currentBest) 
                  {
                     this.startSearchAt.push(cellX, cellY);
                  }

               } else 
               {
                  openFound = true;
                  this.searchedBestIdealness = currentIdealness;
                  this.startSearchAt.drain();
                  this.startSearchAt.push(cellX, cellY);
                  this.searchedCurrPathlength = currentPathlength;
                  currentBest = currentPathlength + distanceExplored;
               }

            } else 
            {
               for(cellIdealness = 0; cellIdealness < 4; ++cellIdealness) 
               {
                  int neighborX = NEIGHBOR_X[cellIdealness] + cellX;
                  int neighborY = NEIGHBOR_Y[cellIdealness] + cellY;
                  if (distanceExplored < this.visited[this.index(neighborX, neighborY)] && this.status[this.index(neighborX, neighborY)] != 2) 
                  {
                     this.parentDirection[this.index(neighborX, neighborY)] = addDirectionToMask(this.parentDirection[this.index(neighborX, neighborY)], PARENT_DIRECTION[cellIdealness]);
                     this.visited[this.index(neighborX, neighborY)] = distanceExplored + 1;
                  }

                  if (!this.explored[this.index(neighborX, neighborY)] && this.status[this.index(neighborX, neighborY)] != 2) 
                  {
                     this.frontierQueue.push(neighborX, neighborY);
                     this.explored[this.index(neighborX, neighborY)] = true;
                  }

               }
            }

            if (!openFound) 
            {
               cellIdealness = this.idealness(cellX, cellY);
               if (cellIdealness > this.searchedBestIdealness) 
               {
                  this.startSearchAt.drain();
                  this.startSearchAt.push(cellX, cellY);
                  this.searchedBestIdealness = cellIdealness;
               } else if (cellIdealness == this.searchedBestIdealness) 
               {
                  this.startSearchAt.push(cellX, cellY);
               }

            }
         }

      }

   }

   public:
   int index(int x, int y) 
   {
      return x >= 0 && y >= 0 && y < this.dimension && x < this.dimension ? y * this.dimension + x : 0;
   }

   private void swapQueues() 
   {
      CoordQueue temp = this.currentQueue;
      this.currentQueue = this.frontierQueue;
      this.frontierQueue = temp;
   }

   private void zero(boolean arr[]) 
   {
      for(int i = 0; i < arr.length; ++i) 
      {
         arr[i] = false;
      }

   }

   private void zero(int arr[]) 
   {
      for(int i = 0; i < arr.length; ++i) 
      {
         arr[i] = int.MAX_VALUE;
      }

   }

   private void zero(short arr[]) 
   {
      for(int i = 0; i < arr.length; ++i) 
      {
         arr[i] = 0;
      }

   }

   public:
   int getStep[](int unitX, int unitY, int prevdirection) 
   {
      int SPAWNED = 0;
      int HORIZONTAL = 1;
      int VERTICAL = 2;
      this.requiresValidation.drain();
      this.possibleSteps.drain();
      this.requiresValidation.push(unitX, unitY);
      this.possibleSteps.push(unitX, unitY);

      int bestPathLength;
      int numPossibleSteps;
      int i;
      for(bestPathLength = 0; bestPathLength < 4; ++bestPathLength) 
      {
         numPossibleSteps = NEIGHBOR_X[bestPathLength] + unitX;
         i = NEIGHBOR_Y[bestPathLength] + unitY;
         if (this.status[this.index(numPossibleSteps, i)] == 0) 
         {
            this.requiresValidation.push(numPossibleSteps, i);
         }

         if (this.status[this.index(numPossibleSteps, i)] != 2) 
         {
            this.possibleSteps.push(numPossibleSteps, i);
         }

      }

      this.validate(this.requiresValidation);
      bestPathLength = int.MAX_VALUE;
      numPossibleSteps = this.possibleSteps.size();

      int stepX;
      int stepY;
      for(i = 0; i < numPossibleSteps; ++i) 
      {
         this.possibleSteps.next();
         stepX = this.possibleSteps.currX;
         stepY = this.possibleSteps.currY;
         if (this.pathlength[this.index(stepX, stepY)] <= bestPathLength) 
         {
            bestPathLength = this.pathlength[this.index(stepX, stepY)];
            this.possibleSteps.push(stepX, stepY);
         }

      }

      numPossibleSteps = this.possibleSteps.size();

      for(i = 0; i < numPossibleSteps; ++i) 
      {
         this.possibleSteps.next();
         stepX = this.possibleSteps.currX;
         stepY = this.possibleSteps.currY;
         if (this.pathlength[this.index(stepX, stepY)] == bestPathLength) 
         {
            this.possibleSteps.push(stepX, stepY);
         }

      }

      if (this.possibleSteps.size() > 1) 
      {
         numPossibleSteps = this.possibleSteps.size();

         for(i = 0; i < numPossibleSteps; ++i) 
         {
            this.possibleSteps.next();
            stepX = this.possibleSteps.currX;
            stepY = this.possibleSteps.currY;
            if ((prevdirection != VERTICAL || stepX != unitX) && (prevdirection != HORIZONTAL || stepY != unitY) && (prevdirection != SPAWNED || stepY != unitY)) 
            {
               this.possibleSteps.push(stepX, stepY);
            }

         }
      }

      if (this.possibleSteps.size() > 1) 
      {
         numPossibleSteps = this.possibleSteps.size();

         for(i = 0; i < numPossibleSteps; ++i) 
         {
            this.possibleSteps.next();
            stepX = this.possibleSteps.currX;
            stepY = this.possibleSteps.currY;
            if (this.direction[0] + unitX == stepX || this.direction[1] + unitY == stepY) 
            {
               this.possibleSteps.push(stepX, stepY);
            }

         }
      }

      this.possibleSteps.next();
      int result[] = new int[]{this.possibleSteps.currX, this.possibleSteps.currY};
      return result;
   }

   public:
   std::string justifyFormat(int n, int width) 
   {
      std::stringBuilder builder = new std::stringBuilder();
      std::string nAsString = int.toString(n);

      for(int i = 0; i < width - nAsString.length(); ++i) 
      {
         builder.append(' ');
      }

      builder.append(nAsString);
      return builder.toString();
   }

   public:
   void drawMap() 
   {
      int auto 10001 = this.direction[0];
      std::cout << "direction=(" + auto 10001 + ", " + this.direction[1] + ") name=" + this.name << std::endl;
      std::string WALL_TEXT = " []";
      std::string INVALID_TEXT = "   ";

      int i;
      for(i = this.dimension - 1; i >= 0; --i) 
      {
         std::cout << this.justifyFormat(i, 3);

         for(int j = 0; j < this.dimension; ++j) 
         {
            if (this.status[this.index(j, i)] == 2) 
            {
               std::cout << WALL_TEXT;
            } else if (this.status[this.index(j, i)] == 0) 
            {
               std::cout << INVALID_TEXT;
            } else 
            {
               std::cout << this.justifyFormat(this.pathlength[this.index(j, i)], 3);
            }

         }

         System.out.println();
      }

      std::cout << "   ";

      for(i = 0; i < this.dimension; ++i) 
      {
         std::cout << this.justifyFormat(i, 3);
      }

      System.out.println();
   }

   private static short addDirectionToMask(short currentMask, byte newDirection) 
   {
      int i;
      for(i = 0; i < 4 && (currentMask & 7 << i * 3) != 0; ++i) 
      {
      }

      assert i < 4;

      return (short)(currentMask | newDirection << i * 3);
   }

   private static byte getDirectionFromMask(short mask, int index) 
   {
      return (byte)((mask & 7 << index * 3) >> index * 3);
   }

   private static boolean isDirectionInMap(short mask, short direction) 
   {
      for(int i = 0; i < 4; ++i) 
      {
         if (getDirectionFromMask(mask, i) == direction) 
         {
            return true;
         }

      }

      return false;
   }

   public:
   static void directionMaskTest() 
   {
      short mask = 0;
      short mask = addDirectionToMask(mask, (byte)4);
      mask = addDirectionToMask(mask, (byte)3);
      mask = addDirectionToMask(mask, (byte)0);
      mask = addDirectionToMask(mask, (byte)1);

      assert getDirectionFromMask(mask, 0) == 4;

      assert getDirectionFromMask(mask, 1) == 3;

      assert getDirectionFromMask(mask, 2) == 1;

      assert getDirectionFromMask(mask, 3) == 0;

   }

   private void printForTopRight(std::string message, boolean drawmap) 
   {
      if (this.direction[0] == 1 && this.direction[1] == 1) 
      {
         std::cout << message << std::endl;
         if (drawmap) 
         {
            this.drawMap();
         }

      }

   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}