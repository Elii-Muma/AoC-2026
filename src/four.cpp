#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

// the data is a list of barcodes
// goal is to fix the barcodes
// they have a fixed length
// figure out the sequence that will produce the correct barcode of correct
// length the least sequence of instructions is best if theres one(im suspecting
// its if the number of missing colors is less than that of the ones there) then
// its an illegibal color, thats not even important, so you can put any color

bool checkMatch(std::string first, std::string second, int size) {
  for (int i = 0; i < size; i++) {
    char a = first[i];
    char b = second[i];

    if (a != '?' && b != '?' && a != b) {
      return false;
    }
  }
  return true;
}

bool computeMinimum(std::string temp, int min) {
  std::vector<std::string> chunks;
  bool                     allMatched = true;

  // split into chunks
  while (!temp.empty()) {

    int rem  = temp.length() - min;
    int size = rem >= 0 ? min : min - std::abs(rem);

    std::string chunk = temp.substr(0, size);
    temp.erase(0, size);
    chunks.push_back(chunk);
  }

  // check if each char of each chunk matches
  for (int i = 0; i < chunks.size() - 1; i++) {
    for (int j = i + 1; j < chunks.size(); j++) {
      std::string a    = chunks[i];
      std::string b    = chunks[j];
      int         size = std::min(a.length(), b.length());
      if (!checkMatch(a, b, size)) {
        return false;
      }
    }
  }

  return true;
}

int main() {

  std::ifstream file("resources/four/data.txt");
  if (!file.is_open()) {
    fprintf(stderr, "file failed to open\n");
    return -1;
  }

  std::string line;
  int         total = 0;
  while (std::getline(file, line)) {
    // each line is a barcode
    size_t len   = line.length();
    int    min   = 1;
    bool   found = false;
    // split the string into chunks of min
    while (!found) {
      found = computeMinimum(line, min);
      if (!found)
        min++;
    }

    total += min;
  }

  printf("total: %d\n", total);

  return 0;
}
