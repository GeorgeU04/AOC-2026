#include <array>
#include <cstddef>
#include <fstream>
#include <print>
#include <string>
#include <vector>

void multipleBarcodes(const std::vector<std::string> &pattern) {
  int instructions = 0;
  int count = 1;
  std::string copy;
  bool match = true;
  for (std::size_t i = 0; i < pattern.size(); i++) {
    count = 1;
    for (;; count++) {
      // use copy so overwrites of ? do not stay for other counts
      copy = pattern.at(i);
      match = true;
      for (std::size_t j = 0; j < pattern.at(i).size(); j++) {
        if (copy.at(j) == '?')
          continue;
        else if (copy.at(j % count) == '?') {
          copy.at(j % count) = copy.at(j);
          continue;
        } else if (copy.at(j % count) != copy.at(j)) {
          match = false;
          break;
        }
      }
      if (match) {
        instructions += count;
        break;
      }
    }
  }
  std::println("Answer: {}", instructions);
}

void singleBarcode(const std::vector<std::string> &pattern) {
  std::string singlePattern;
  for (auto x : pattern)
    singlePattern.append(x);
  int instructions = 0;
  int count = 1;
  std::string copy;
  bool match = true;
  for (;; count++) {
    // use copy so overwrites of ? do not stay for other counts
    copy = singlePattern;
    match = true;
    for (std::size_t j = 0; j < singlePattern.size(); j++) {
      if (copy.at(j) == '?')
        continue;
      else if (copy.at(j % count) == '?') {
        copy.at(j % count) = copy.at(j);
        continue;
      } else if (copy.at(j % count) != copy.at(j)) {
        match = false;
        break;
      }
    }
    if (match) {
      instructions += count;
      break;
    }
  }
  std::println("Answer: {}", instructions);
}

int main() {
  std::vector<std::string> pattern;
  std::ifstream input("input.txt");
  std::string buffer;
  while (std::getline(input, buffer))
    pattern.push_back(buffer);
  multipleBarcodes(pattern);
  singleBarcode(pattern);
  return 0;
}
