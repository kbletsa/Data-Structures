#ifndef ARRAY_NODE_H
#define ARRAY_NODE_H

#include <iostream>

// Δομή για τα στοιχεία πίνακα

struct ArrayNode {
  // Περιέχει το ζευγάρι λέξεων, διαχωρισμένο με "-"
  // Π.χ. project-gutenberg
  std::string pair;
  // Το πλήθος εμφανίσεων του ζευγαριού λέξεων
  int n;
};

#endif