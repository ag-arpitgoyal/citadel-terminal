#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public class ReplayFileInstance 
{
   boolean active = false;
   std::string replayTotal = "";
   Path filePath;

   public:
   ReplayFileInstanc e(std::string folderPath, std::string fileName, std::string startString) 
   {
      try 
      {
         File f = new File(folderPath);
         if (!f.exists() || !f.isDirectory()) 
         {
            (new File(folderPath)).mkdirs();
         }

         this.filePath = Paths.get(folderPath + fileName);
         std::deque<std::string> lines;
         lines.push_back(startString);
         Files.write(this.filePath, lines, Charset.defaultCharset(), StandardOpenOption.CREATE);
         this.active = true;
         std::cout << "Saving replay: " + std::string.valueOf(this.filePath.toAbsolutePath()) << std::endl;
      } catch (...) 
      {
         std::cout << auto 6 << std::endl;
         std::cout << "Cannot create replay file: " + folderPath + fileName << std::endl;
         this.active = false;
      }

   }

   public:
   void addToFile(std::string toAdd) 
   {
      if (this.active) 
      {
         try 
         {
            std::deque<std::string> lines;
            lines.push_back(toAdd);
            Files.write(this.filePath, lines, Charset.defaultCharset(), StandardOpenOption.APPEND);
         } catch (...) 
         {
            std::cout << auto 3 << std::endl;
         }

      }

   }

   public:
   static void removeReplaysFolder(std::string path) 
   {
      try 
      {
         FileUtils.deleteDirectory(new File(path));
      } catch (IOException auto 2) 
      {
         System.err.println("Couldn't delete replays folder!");
         auto 2.printStackTrace();
      }

   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}