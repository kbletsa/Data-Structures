#ifndef AVL_TREE_H
#define AVL_TREE_H
#include "AVLTreeNode.h"

class AVLTree {
private:
  AVLTreeNode *root; // Η ρίζα του δέντρου

  // Private μεθόδοι για εισαγωγή και διάσχιση.
  // Λειτουργούν ως βοηθητικές για τις αντίστοιχες public
  AVLTreeNode *insert(AVLTreeNode *, const std::string &);
  void inorder(AVLTreeNode *&);

  // Διάφορες βοηθητικές μεθόδοι
  int getHeight(AVLTreeNode *node);
  int getBalanceFactor(AVLTreeNode *node);
  int max(const int &, const int &);
  AVLTreeNode *rotateLeft(AVLTreeNode *node);
  AVLTreeNode *rotateRight(AVLTreeNode *node);

public:
  AVLTree();

  void insert(const std::string &);
  AVLTreeNode *search(const std::string &);
  void inorder();
};

#endif