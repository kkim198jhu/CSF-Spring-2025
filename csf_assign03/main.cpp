#include <iostream>
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <map>
#include <queue>
#include <list>
#include <algorithm>

struct Block {
  uint32_t tag;
  bool valid, dirty;
};

struct Set {
  int currentNumBlocks = 0;
  std::vector<Block> blocks;
  std::queue<Block> fifoQueue;
  std::list<Block> lruLinkedList;
 };

struct Cache {
  int MaxNumOfSets = 0;
  int MaxNumBlocks = 0;
  int currentNumSets = 0;
  bool writeA;
  bool writeT;
  bool lru;
  std::map<uint32_t, Set *> index_set;
  std::map<uint32_t, Block *> memory_block;
};

Cache setUpCache(char **argv);
Cache setUpStringCache(char **argv, Cache ourCache);

bool isValidArgs(int argc, char **argv);
bool postivePowerOfTwo(std::string n);
bool isValidStringArgs(char **argv);

bool shouldEvict(Set s, Block b);
void fifoEvict (Set s);
void updateFIFO (Cache c, Set s, Block b);
void lruEvict (Set s);
void writeLRU (Set s, Block b);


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
  ourCache.MaxNumOfSets = trueNumberOfSets;
  
  //Sets up the array list of blocks in sets
  for (int i = 0; i < trueNumberOfSets; i++) {
    Set tempSet;
    tempSet.MaxNumBlocks = trueNumberOfBlocks;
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

void write_back_no_write_allocate(int numSets, int numBlocks, int numBytes, bool lru, std::string tracefile, Cache cache) {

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

          if (cache.memory_block.find(memory) != cache.memory_block.end()) { // Cache hit
            load_hits++;
          } else { // Cache miss
            uint32_t memory_tag = memory << 2;
            memory_tag = memory_tag >> (32 - num_tag);

            uint32_t memory_index = memory << (2+num_tag);
            memory_index = memory_index >> (32 - num_index);
            if (cache.index_set.find(memory_index) != cache.index_set.end()) { // New index
              std::vector<Block> new_blocks;
              Set new_set = {0, new_blocks}; // Crete a new set for new index
              Set* set_ptr = &new_set;
              cache.index_set[memory_index] = set_ptr;
              cache.currentNumSets++;
            }

            Block new_block = {memory_tag, true, false}; // Create new block for new tag
            Block* block_ptr = &new_block;
            Set existed_set = *cache.index_set[memory_index];
            existed_set.blocks.push_back(new_block);
            existed_set.currentNumBlocks++;
            cache.memory_block[memory] = block_ptr;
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

void updateFIFO (Set s, Block b) {
  // If the FIFO isn't full then add to it
  if (!shouldEvict(s, b)){
    s.fifoQueue.push(b);
    s.currentNumBlocks++;

  // Cause it to evict if otherwise
  } else {
    fifoEvict(s);
  }
}

void fifoEvict (Set s) {
  //Finds the block to remove
  Block removedBlock = s.fifoQueue.front();
  s.fifoQueue.pop();

  //Removes this same block
  s.blocks.erase(std::find(s.blocks.begin(), s.blocks.end(), removedBlock));
}

void readLRU (Set s, Block b) {
  // Moves it to the front of the list
  s.lruLinkedList.remove(b);
  s.lruLinkedList.push_front(b);
}

void writeLRU (Set s, Block b) {
  // If the LRU isn't full then add to it
  if (!shouldEvict(s, b)){
    s.lruLinkedList.push_front(b);
    s.currentNumBlocks++;

  // Cause it to evict if otherwise
  } else {
    lruEvict(s);
  }
}

void lruEvict (Set s) {
  //Finds the block to remove
  Block removedBlock = s.lruLinkedList.front();
  s.lruLinkedList.pop_front();

  //Removes this same block
  s.blocks.erase(std::find(s.blocks.begin(), s.blocks.end(), removedBlock));
}

bool shouldEvict(Set s, Block b){
  //Checks if adding one will cause eviction
  if (s.MaxNumBlocks < s.currentNumBlocks + 1) {
    return true;
  } else {
    return false;
  }
}
