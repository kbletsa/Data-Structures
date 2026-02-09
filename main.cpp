// Το όνομα του αρχείου εισόδου, θεωρούμε ότι βρίσκεται στον ίδιο κατάλογο
#define INPUT_FILE_NAME "input.txt"
// Το όνομα του αρχείου αρχείο εξόδου
#define OUTPUT_FILE_NAME "output.txt"
// Το αρχικό μέγεθος για τις στατικές δομές Array, ArraySorted
#define ARRAY_SIZE 120000
// ! Το μέγεθος του Hash Table πρέπει να είναι πρώτος αριθμός
// ! Για πολύ μεγάλα αρχεία εισόδου θα πρέπει να είναι μεγαλύτερο
#define HASH_TABLE_SIZE 120011
// Το μέγεθος του συνόλου τυχαίων λέξεων Q
#define Q_SIZE 1000

// Δηλώνουυμε τις δομές δεδομένων
#include "Array.h"
#include "ArraySorted.h"
#include "BSTree.h"
#include "AVLTree.h"
#include "HashTable.h"

// Βιβλιοθήκες που χρειαζόμαστε
#include <chrono>
#include <fstream>
#include <iostream>

using namespace std;

int main() {

  // 1. Δηλώνουμε και αρχικοποιούμε τις 5 δομές δεδομένων
  Array words_array = Array(ARRAY_SIZE);
  ArraySorted words_array_sorted = ArraySorted(ARRAY_SIZE);
  BSTree bstree = BSTree();
  AVLTree avltree = AVLTree();
  HashTable htable = HashTable(HASH_TABLE_SIZE);

  // Ανοίγουμε το αρχείου εισόδου.
  //cout << "Opening input file..." << endl;
  ifstream infile(INPUT_FILE_NAME);

  // Αν το αρχείο δεν υπάρχει ή δεν μπορεί να ανοιχθεί τερμάτισε
  if (!infile) {
    cerr << "Failed to open input file" << endl;
    return 1;
  }

  //cout << "Reading file..." << endl;

  // 2. Διαβάζουμε το αρχείο

  char ch;              // τρέχον χαρακτήρας
  string word;          // Τρέχουσα λέξη
  string previous_word; // Η προηγούμενη λέξη
  string first_word;    // Η πρώτη λέξη

  // Διαβάζουμε την πρώτη λέξη από το αρχείο για να έχουμε
  // μια αρχική τιμή στην προηγούμενη λέξη.
  infile >> first_word;

  for (char const &c : first_word) {
    if (isalpha(c)) {
      previous_word += tolower(c);
    }
  }

  // Πίνακας που κρατά τους χρόνους εισαγωγής για κάθε δομη
  long double elapsedTimes[5] = {0};
  
  // Διαβάζουμε το αρχείο χαρακτήρα προς χαρακτήρα και εξάγουμε τη
  // τρέχουσα λέξη καθε φορά. Επίσης διατηρούμε την προηγούμενη λέξη
  // και έτσι σχηματίζουμε το ζεύγος συνεχόμενων λέξεων.
  // Αγνούμε οτιδήποτε δεν είναι γράμμα και επίσης μετατρέπουμε σε μικρά.
  while (infile.get(ch)) {
    // Αν έχουμε γράμμα πρόσθεσε το στην τρέχουσα λέξη
    if (std::isalpha(ch)) {
      word += std::tolower(ch);
    } else {
      // Πάμε στην επόμενη λέξη.
      if (!word.empty()) {
        
        // Κάνε εισαγωγή σε κάθε δομή το ζευγάρι λέξεων
        // υπό τη μορφή "previous_word-word"
        // Παράλληλα μετράμε τον χρόνο για κάθε εισαγωγή
        string wordpair = previous_word + "-" + word;

        // Array
        auto begin = std::chrono::high_resolution_clock::now();
        words_array.insert(wordpair);
        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
        elapsedTimes[0] += elapsed.count();

        // Sorted Array
        begin = std::chrono::high_resolution_clock::now();
        words_array_sorted.insert(wordpair);
        end = std::chrono::high_resolution_clock::now();
        elapsed =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
        elapsedTimes[1] += elapsed.count();

        // Binary Tree
        begin = std::chrono::high_resolution_clock::now();
        bstree.insert(wordpair);
        end = std::chrono::high_resolution_clock::now();
        elapsed =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
        elapsedTimes[2] += elapsed.count();

        // AVL Tree
        begin = std::chrono::high_resolution_clock::now();
        avltree.insert(wordpair);
        end = std::chrono::high_resolution_clock::now();
        elapsed =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
        elapsedTimes[3] += elapsed.count();

        // Hash Table
        begin = std::chrono::high_resolution_clock::now();
        htable.insert(wordpair);
        end = std::chrono::high_resolution_clock::now();
        elapsed =
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
        elapsedTimes[4] += elapsed.count();

        // Ενημέρωσε την προηγούμενη λήεξη
        previous_word = word;
        // Καθάρισε την τρέχουσα λέξη
        word.clear();
      }
    }
  }

  // Κλείνουμε το αρχείου εισόδου
  infile.close();

  // Ανοίγουμε το αρχείο εξόδου
  ofstream outfile(OUTPUT_FILE_NAME);
  if (!outfile) {
    cerr << "Failed to open output file" << endl;
    return 1;
  }

  // Το πλήθος ζευγαριών που βρέθηκαν
  int words_count = words_array.getSize();
  outfile << "Word pairs found: " << words_count << endl;
  
  // Εγγραφή στο αρχείο των χρόνων εισαγωγής
  outfile << "---Creation times---" << endl;
  outfile << "Array: " << elapsedTimes[0] * 1e-9 << " seconds" << endl;
  outfile << "Sorted Array: " << elapsedTimes[1] * 1e-9 << " seconds" << endl;
  outfile << "BS Tree: " << elapsedTimes[2] * 1e-9 << " seconds" << endl;
  outfile << "AVL tree: " << elapsedTimes[3] * 1e-9 << " seconds" << endl;
  outfile << "Hash Table: " << elapsedTimes[4] * 1e-9 << " seconds" << endl
          << endl;


  // 3. Δημιουργούμε το τυχαίο σύνολο λέξεων Q
  // cout << "---Create Q set---" << endl;

  // Πίνακας Q με τυχαίο σύνολο των ζευγαριών λέξεω που ια δοκιμαστούν
  // int q_size = Q_SIZE; // Το μέγεθος του Q
  string Q[Q_SIZE];

  // Δημιουργεί τον πίνακα Q με τυχαία επιλογή
  // Επιλέγει q_size τυχαίες λέξεις απο τον πίνακα Array
  // Είναι πιο γρήγορο και εύκολο να πάρουμε το δείγμα από
  // τη δομή Array από το να ξαναδιαβάσουμε το αρχείο

  int rand_index; // η τυχαία θέση από όπου θα παίρνουμε το δειγμα
  srand(time(NULL));
  for (int i = 0; i < Q_SIZE; i++) {
    // παράγει την τυχαία θέση μεταξύ 0,words_count-1
    rand_index = rand() % words_count;
    // cout << rand_index << endl;
    // Παίρνουμε το ζεύγορς από τη Δομή Array
    ArrayNode t = words_array.get(rand_index);
    Q[i] = t.pair;
    // cout << Q[i] << endl;
  }

  // 4. Αναζήτηση σε κάθε δομή για το σύνολο λέξεων Q
  // Για κάθε ζεύγος στο Q κάνουμε αναζήτηση σε όλες τις δομές
  // Μετράμε κάθε φορά τον συνολικό χρόνο

  long int searchTime = 0;
  int pos, f;

  // Start measuring time - Array
  outfile << "---Array---" << endl;
  auto begin = std::chrono::high_resolution_clock::now();
  ArrayNode result;
  for (int i = 0; i < Q_SIZE; i++) {
    pos = words_array.search(Q[i]);
    result = words_array.get(pos);
    outfile << Q[i] << ": " << result.pair << ", " << result.n << endl;
  }

  // Stop measuring time and calculate the elapsed time
  auto end = std::chrono::high_resolution_clock::now();
  auto elapsed =
      std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

  searchTime = elapsed.count();
  outfile << ">>> Array: " << searchTime * 1e-9 << " seconds" << endl << endl;

  // Start measuring time - Sorted Array
  outfile << "---Sorted Array---" << endl;
  begin = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < Q_SIZE; i++) {
    pos = words_array_sorted.search(Q[i], f);
    result = words_array_sorted.get(pos);
    outfile << Q[i] << ": " << result.pair << ", " << result.n << endl;
  }
  // Stop measuring time and calculate the elapsed time
  end = std::chrono::high_resolution_clock::now();
  elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

  searchTime = elapsed.count();
  outfile << ">>> Sorted Array: " << searchTime * 1e-9 << " seconds" << endl
          << endl;

  // Start measuring time - BS Tree
  outfile << "---Binary Search Tree---" << endl;
  TreeNode *result_bst;
  begin = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < Q_SIZE; i++) {
    result_bst = bstree.search(Q[i]);
    outfile << Q[i] << ": " << result_bst->pair << ", " << result_bst->n
            << endl;
  }
  // Stop measuring time and calculate the elapsed time
  end = std::chrono::high_resolution_clock::now();
  elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

  searchTime = elapsed.count();
  outfile << ">>> BS Tree: " << searchTime * 1e-9 << " seconds" << endl << endl;

  // Start measuring time - AVL Tree
  outfile << "---AVL Tree---" << endl;
  AVLTreeNode *resutl_avl;
  begin = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < Q_SIZE; i++) {
    resutl_avl = avltree.search(Q[i]);
    outfile << Q[i] << ": " << resutl_avl->pair << ", " << resutl_avl->n
            << endl;
  }
  // Stop measuring time and calculate the elapsed time
  end = std::chrono::high_resolution_clock::now();
  elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

  searchTime = elapsed.count();
  outfile << ">>> AVL Tree: " << searchTime * 1e-9 << " seconds" << endl
          << endl;

  // Start measuring time - Hash Table
  outfile << "---Hash Table---" << endl;
  begin = std::chrono::high_resolution_clock::now();
  for (int i = 0; i < Q_SIZE; i++) {
    pos = htable.search(Q[i]);
    result = htable.get(pos);
    outfile << Q[i] << ": " << result.pair << ", " << result.n << endl;
  }
  // Stop measuring time and calculate the elapsed time
  end = std::chrono::high_resolution_clock::now();
  elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);

  searchTime = elapsed.count();
  
  outfile << ">>> Hash Table: " << searchTime * 1e-9 << " seconds" << endl
          << endl;

  // Κλείνουμε το αρχείο εξόδου
  outfile.close();
  // Μήνημα για τον τερματισμό του προγράμματος
  cout << "Finished! Check results in " << OUTPUT_FILE_NAME << endl;
  return 0;
}
