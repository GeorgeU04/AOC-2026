#include <array>
#include <cstdio>
#include <fstream>
#include <print>
#include <string>
#include <unordered_map>
#include <utility>

// distances
// r 6
// o 1
// y 2
// g 3
// b 4
// v 5

std::array<char, 6> colors = {'r', 'v', 'b', 'g', 'y', 'o'};

void calcDistance(const std::string &pattern) {
  int distance = 0;
  const std::string waypoints = "roygbv";
  std::size_t index = 0;
  for (char c : pattern) {
    if (c == waypoints.at(index)) {
      distance += 6;
      continue;
    }
    while (c != waypoints.at(index)) {
      index = (index + 1) % waypoints.size();
      distance++;
    }
  }
  std::println("{}", distance);
}

void rearrangedDistance(const std::string &pattern) {
  std::unordered_map<char, int> possibleColor;
  std::string answerStr;
  for (char c : pattern) {
    if (!possibleColor.contains(c))
      possibleColor.insert({c, 1});
    else
      possibleColor.at(c)++;
  }
  for (char color : colors) {
    if (!possibleColor.contains(color))
      continue;
    while (possibleColor.at(color) > 0) {
      answerStr.push_back(color);
      possibleColor.at(color)--;
    }
  }
  std::println("{}", answerStr);
  calcDistance(answerStr);
}

int main() {
  std::string pattern;
  std::ifstream inputFile("input.txt");
  std::getline(inputFile, pattern);
  rearrangedDistance(pattern);
  return 0;
}
