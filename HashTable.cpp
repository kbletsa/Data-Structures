#include "HashTable.h"

// Κατασκευαστής με παράμετρο.
// Δημιοργεί ένα πίνακα χωρητικότητας capacity
HashTable::HashTable(int capacity) {
  this->size = 0;
  this->capacity = capacity;
  data = new ArrayNode[capacity];
  // Δίνουμε κενή αρχική τιμή σε κάθε στοιχείο
  for (int i = 0; i < capacity; ++i) {
    data[i].pair = "";
    data[i].n = 0;
  }
}

// Καταστροφέας, αποδεσμεύει τη μνημη που εκχωρήθηκε
HashTable::~HashTable() { delete[] data; }

// Συνάρτηση κατακερματισμού με βάση τον αλγόριθμο djb2
unsigned long HashTable::hashFunction(const std::string &word) {
  unsigned long hash = 5381;
  int c;
  // Αντί πολλαπλασιασμού κάνουμε μετατόπιση (shift) 
  // αριστερά που είναι γρηγορότερη, shift 5 σημαίνει *32
  for (char c : word) {
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
  }

  // Παίρνουμε το υπόλοιπο ώστε η θέση να είναι
  // πάντοτε στο διάστημα 0, capacity-1
  return hash % capacity;
}

// Εισαγωγή σε πίνακα κατακερματισμού
void HashTable::insert(const std::string &element) {
  // Υπολογιζουμε τον νέο δείκτη
  int index = hashFunction(element);
  // Κρατά την αρχική τιμή του δείκτη
  int originalIndex = index;

  // Όσο βρίσκει μη κενό στοιχείο
  while (!data[index].pair.empty()) {
    if (data[index].pair == element) {
      // Αν το στοιχείο βρεθεί κάνε ενημέρωση τη συχνότητα
      // και τερμάτισε
      data[index].n++;
      return;
    }

    // Διαφορετικά πήγαινε στην επόμενη θέση (Linear probing)
    index = (index + 1) % capacity;
    // Αν συναντήσεις ξανά την αρχική θέση τότε ο πίνακας είναι γεμάτος
    if (index == originalIndex) {
      std::cout << "Hash table is full, unable to insert!" << std::endl;
      return;
    }
  }

  // Βρέθηκε κενό στοιχείο, κάνε εισαγωγή
  data[index].pair = element;
  data[index].n = 1;
  size++;
}

// Αναζήτηση σε πίνακα κατακερματισμού
// Λειτουργεί παρόμοια με την εισαγωγή
// Επιστρέφει τη θέση του στοιχείου αν βρεθεί, διαφορετικά -1
int HashTable::search(const std::string &element) {
  int index = hashFunction(element);
  int originalIndex = index;

  while (!data[index].pair.empty()) {
    if (data[index].pair == element) {
      return index;
    }

    index = (index + 1) % capacity; // Linear probing
    if (index == originalIndex) {
      break;
    }
  }

  return -1; // Word not found
}

// Ανάκτηση στοιχείου από τον πίνακα με βάση τη θέση pos
ArrayNode HashTable::get(int pos) {
  if (pos >= capacity) {
    std::cerr << "Out of bound";
    return {"", 0};
  }

  return data[pos];
}

// Επιστρέφει το τρέχων μέγεθος του πίνακα
int HashTable::getSize() { return size; }

// Εμφανίζει τα στοιχεία του πίνακα
void HashTable::print() {
  for (int i = 0; i < capacity; i++) {
    std::cout << data[i].pair << ", " << data[i].n << std::endl;
  }
}

// Επιστρέφει τον συντελεστή φόρτωσης (load factor)
float HashTable::getLoadFactor() {
  if (capacity>0) {
    return size / capacity;
  }
  return 0;
}


