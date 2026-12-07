#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

int calcDistance(char a, char b);

std::unordered_map<char, int> temp = {{'r', 1}, {'o', 2}, {'y', 3},
                                      {'g', 4}, {'b', 5}, {'v', 6}};

int main() {

  std::ifstream file("resources/two/data.txt");
  if (!file.is_open()) {
    fprintf(stderr, "file failed to open\n");
    return -1;
  }

  std::string line;
  std::string dString;

  int distance = 0;

  while (std::getline(file, line)) {
    line       = 'r' + line; // starting from red(r)
    size_t len = line.length();
    for (size_t i = 0; i < len - 1; i++) {
      char a   = line[i];
      int  max = 0;
      int  index;
      for (size_t j = i + 1; j < len; j++) {
        char b = line[j];
        // get the distance here
        int curr = calcDistance(a, b);

        if (curr > max) {
          // keep track of the furthest distance
          max   = curr;
          index = j;
        }
      }

      std::string left  = line.substr(0, i + 1);
      std::string right = line.substr(i == 0 ? 1 : i + 1);

      int  newInd  = index - left.length();
      char removed = right[newInd];
      right.erase(newInd, 1);
      right = removed + right;
      line  = left + right;

      distance += calcDistance(a, removed);
    }
  }

  printf("distance: %d\n", distance);

  return 0;
}

int calcDistance(char a, char b) {

  int curr = temp[a];
  int next = temp[b];

  int distance = next - curr;

  if (distance == 0) {
    distance = 6;
  } else if (distance < 0) {
    distance = ((6 - curr) + next);
  }

  return distance;
}
