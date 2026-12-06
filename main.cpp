#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

#include "Error.hpp"

class Draft {
 private:
  char* data;
  size_t size;
  size_t capacity;

  void AppendChars(const char* text, size_t length) {
    if (length != 0) {
      if (capacity < size + length) {
        if (capacity == 0) {
          capacity = size + length;
        }
        while (capacity < size + length) {
          capacity *= 2;
        }
        char* new_data = new char[capacity];
        if (size > 0) {
          std::memcpy(new_data, data, size);
        }
        delete[] data;
        data = new_data;
      }
      std::memcpy(data + size, text, length);
      size += length;
    }
  }

 public:
  Draft() : data(nullptr), size(0), capacity(0) {}

  ~Draft() { delete[] data; }

  Draft(const Draft& destination) : data(nullptr), size(0), capacity(0) {
    if (destination.size > 0) {
      data = new char[destination.size];
      size = destination.size;
      capacity = destination.size;
      std::memcpy(data, destination.data, destination.size);
    }
  }

  Draft(Draft&& destination) noexcept
      : data(destination.data),
        size(destination.size),
        capacity(destination.capacity) {
    destination.data = nullptr;
    destination.size = 0;
    destination.capacity = 0;
  }

  void swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }

  Draft& operator=(const Draft& element) {
    Draft temp(element);
    swap(temp);
    return *this;
  }

  Draft& operator=(Draft&& element) noexcept {
    Draft temp(std::move(element));
    swap(temp);
    return *this;
  }

  void Append(const char* text) {
    if (text == nullptr) {
      return;
    }
    AppendChars(text, std::strlen(text));
  }

  void Append(const std::string& text) {
    AppendChars(text.data(), text.size());
  }

  void Clear() { size = 0; }

  friend std::ostream& operator<<(std::ostream& os, const Draft& draft) {
    if (draft.size == 0) {
      os << "(empty)";
    } else {
      os.write(draft.data, draft.size);
    }
    return os;
  }
};

Draft& GetDraft(std::map<std::string, Draft>& drafts, const std::string& name) {
  auto found = drafts.find(name);
  if (found == drafts.end()) {
    throw CommandError("no such draft");
  }
  return found->second;
}

void CheckCommand(std::map<std::string, Draft>& drafts,
                  const std::vector<std::string>& words) {
  const std::string& command = words[0];
  if (command == "new" && words.size() == 2) {
    drafts[words[1]] = Draft();
  } else if (command == "append" && words.size() == 3) {
    GetDraft(drafts, words[1]).Append(words[2]);
  } else if (command == "copy" && words.size() == 3) {
    Draft& destination = GetDraft(drafts, words[1]);
    Draft& source = GetDraft(drafts, words[2]);
    destination = source;
  } else if (command == "move" && words.size() == 3) {
    Draft& destination = GetDraft(drafts, words[1]);
    Draft& source = GetDraft(drafts, words[2]);
    destination = std::move(source);
  } else if (command == "show" && words.size() == 2) {
    std::cout << GetDraft(drafts, words[1]) << "\n";
  } else {
    throw CommandError("unknown command");
  }
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::vector<std::string> words;
    std::string word;
    while (input >> word) {
      words.push_back(word);
    }
    if (!words.empty()) {
      if (words[0] == "quit") {
        break;
      }
      try {
        CheckCommand(drafts, words);
      } catch (const BufferError&) {
        std::cout << "error\n";
      }
    }
  }
}