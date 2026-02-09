#ifndef ARRAY_H
#define ARRAY_H

#include "ArrayNode.h"
#include <iostream>
#include <string>


// Πίνακας
class Array {
protected:
  ArrayNode *data; // Δείκτης στα δεδομένα του πίνακα
  int capacity; // H συνολική χωρητικότητα ή μέγεθος του πίνακα, συμπεριλαμβάνει
                // και τις κενές θέσεις
  int size;     // Το πραγματικό μέγεθος του πίνακα

  void resize();

public:
  Array();
  Array(int capacity);
  ~Array();

  bool insert(std::string s);
  bool isFull();
  void print(int n = 10);
  int getSize();
  int search(std::string s);
  ArrayNode get(int pos);
};

#endif