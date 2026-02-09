#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "ArrayNode.h"

// Πίνακα κατεκερματισμού με ανοιχτή διεύθυνση
class HashTable {

private:
  ArrayNode *data; // Στοιχεία του πίνακα
  int size;        // Τρέχον μέγεθος
  int capacity;    // Χωρητικότητα

  unsigned long hashFunction(const std::string &word);

public:
  HashTable(int capacity);
  ~HashTable();

  void insert(const std::string &element);
  int search(const std::string &element);
  ArrayNode get(int pos);
  int getSize();
  void print();
  float getLoadFactor();
};

#endif