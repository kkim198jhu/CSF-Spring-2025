#include <iostream>
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>


struct Block {
  uint32_t tag;
  bool valid, dirty;
  uint32_t load_ts;
  uint32_t access_ts;
};

struct Set {
  int NumOfBlocks = 0;
  std::vector<Block> blocks;
 };

struct Cache {
  int NumOfSets = 0;
  bool writeA;
  bool writeT;
  bool lru;
  std::vector<Set> sets;
};

Cache setUpCache(char **argv);
Cache setUpStringCache(char **argv, Cache ourCache);

bool isValidArgs(int argc, char **argv);
bool postivePowerOfTwo(std::string n);
bool isValidStringArgs(char **argv);

int main( int argc, char **argv ) {
  // Return 1 if the command line args aren't correct
  if (!isValidArgs(argc, argv)){
    return 1;
  }

  //Sets Up the Cache
  Cache c = setUpCache(argv);
  
  return 0;
}

bool isValidArgs(int argc, char **argv) {
  //Checks that it is 7 arguements (including ./csim)
  if (argc != 7){
    return false;
  }

  //Checks that they are positive values of two
  if (!(postivePowerOfTwo(argv[1]) && postivePowerOfTwo(argv[2]) && postivePowerOfTwo(argv[3]))) {
    return false;
  }

  //Checks that it is it at least 4 bytes
  int numberOfBytes = std::atoi(argv[3]);
  if (numberOfBytes < 4){
    return false;
  }

  return isValidStringArgs(argv);
}

bool isValidStringArgs(char **argv) {
  //Checks that the argument are valid in constant time
  if (strcmp(argv[4], "write-allocate") != 0 && strcmp(argv[4], "no-write-allocate") != 0) {
    return false;
  }

  if (strcmp(argv[5], "write-through") != 0 && strcmp(argv[5], "write-back") != 0) {
    return false;
  }

  if (strcmp(argv[6], "lru") != 0 && strcmp(argv[6], "fifo") != 0) {
    return false;
  }

  //Checks the special conditions
  if (strcmp(argv[4], "no-write-allocate") != 0 && strcmp(argv[5], "wrtie-back") != 0) {
    return false;
  }

  return true;
}

bool postivePowerOfTwo(std::string n) {
  //Checks that it is all numbers
  for (int i = 0; i < int(n.length()); i++){
    if (!isdigit(n[i])){
      return false;
    }
  }

  //Checks that it is positive
  int trueN = std::stoi(n);
  if (trueN <= 0){
    return false;
  }

  //Checks that it is a power of 2
  return (trueN & (trueN - 1)) == 0;
}

Cache setUpCache(char **argv){
  int trueNumberOfSets = std::atoi(argv[1]);
  int trueNumberOfBlocks = std::atoi(argv[2]);

  //Intializes the caches
  Cache ourCache;
  std::vector<Set> ourSets;
  ourCache.NumOfSets = trueNumberOfSets;
  
  //Sets up the array list of blocks in sets
  for (int i = 0; i < trueNumberOfSets; i++) {
    Set tempSet;
    tempSet.NumOfBlocks = trueNumberOfBlocks;
    ourSets[i] = tempSet;
  }

  //Set the sets to the correct blocks
  ourCache.sets = ourSets;

  return setUpStringCache(argv, ourCache);
} 

Cache setUpStringCache(char **argv, Cache ourCache){
  //Checks if it is write-allocate else it must be the other
  
  if (strcmp (argv[4], "write-allocate") == 0) {
    ourCache.writeA = true;
  } else {
    ourCache.writeA = false;
  }

  //Checks if it is write-through else it must be the other
  if (strcmp (argv[5], "write-through") == 0) {
    ourCache.writeT = true;
  } else {
    ourCache.writeT = false;
  }

  //Checks if it is lru else it must be the other
  if (strcmp (argv[6], "lru") == 0) {
    ourCache.lru = true;
  } else {
    ourCache.lru = false;
  }

  return ourCache;
}