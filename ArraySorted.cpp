#include "ArraySorted.h"

// Εισαγωγή σε ταξινομημένο πίνακα
// Σε κάθε εισαγωγή ο πίνακας ταξινομείται
bool ArraySorted::insert(std::string element) {
  // Αν ο πίνακας είναι γεμάτος κάνουμε resize
  if (size == capacity) {
    //std::cout << "Array Full" << std::endl;
    resize();
  }

  int found; // η θέση του στοιχείου αν βρεθεί
  int pos; // η θέση του στοιχειου που πρέπει να εισαχθεί ταξινομημένο
  // Κάνουμε αναζήτηση
  found = search(element, pos);
  if (found == -1) {
    // Αν το στοιχεί δεν βρεθεί το pos μας δείχνει τη θέση του νέου στοιχειου
    // Πριν την εισαγωγή μετατοπίζουμε τα στοιχεία προς τα δεξιά
    shift_right(pos);
    data[pos] = {element, 1};
  } else {
    // Αν το στοιχείο βρεθεί κάνουνε ενημέρωση τη συχνοτητα n
    data[found].n++;
  }

  return true;
}

// Δυαδική αναζήτηση
// Επιστρέφει τη θέση τοου στοιχείου αν βρεθεί, διαφορετικα επιστρέφει -1
// Αν δεν βρεθεί επιστρέφει στη μεταβλήτή pos τη θέση που πρέπει να εισαχθεί
// το στοιχείο ώστε να παραμείνει ταξινομημένος ο πίνακας
int ArraySorted::search(std::string target, int &pos) {
  int left = 0;
  int right = size - 1;
  pos = -1;
  int middle;
  while (left <= right) {
    middle = (left + right) / 2;

    if (data[middle].pair == target) {
      // target found at index middle
      return middle;
    } else if (data[middle].pair < target) {
      left = middle + 1;
    } else {
      right = middle - 1;
    }
  }
  pos = left;
  // target not found
  return -1;
}

// Μετατοπίζει δεξιά κατά 1 δεξιά της θέσης start τα στοιχεία
// Δημιουργείται έτσι μια κενή θέση για να μπει ένα στοιχείο
void ArraySorted::shift_right(int start) {

  for (int i = size; i > start; i--) {
    data[i] = data[i - 1];
    // std::cout << "Shifting.." << std::endl;
  }
  data[start] = {"", 0};
  size++;
}