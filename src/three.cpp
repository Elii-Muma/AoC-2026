#include <cstddef>
#include <cstdio>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

struct squareTemplate {
  int a;
  int b;
  int steps;
};

std::vector<squareTemplate> makePairs(std::string row) {
  std::vector<squareTemplate> pairs;

  for (size_t i = 0; i < row.length() - 1; i++) {
    // create most possible pairs of squares;
    char c = row[i];
    if (c == '.') {
      continue;
    }

    for (size_t j = i + 1; j < row.length(); j++) {
      char b = row[j];
      if (b == '#') {
        pairs.push_back({.a     = static_cast<int>(i),
                         .b     = static_cast<int>(j),
                         .steps = static_cast<int>(j - i)});
      }
    }
  }

  return pairs;
}

int main() {

  // NOTE:square
  // # = tree
  //. = not tree
  // read line -> find ? .(continue) : #(start) -> look for # -> check how many
  // steps it took to get there ->

  //

  std::ifstream file("resources/three/data.txt");
  if (!file.is_open()) {
    fprintf(stderr, "file failed to open\n");
    return -1;
  }

  std::vector<std::string> grid;
  std::string              line;

  while (std::getline(file, line)) {
    grid.push_back(line);
  }

  int squares = 0;
  for (size_t i = 0; i < grid.size(); i++) {
    std::string                 row   = grid[i];
    std::vector<squareTemplate> pairs = makePairs(row);

    // found more than 2?
    // go x_steps down at the position of the found
    // int pos = found.back();
    // found.pop_back();
    // printf("\n");
    for (const auto &p : pairs) {
      // printf("a pos: %d | b pos: %d | steps: %d\n", p.a, p.b, p.steps);
      size_t pos = (p.steps) + i;
      if (pos >= grid.size()) {
        // printf("no valid square for this");
        continue;
      } else {
        std::string pot = grid[pos];
        if (pot[p.b] == '#' && pot[p.a] == '#') {
          // printf("square:\n(%d, %lld) (%d, %lld)\n(%d, %lld) (%d, %lld)\n",
          // p.a, i, p.b, i, p.a, pos, p.b, pos);
          squares++;
        }
      }
    }
    // printf("\n");
  }

  printf("squares: %d\n", squares);

  return 0;
}
