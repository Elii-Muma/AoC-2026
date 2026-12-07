
// NOTE: time taken to solve: almost the whole day for both parts, second part
// took the longest

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Vec2 {
  int x = 0;
  int y = 0;
};

struct squareTemplate {
  Vec2 a;
  Vec2 b;
};

std::string createId(Vec2 a, Vec2 b, Vec2 c, Vec2 d) {
  std::array<Vec2, 4> pts = {a, b, c, d};

  std::sort(pts.begin(), pts.end(), [](const Vec2 &p, const Vec2 &q) {
    return p.x != q.x ? p.x < q.x : p.y < q.y;
  });

  std::string id;
  for (const Vec2 &p : pts) {
    id += std::to_string(p.x) + "," + std::to_string(p.y) + ";";
  }

  return id;
}

// find a better way of doing this if you want
std::vector<squareTemplate> makePairs(int start, std::string row,
                                      std::vector<std::string> grid) {
  std::vector<squareTemplate> pairs;

  for (size_t i = 0; i < row.length() - 1; i++) {
    // create most possible pairs of squares;
    char c = row[i];
    if (c == '.') {
      continue;
    }

    // check the whole grid
    // row -> grid[starting point]
    for (size_t j = start; j < grid.size(); j++) {
      std::string currRow = grid[j];
      for (size_t k = 0; k < currRow.size(); k++) {
        // if its the same line as the one we're checking(?)
        // then go past the current first # of the potential pair
        if (k <= i && j == start) {
          k = i;
          continue;
        }

        char b = currRow[k];
        if (b == '#') {
          // are duplicates possible? if yes, then i should do max(),
          // then make pairs a set
          // duplicates...yes, cos its creating 4 pairs for one square(somtimes)
          // when only one pair is needed, so if you can figure out a way of
          // restricting that, then itll be more efficient
          // but my brain cant go that far, yet.
          pairs.push_back({.a = {static_cast<int>(i), start},
                           .b = {static_cast<int>(k), static_cast<int>(j)}});
        }
      }
    }
  }

  return pairs;
}

Vec2 vec2Add(const Vec2 &a, const Vec2 &b) { return {a.x + b.x, a.y + b.y}; }

Vec2 rotPoint(const Vec2 &point, const bool &clockwise = true) {
  return clockwise ? Vec2{point.y, -point.x} : Vec2{-point.y, point.x};
}

int main() {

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

  // this could be wayyy faster cos im still computing duplicate squares and
  // stuff
  // a set because it removes duplicates(thats why i create an id)
  std::set<std::string> squares;

  for (size_t i = 0; i < grid.size(); i++) {
    std::string                 row   = grid[i];
    std::vector<squareTemplate> pairs = makePairs(i, row, grid);

    for (const auto &p : pairs) {
      Vec2 diff = {p.b.x - p.a.x, p.b.y - p.a.y};
      // printf("a pos: (%d, %d) | b pos: (%d, %d)\n", p.a.x, p.a.y, p.b.x,
      // p.b.y);

      for (int i = 0; i < 2; i++) {

        Vec2 a = vec2Add(rotPoint(diff, i), p.a);
        Vec2 b = vec2Add(rotPoint(diff, i), p.b);

        if (a.y >= grid.size() || b.y >= grid.size()) {
          continue;
        }

        std::string rowA = grid[a.y];
        std::string rowB = grid[b.y];

        if (a.x >= rowA.size() || b.x >= rowB.size()) {
          continue;
        }

        if (rowA[a.x] == '#' && rowB[b.x] == '#') {
          // printf("square:\n(%d, %d) (%d, %d)\n(%d, %d) (%d, %d)\n", p.a.x,
          //        p.a.y, p.b.x, p.b.y, a.x, a.y, b.x, b.y);
          std::string square = createId(p.a, p.b, a, b);
          squares.insert(square);
          break;
        }
      }
    }
  }

  printf("squares: %zu\n", squares.size());
  return 0;
}
