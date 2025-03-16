#include <iostream>
#include <cstdint>
#include <vector>
struct Slot {
  uint32_t tag;
  bool valid, dirty;
  uint32_t load_ts,
  access_ts;
};

struct Set {
  std::vector<Slot> slots;
 };

struct Cache {
  std::vector<Set> sets;
};

int main( int argc, char **argv ) {
  // Return 1 if the command line args aren't correct
  if (argc != 7){
    return 1;
  }

  int sets = 0;

  

  return 0;
}
