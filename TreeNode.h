#include <iostream>

// Δομή για δυαδικό δέντρο
struct TreeNode {
  // Ζευγάρι λέξεων
  std::string pair;
  // Το πλήθος εμφανίσεων του ζευγαριού λέξεων
  int n;
  // Δείκτες στο αριστερό και δεξί κόμβο
  TreeNode *left;
  TreeNode *right;
};
