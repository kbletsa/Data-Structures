#include "AVLTree.h"

// Κενός κατασκευαστής
AVLTree::AVLTree() { root = nullptr; }

// Επιστρέφει το ύψος ενός κομβου
int AVLTree::getHeight(AVLTreeNode *node) {
  if (node == nullptr) {
    return 0;
  }
  return node->height;
}

// Υπολογίζει αναδρομικά τον συνελεστή ισοροπίας (balance factor)
int AVLTree::getBalanceFactor(AVLTreeNode *node) {
  if (node == nullptr) {
    return 0;
  }
  return getHeight(node->left) - getHeight(node->right);
}

// Επιστρέφει το μέγιστο μεταξύ δύο ακεραίων
int AVLTree::max(const int &h1, const int &h2) {
  if (h1 >= h2) {
    return h1;
  } else {
    return h2;
  }
}

// Αριστερή περιστροφή
AVLTreeNode *AVLTree::rotateLeft(AVLTreeNode *node) {
  AVLTreeNode *tempRoot = node->right;
  node->right = tempRoot->left;
  tempRoot->left = node;

  node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
  tempRoot->height =
      max(getHeight(tempRoot->left), getHeight(tempRoot->right)) + 1;

  return tempRoot;
}

// Δεξιά περιστροφή
AVLTreeNode *AVLTree::rotateRight(AVLTreeNode *node) {
  AVLTreeNode *tempRoot = node->left;
  node->left = tempRoot->right;
  tempRoot->right = node;

  node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
  tempRoot->height =
      max(getHeight(tempRoot->left), getHeight(tempRoot->right)) + 1;

  return tempRoot;
}

// Εισαγωγή με αναδρομή σε AVL δέντρο
AVLTreeNode *AVLTree::insert(AVLTreeNode *node, const std::string &element) {
  // Αν κενός κόμβος δημιούργησε νέο
  if (node == nullptr) {
    return new AVLTreeNode(element);
  }

  // Αν μικρότερο κάνε εισαγωγή αριστερά
  if (element < node->pair) {
    node->left = insert(node->left, element);
    // Αν μεγαλύτερο κάνε εισαγωγή δεξιά
  } else if (element > node->pair) {
    node->right = insert(node->right, element);
  } else {
    // Το στοιχείο υπάρχει, ενημέρωσε τη συχνότητα
    node->n++;
    return node;
  }

  // Μετά την εισαγωγή κάνουε εξισορόπηση του δέντρου αν χρειαστεί

  // Υπολογίζουμε το νέο ύψος του κόμβου
  node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
  // Υπολογίζουμε το συντελεστή ισορροπίας
  int balanceFactor = getBalanceFactor(node);

  // LL - Μονή αριστερή περιστροφή
  if (balanceFactor > 1 && element < node->left->pair) {
    return rotateRight(node);
  }

  // RR - Μονή δεξιά περιστροφή
  if (balanceFactor < -1 && element > node->right->pair) {
    return rotateLeft(node);
  }

  // LR - Διπλή περιστροφή αριστερά-δεξιά
  if (balanceFactor > 1 && element > node->left->pair) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  }

  // RL - Διπλή περιστροφή δεξιά-αριστερά
  if (balanceFactor < -1 && element < node->right->pair) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }

  return node;
}

// Public μέθοδος για εισαγωγή στη ρίζα
void AVLTree::insert(const std::string &element) {
  root = insert(root, element);
}

// Αναζήτηση σε δυαδικό δέντρο, υλοποίηση χωρίς αναδρομή
// Επιστρέφει τον δείκτη στο στοιχείο, διαφορετικά null
AVLTreeNode *AVLTree::search(const std::string &element) {
  AVLTreeNode *current = root;

  while (current != nullptr) {
    if (element < current->pair) {
      current = current->left;
    } else if (element > current->pair) {
      current = current->right;
    } else {
      return current;
    }
  }

  // Το στοιχείο δεν βρέθηκε
  return nullptr;
}

// Διατεταγμένη διάσχιση με αναδρομή (αριστερά-ρίζα-δεξιά)
void AVLTree::inorder(AVLTreeNode *&node) {
  if (node != nullptr) {
    inorder(node->left);
    std::cout << "Word: " << node->pair << ", Frequency: " << node->n
              << std::endl;
    inorder(node->right);
  }
}

// Public μέθοδος για διάσχιση από τη ρίζα
void AVLTree::inorder() { inorder(root); }