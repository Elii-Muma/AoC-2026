#include <algorithm>
#include <cstdio>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

int main() {

  typedef std::pair<int, std::string> dataPair;
  std::vector<dataPair>               data;

  std::ifstream file("resources/one/data.txt");
  if (!file.is_open()) {
    fprintf(stderr, "file failed to open\n");
    return -1;
  }

  std::string line;
  while (std::getline(file, line)) {
    auto i =
        std::find_if(data.begin(), data.end(), [line](const dataPair &pair) {
          return pair.second == line;
        });

    if (i != data.end()) {
      // its already there
      // increment the number
      i->first++;
    } else {
      data.push_back({1, line});
    }
  }

  // sort the vector
  std::sort(data.begin(), data.end(), [](const dataPair &a, const dataPair &b) {
    // return a.first > b.first; //part one
    return a.first < b.first; // literally part two
  });

  int prod = 1;
  for (int i = 0; i < 3; i++) {
    auto it = data[i];
    prod *= std::stoi(it.second);
    printf("%s(%d)\n", it.second.c_str(), it.first);
  }
  printf("product: %d\n", prod);

  return 0;
}
