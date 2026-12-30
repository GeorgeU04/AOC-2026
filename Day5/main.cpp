#include <array>
#include <cmath>
#include <cstddef>
#include <fstream>
#include <print>
#include <set>
#include <string>
#include <vector>

enum instructionType { NUMBER, MULTIPLY, DIVIDE, REPLACE, OCTAL, BKSP };

std::array<std::string, 6> instructionTypeArray = {
    "NUMBER", "MULTIPLY", "DIVIDE", "REPLACE", "OCTAL", "BKSP"};

struct instruction {
  enum instructionType type;
  int firstVal;
  int secondVal;
};

int calculate(struct instruction *values, std::size_t size) {
  int val = 0;
  int dec = 0;
  for (std::size_t i = 0; i < size; i++)
    switch (values[i].type) {
    case NUMBER: {
      std::string temp = std::to_string(val);
      temp.append(std::to_string(values[i].firstVal));
      val = std::stoi(temp);
      break;
    }
    case MULTIPLY:
      val *= values[i].firstVal;
      break;
    case DIVIDE:
      val /= values[i].firstVal;
      break;
    case BKSP:
      val /= 10;
      break;
    case OCTAL: {
      int rem = 0;
      int temp = 0;
      dec = val;
      for (std::size_t i = 0; dec > 0; i++) {
        rem = dec % 8;
        temp += (rem * std::pow(10, i));
        dec /= 8;
      }
      val = temp;
      break;
    }
    case REPLACE:
      std::string x = std::to_string(values[i].firstVal);
      std::string y = std::to_string(values[i].secondVal);
      std::string temp = std::to_string(val);
      for (std::size_t j = 0; j < temp.size(); j++) {
        if (x.at(0) == temp.at(j))
          temp.at(j) = y.at(0);
      }
      val = std::stoi(temp);
      break;
    };
  return val;
}

void organize(const std::vector<std::string> instructionString,
              std::vector<struct instruction> &instructions) {
  for (std::string instr : instructionString) {
    if (std::isdigit(instr.at(1)) && instr.at(2) != '-') {
      instructions.push_back(
          {.type = NUMBER, .firstVal = instr.at(1) - '0', .secondVal = 0});
    } else if (instr.at(1) == '*') {
      instructions.push_back(
          {.type = MULTIPLY, .firstVal = instr.at(2) - '0', .secondVal = 0});
    } else if (instr.at(1) == '/') {
      instructions.push_back(
          {.type = DIVIDE, .firstVal = instr.at(2) - '0', .secondVal = 0});
    } else if (instr.at(1) == 'o') {
      instructions.push_back({.type = OCTAL, .firstVal = 0, .secondVal = 0});
    } else if (instr.at(1) == 'b') {
      instructions.push_back({.type = BKSP, .firstVal = 0, .secondVal = 0});
    } else if (instr.at(2) == '-') {
      instructions.push_back({.type = REPLACE,
                              .firstVal = instr.at(1) - '0',
                              .secondVal = instr.at(4) - '0'});
    }
  }
}

int main() {
  std::set<int> uniqueNumbers;
  std::vector<std::string> instructionString;
  std::ifstream file("input.txt");
  std::string line;
  while (file >> line)
    instructionString.push_back(line);
  std::vector<struct instruction> instructions;
  organize(instructionString, instructions);

  // all groups of 3
  struct instruction temp[3];
  for (auto instr : instructions) {
    if (instr.type == NUMBER || instr.type == REPLACE) {
      for (std::size_t i = 0; i < instructions.size(); i++) {
        for (std::size_t j = 0; j < instructions.size(); j++) {
          temp[0] = instr;
          temp[1] = instructions.at(i);
          temp[2] = instructions.at(j);
          uniqueNumbers.insert(calculate(temp, 3));
        }
      }
    }
  }

  // all groups of 2
  for (auto instr : instructions) {
    if (instr.type == NUMBER || instr.type == REPLACE) {
      for (std::size_t i = 0; i < instructions.size(); i++) {
        temp[0] = instr;
        temp[1] = instructions.at(i);
        uniqueNumbers.insert(calculate(temp, 2));
      }
    }
  }

  // all single
  for (auto instr : instructions) {
    if (instr.type == NUMBER || instr.type == REPLACE) {
      temp[0] = instr;
      uniqueNumbers.insert(calculate(temp, 1));
    }
  }

  int answer = 0;
  for (auto val : uniqueNumbers) {
    std::println("{}", val);
    answer += val;
  }

  std::println("Answer = {}", answer);

  return 0;
}
