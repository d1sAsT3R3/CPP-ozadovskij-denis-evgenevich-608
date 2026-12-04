#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <class T>
concept CanPrint =
    requires(std::ostream& os, const T& output) { os << output; };

template <class T>
concept CanCompare = requires(const T& lhs, const T& rhs) { lhs == rhs; };

template <class A, class B>
  requires CanPrint<A> && CanPrint<B> && CanCompare<A> && CanCompare<B>

class Pair {
 public:
  A first;
  B second;

  explicit Pair(A first_value, B second_value)
      : first(first_value), second(second_value) {}

  bool operator==(const Pair& equivalent) const {
    return first == equivalent.first && second == equivalent.second;
  }

  Pair<B, A> swap_parts() const { return Pair(second, first); }

  friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
    return os << '(' << pair.first << ", " << pair.second << ')';
  }
};

bool TransInInt(const std::string& text, int& number) {
  std::istringstream input(text);
  char rest;
  if (!(input >> number)) {
    return false;
  }
  if (input >> rest) {
    return false;
  }
  return true;
}

template <class T>
void Print(const std::vector<T>& pairs) {
  for (size_t i = 0; i < pairs.size(); ++i) {
    if (i > 0) {
      std::cout << " " << pairs[i];
    } else {
      std::cout << pairs[i];
    }
  }
  std::cout << "\n";
}

template <class T>
bool CheckIndex(const std::vector<T>& pairs, const std::string& text,
                int& index) {
  if (!TransInInt(text, index)) {
    return false;
  }
  return index >= 0 && index < static_cast<int>(pairs.size());
}

template <class T>
void ComparePairs(const std::vector<T>& pairs, const std::string& left_text,
                  const std::string& right_text) {
  int left = 0;
  int right = 0;
  if (!CheckIndex(pairs, left_text, left) ||
      !CheckIndex(pairs, right_text, right)) {
    std::cout << "error\n";
    return;
  }
  if (pairs[left] == pairs[right]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

template <class T>
void PrintSwap(const std::vector<T>& pairs, const std::string& index_text) {
  int index = 0;
  if (!CheckIndex(pairs, index_text, index)) {
    std::cout << "error\n";
    return;
  }
  std::cout << pairs[index].swap_parts() << "\n";
}

void CheckRoom(const std::vector<std::string>& words,
               std::vector<Pair<std::string, int>>& room) {
  const std::string& command = words[0];
  if (command == "put" && words.size() == 4) {
    int auditorium = 0;
    if (TransInInt(words[3], auditorium)) {
      room.push_back(Pair(words[2], auditorium));
    } else {
      std::cout << "error\n";
    }
  } else if (command == "print" && words.size() == 2) {
    Print(room);
  } else if (command == "find" && words.size() == 3) {
    for (const auto& pair : room) {
      if (pair.first == words[2]) {
        std::cout << pair;
        std::cout << "\n";
        return;
      }
    }
    std::cout << "error\n";
  } else if (command == "eq" && words.size() == 4) {
    ComparePairs(room, words[2], words[3]);
  } else if (command == "swap" && words.size() == 3) {
    PrintSwap(room, words[2]);
  } else {
    std::cout << "error\n";
  }
}

void CheckCourse(const std::vector<std::string>& words,
                 std::vector<Pair<int, std::string>>& course) {
  const std::string& command = words[0];
  if (command == "put" && words.size() == 4) {
    int slot = 0;
    if (TransInInt(words[2], slot)) {
      course.push_back(Pair(slot, words[3]));
    } else {
      std::cout << "error\n";
    }
  } else if (command == "print" && words.size() == 2) {
    Print(course);
  } else if (command == "find" && words.size() == 3) {
    int slot = 0;
    if (TransInInt(words[2], slot)) {
      for (const Pair<int, std::string>& pair : course) {
        if (pair.first == slot) {
          std::cout << pair;
          std::cout << "\n";
          return;
        }
      }
    }
    std::cout << "error\n";
  } else if (command == "eq" && words.size() == 4) {
    ComparePairs(course, words[2], words[3]);
  } else if (command == "swap" && words.size() == 3) {
    PrintSwap(course, words[2]);
  } else {
    std::cout << "error\n";
  }
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::vector<std::string> words;
    std::string word;
    while (input >> word) {
      words.push_back(word);
    }
    if (words.empty()) {
      continue;
    }
    if (words[0] == "quit") {
      break;
    }
    if (words.size() >= 2 && words[1] == "room") {
      CheckRoom(words, room);
    } else if (words.size() >= 2 && words[1] == "course") {
      CheckCourse(words, course);
    } else {
      std::cout << "error\n";
    }
  }
}