#include "Array.h"

//#include <string>

// Κενός κατασκευαστής
Array::Array() {
  capacity = 0;
  size = 0;
  data = nullptr;
}

// Κατασκευάζει έναν πίνακα χωρητικότητας capacity
Array::Array(int capacity) {
  this->capacity = capacity;
  // Το size δείχνει το πραγματικό μέγεθος του πίνακα
  // Ταυτόχρονα δείχνει και στη θέση του επόμενου στοιχείου προς εισαγωγή
  // Το αυξάνουμε κάθε φορά που εισάγουμε νέο στοιχείο στον πίνακα
  size = 0;
  // Δεσμεύουμε μνήμη για τον πίνακα
  data = new ArrayNode[capacity];
}

// Καταστροφέας. Απλά αποδεσμεύει τη μνήμη
Array::~Array() { delete[] data; }

// Βοηθητική μέθοδος, δείχνει αν ο πίνακας είναι γεμάτος
bool Array::isFull() { return size == capacity; }

// Εισαγωγή στοιχείου στον πίνακα
// Επιστρέφει true αν η εισαγωγή έγινε με επιτυχία
bool Array::insert(std::string s) {
  // Αν ο πίνακας είναι γεμάτος κάνουμε resize
  if (isFull()) {
    //std::cerr << "Array Full: " << this->getSize() << std::endl;
    resize();
  }

  // Αρχικά κάνουμε αναζήτηση το στοιχείο
  int pos = search(s);
  if (pos == -1) {
    // Αν το στοιχείο δεν υπάρχει, το εισάγουμε στον πίνακα
    // Αρχικά ορίζουμε το πλήθος εμφανίσεων n = 1

    data[size] = {s, 1};
    // Αυξάνουμε το πραγματικό μέγεθος
    size++;
  } else {
    // Αν το στοιχείο υπάρχει, ενημερώνουμε το πλήθος εμφανίσεων n
    data[pos].n++;
  }
  return true;
}

// Σειριακή αναζήτηση
// Επιστρέφει τη θέση του στοιχείου ή -1 αν δεν βρεθεί
int Array::search(std::string s) {
  for (int i = 0; i < size; i++) {
    if (s == data[i].pair) {
      return i;
    }
  }
  return -1;
}

// Επιστρέφει το στοιχείο του πίνακα στη θέση pos
ArrayNode Array::get(int pos) {
  if (pos >= size) {
    std::cerr << "Index out of bound" << std::endl;
    return {"", 0};
  } else {
    return data[pos];
  }
}

// Βοηθητική μέθοδος για να εμφανίζουμε στοιχεία του πίνακα
// Η παράμετρος n ορίζει πόσα στοιχεία θέλουμε να εμφανίσουμε
void Array::print(int n) {
  if (n > size) {
    n = size;
  }
  for (int i = 0; i < n; i++) {
    std::cout << data[i].pair << "," << data[i].n << std::endl;
  }
  std::cout << std::endl;
}

// Επιστρέφει το τρέχων μέγεθος του πίνακα
int Array::getSize() { return size; }

// Δυναμική αλλαγή μεγέθους του πίνακα, κάθε φορά διπλασιάζουμε το μέγεθος
void Array::resize() {
  // cout << "Resising array "
  //      << "Size: " << size << "Capacity: " << capacity << endl;
  capacity *= 2;
  // Δημιουργούμε ένα πίνακα προσωρινό
  ArrayNode *resized_data = new ArrayNode[capacity];
  // Αντιγράφουμε τον υπάρχον στον προσωρινό
  for (int i = 0; i < size; i++) {
    resized_data[i] = data[i];
  }
  // Αντιγράφή του προσωρινού στον υπάρχον
  delete[] data;
  data = resized_data;
}
