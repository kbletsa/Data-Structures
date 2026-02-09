#ifndef ARRAY_SORTED_H
#define ARRAY_SORTED_H
#include "Array.h"

// Ταξινομημένος πίνακας, κληρονομεία από τον κανονικό πίνακα
class ArraySorted : public Array {
private:
  void shift_right(int start);

public:
  ArraySorted() : Array(){};
  ArraySorted(int capacity) : Array(capacity){};
  //~ArraySorted() : ~Array() {};

  // Binary search
  int search(std::string target, int &pos);
  // Inserting to a sorted table;
  bool insert(std::string element);
};

#endif