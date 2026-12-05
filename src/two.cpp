#include <cstdio>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

/*
 * r - 1
 * o - 2
 * y - 3
 * g - 4
 * b - 5
 * v - 6
 * all = 6;
 *
 * obbvb
 * r->o = 1
 * o->b = 5-2 = 3
 * b->b = 6
 * b->v = 6-5 = 1
 * v->b = 5
 *
 * rules
 * - stepping forward
 * - stepping to same color
 * - stepping in rotation
 *
 * lower to higher
 *
 * higher to lower
 * (6 - curr) + next = 5
 * (6 - 5) + 4 = 5
 * (6 - 3) + 1 = 4
 *
 * if curr== next
 * dist = all;
 * else
 * dist = data[curr]
 * a letter has a number attached to it
 * a map maybe?
 * */

int main() {

  std::vector<char>             data;
  std::unordered_map<char, int> temp = {{'r', 1}, {'o', 2}, {'y', 3},
                                        {'g', 4}, {'b', 5}, {'v', 6}};

  std::ifstream file("resources/two/data.txt");
  if (!file.is_open()) {
    fprintf(stderr, "file failed to open\n");
    return -1;
  }

  std::string line;
  data.push_back('r'); // starting from r
  int distance = 0;

  char a = 'r';
  while (std::getline(file, line)) {
    for (int i = 0; i < line.length(); i++) {

      char b    = line[i];
      int  curr = temp[a];
      int  next = temp[b];

      int diff = next - curr;

      if (diff == 0) {
        diff = 6;
      } else if (diff < 0) {
        diff = ((6 - curr) + next);
      }

      distance += diff;
      a = b;
    }
  }

  printf("distance: %d\n", distance);

  return 0;
}
