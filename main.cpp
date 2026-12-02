#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Error.hpp"


struct Student {
  int id;
  int score;
};

void Add(std::vector<Student>& journal, std::istringstream& input) {
  int id;
  int score;
  if (!(input >> id >> score)) {
    throw ParseError("missing or invalid arguments");
  }
  if (score < 0 || score > 10) {
    throw RangeError();
  }
  for (const Student& elem : journal) {
    if (elem.id == id) {
      throw DuplicatedError();
    }
  }
  journal.push_back({id, score});
}

void Undo(std::vector<Student>& journal) {
  if (journal.empty()) {
    throw StateError();
  }
  journal.pop_back();
}

void List(const std::vector<Student>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
  } else {
    for (const Student& elem : journal) {
      if (elem.id == journal.back().id) {
        std::cout << elem.id << ":" << elem.score;
      } else {
        std::cout << elem.id << ":" << elem.score << " ";
      }
    }
    std::cout << "\n";
  }
}

void Average(const std::vector<Student>& journal) {
  if (journal.empty()) throw StateError();
  int summ = 0;
  for (const Student& entry : journal) {
    summ += entry.score;
  }
  int cPrecision = 2;
  std::cout << std::fixed;
  std::cout.precision(cPrecision);
  std::cout << static_cast<double>(summ) / journal.size() << "\n";
}

int main() {
  std::vector<Student> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (input >> command) {
        if (command == "stop") {
          break;
        }
        if (command == "add") {
          Add(journal, input);
        } else if (command == "undo") {
          Undo(journal);
        } else if (command == "list") {
          List(journal);
        } else if (command == "avg") {
          Average(journal);
        } else {
          throw ParseError("unknown command");
        }
      }
    } catch (const std::exception& error) {
      std::cout << "error: " << error.what() << "\n";
    }
  }
}