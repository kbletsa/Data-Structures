#ifndef BSTREE_H
#define BSTREE_H
#include "TreeNode.h"

// Κλάση για δυαδικό δένδρο αναζήτησης Binary Search Tree
class BSTree {
private:
  TreeNode *root; // Η ρίζα του δέντρου
  // Private μεθόδοι για εισαγωγή, αναζήτηση και διάσχιση.
  // Λειτουργούν ως βοηθητικές για τις αντίστοιχες public
  void insert(TreeNode *&, std::string);
  TreeNode *search(TreeNode *&, std::string);
  void inorder(TreeNode *&);

public:
  // Κενός κατασκευαστής.
  BSTree();
  // Pubic μεθόδοι για εισαγωγή, αναζήτηση και διάσχιση (χωρίς να περνάμε τη
  // ρίζα του δέντρου)
  void insert(std::string element);
  TreeNode *search(std::string element);
  void inorder();
};

#endif