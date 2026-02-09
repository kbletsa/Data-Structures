#ifndef AVL_TREE_NODE_H
#define AVL_TREE_NODE_H

#include <iostream>
// Δομή για δυαδικό δέντρο

struct AVLTreeNode {
  std::string pair;
  int n;

  // Το ύψος του κόμβου
  int height;
  AVLTreeNode *left;
  AVLTreeNode *right;

  // Καασκευαστής για τη δομή
  AVLTreeNode(const std::string element){
    pair = element;
    n=1;
    height=1;
    left=nullptr;
    right=nullptr;
  };
};

#endif