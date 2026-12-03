#include <array>
#include <fstream>
#include <limits>
#include <map>
#include <print>
#include <string>

// Largest value at 2 and smallest at 0
// First val in tuple is id and second is amount of occurences
void getMostCommon3(std::map<int, int> &values) {
  std::array<std::pair<int, int>, 3> largest;
  std::tuple<int, int> prev1, prev2;
  for (auto x : values) {
    if (x.second > largest.at(2).second) {
      prev2 = largest.at(2);
      prev1 = largest.at(1);
      largest.at(2) = x;
      largest.at(1) = prev2;
      largest.at(0) = prev1;
    } else if (x.second > largest.at(1).second) {
      prev1 = largest.at(1);
      largest.at(1) = x;
      largest.at(0) = prev1;
    } else if (x.second > largest.at(0).second) {
      largest.at(0) = x;
    }
  }
  for (auto x : largest)
    std::print("{}\n", x.first);
  std::print("Answer = {}\n",
             largest.at(0).first * largest.at(1).first * largest.at(2).first);
}

// Smallest value at 2 and largest at 0
// First val in tuple is id and second is amount of occurences
void getLeastCommon3(std::map<int, int> &values) {
  std::array<std::pair<int, int>, 3> smallest;
  smallest.fill(
      {std::numeric_limits<int>::max(), std::numeric_limits<int>::max()});
  std::tuple<int, int> prev1, prev2;
  for (auto x : values) {
    if (x.second < smallest.at(2).second) {
      prev2 = smallest.at(2);
      prev1 = smallest.at(1);
      smallest.at(2) = x;
      smallest.at(1) = prev2;
      smallest.at(0) = prev1;
    } else if (x.second < smallest.at(1).second) {
      prev1 = smallest.at(1);
      smallest.at(1) = x;
      smallest.at(0) = prev1;
    } else if (x.second < smallest.at(0).second) {
      smallest.at(0) = x;
    }
  }
  for (auto x : smallest)
    std::print("{}\n", x.first);
  std::print("Answer = {}\n", smallest.at(0).first * smallest.at(1).first *
                                  smallest.at(2).first);
}

int main() {
  std::map<int, int> values;
  std::string str;
  int num = 0;
  std::ifstream input("input.txt");
  while (std::getline(input, str)) {
    num = std::stoi(str);
    if (values.contains(num))
      values.at(num)++;
    else
      values.insert({num, 0});
  }
  getMostCommon3(values);
  getLeastCommon3(values);
  return 0;
}
