#include <algorithm>
#include <array>
#include <cstddef>
#include <exception>
#include <fstream>
#include <istream>
#include <print>
#include <string>
#include <vector>

int main() {
  // std::array<std::string, 7> pattern = {
  //     "#####", "#####", "#####", "#####", "#####", "#####", "#####",
  // };
  std::vector<std::string> pattern;
  int numOfTrees = 0;
  std::string buffer;

  std::ifstream input("input.txt");
  while (std::getline(input, buffer)) {
    pattern.push_back(buffer);
  }

  for (size_t i = 0; i < pattern.size(); i++) {
    for (size_t j = 0; j < pattern.at(i).size(); j++) {
      if (pattern.at(i).at(j) == '#') {
        for (size_t k = 1;
             k < pattern.size() - i && k < pattern.at(i).size() - j; k++) {
          try {
            if (pattern.at(i + k).at(j) == '#' &&
                pattern.at(i).at(j + k) == '#' &&
                pattern.at(i + k).at(j + k) == '#') {
              std::println("Tree at ({},{}) ({},{}), ({},{}), ({},{})", i, j,
                           i + k, i, j, j + k, i + k, j + k);
              numOfTrees++;
            }
          } catch (std::out_of_range) {
            std::println("Invalid access: ({},{})", i + k, j + k);
          }
        }
      }
    }
  }
  std::println("Answer: {}", numOfTrees);
}
