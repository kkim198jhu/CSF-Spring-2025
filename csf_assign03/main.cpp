#include <iostream>
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <map>

struct Block {
  uint32_t tag;
  bool valid, dirty;
  uint32_t load_ts, access_ts;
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
  if (strcmp(argv[4], "no-write-allocate") == 0 && strcmp(argv[5], "write-back") == 0) {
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
    ourCache.sets.push_back(tempSet);
  }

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

void write_back_no_write_allocate(int numSets, int numBlocks, int numBytes, bool lru, std::string tracefile) {
  std::map<uint32_t, Block *> index;

  std::ifstream file(tracefile);
  std::string line;

  int num_index = std::log2(numSets); // Number of bits for index
  int num_offset = std::log2(numBytes) * 3; // Number of bits for offset, times 3 for changing from bytes to bits
  int factor = std::log2(numBlocks); // Associativity factor
  int num_tag = 32 - num_index - num_offset - factor; // Number of bits for tag

  int total_loads = 0;
  int total_stores = 0;
  int load_hits = 0;
  int load_misses = 0;
  int store_hits = 0;
  int store_misses = 0;
  int total_cycles = 0;

  if (file.is_open()) {
      while (std::getline(file, line)) { // Go through each line of the file
          std::istringstream iss(line); 
          std::string s;

          std::getline(iss, s, ' '); // Get first element of line (l or s), split by a space 
          if (s.c_str()[0] == 'l') { // Load
            total_loads++;

            std::getline(iss, s, ' '); // Get second element of line (memory address), split by a space 
            uint32_t memory = std::stoi(s.c_str(), 0, 16); // Get binary representation of hex

            if (index.find(memory) != index.end()) { // Cache hit
              load_hits++;
            } else { // Cache miss
              uint32_t memory_tag = memory << 2;
              memory_tag = memory_tag >> (32 - num_tag);

              uint32_t memory_index = memory << (2+num_tag);
              memory_index = memory_index >> (32 - num_index);

              Block new_block = {memory_tag, true, false};
              Block* block_ptr = &new_block;
              //blocks.push_back(new_block);
              index[memory] = block_ptr;
            }

          } else if (s.c_str()[0] == 's') { // Store
            std::getline(iss, s, ' '); // Get second element of line (memory address), split by a space 

          } else {
            std::cerr << "First element of file is not l or s" << std::endl;
          }

      }
      file.close();
  } else {
      std::cerr << "Unable to open file" << std::endl;
  }
}