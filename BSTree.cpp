#include "BSTree.h"
#include <iostream>

using namespace std;

// Κενός κατασκευαστής, απλά αρχικοποιεί σε null τη ρίζα
BSTree::BSTree() { root = nullptr; }

// Εισαγωγή στο δένδρο με μέθοδο αναδρομής. Private βοηθητική μέθοδος.
// Δηλώνουμε το TreeNode με αναφορά(&) σε δείκτη(*) για να μην κάνουμε αντίγραφα
// του σε κάθε διάσχιση
void BSTree::insert(TreeNode *&node, string element) {
  if (node == nullptr) {
    // Αν το node είναι null φτιάξε ένα νέο
    node = new TreeNode;
    node->pair = element;
    node->n = 1;
    node->left = nullptr;
    node->right = nullptr;
  } else {
    if (element < node->pair) {
      // Αν είναι μικρότερο κάνε εισαγωγή στα αριστερό δένδρο
      insert(node->left, element);
    } else if (element > node->pair) {
      // Αν είναι μεγαλύτερο κάνε εισαγωγή στα δεξί δένδρο
      insert(node->right, element);
    } else {
      // Αν είναι ίσο δεν κάνουμε εισαγωγή διπλότυπου για να διατηρήσουμε
      // τη μοναδικότητα των στοιχείων δυαδικού δέντρου αναζήτησης.
      node->n++;
      // cout << "Value " << element << " already exists" << std::endl;
    }
  }
}

// Εισαγωγή στο δένδρο. Public μέθοδος.
// Αυτή είναι η public μέθοδος που επιτρέπει στον χρήστη να εισάγει
// μια τιμή χωρίς να κάνει αναφορά στη ρίζα του δέντρου.
// Καλεί την private insert μέθοδο που ορίσαμε προηγουμένως
void BSTree::insert(string element) { insert(root, element); }

// Αναζήτηση στο δένδρο με μέθοδο αναδρομής. Private βοηθητική μέθοδος.
// Επιστρέφει τον δείκτη στον κόμβο αν βρεθεί το στοιχείο.
TreeNode* BSTree::search(TreeNode *&node, string element) {
  if (node == nullptr) {
    // Αν ο κόμβος είναι NULL σημαίνει ότι φτάσαμε στο τέλος και
    // επομένως δεν έχει βρεθεί το στοιχείο
    cout << "Not found value " << element << endl;
    return nullptr;
  }

  if (element == node->pair) {
    // Αν βρεθεί η τιμή τερματίζουμε
    // cout << "Found value " << element << endl;
    return node;
  } else if (element < node->pair) {
    // Αν μικρότερη αναζητάμε αναδρομικά στο αριστερό δέντρο
    return search(node->left, element);
  } else {
    // Αν μεγαλύθτερη αναζητάμε αναδρομικά στο δεξί δέντρο
    return search(node->right, element);
  }
}

// Αναζήτηση στο δένδρο.
// Αυτή είναι η public μέθοδος που επιτρέπει στον χρήστη
// να αναζητά μια τιμή χωρίς να κάνει αναφορά στη ρίζα του δέντρου.
TreeNode* BSTree::search(string element) { return search(root, element); }

// Διάσχιση inorder (Προδιατεταγμένη) με αναδρομή. Private βοηθητική μέθοδος.
void BSTree::inorder(TreeNode *&node) {
  if (node != nullptr) {
    // 1. Διάσχισε τον αριστερό κόμβο
    inorder(node->left);
    // 2. Διάσχισε τον γονικό κόμβο
    cout << node->pair << node->n << endl;
    // 3. Διάσχισε τον δεξιό κόμβο
    inorder(node->right);
  }
}

// Διάσχιση inorder. Public μέθοδος.
// Απλά καλεί τη βοηθητική ιδιωτική μέθοδο με παράμετρο τη ρίζα
void BSTree::inorder() {
  if (root == nullptr) {
    cout << "The tree is empty!" << endl;
  } else {
    inorder(root);
  }
}