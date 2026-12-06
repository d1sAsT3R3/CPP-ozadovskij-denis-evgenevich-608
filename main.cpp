#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <vector>

#include "Error.hpp"

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 private:
  int course;

 public:
  explicit IsCourse(const int number) : course(number) {}

  bool operator()(const Request& request) const {
    return request.course == course;
  }
};

int TransInInt(const std::string& text) {
  std::istringstream input(text);
  int number = 0;
  char rest;
  if (!(input >> number) || (input >> rest)) {
    throw CommandError("invalid number");
  }
  return number;
}

void FilterRequests(std::vector<Request>& requests,
                    const std::function<bool(const Request&)>& predicate) {
  std::vector<Request> filtered_requests;
  for (const Request& request : requests) {
    if (predicate(request)) {
      filtered_requests.push_back(request);
    }
  }
  requests = filtered_requests;
}

void SortByPriority(std::vector<Request>& requests) {
  std::sort(requests.begin(), requests.end(),
            [](const Request& lhs, const Request& rhs) {
              return lhs.priority > rhs.priority;
            });
}

void PrintRequests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
  } else {
    for (size_t i = 0; i < requests.size(); i++) {
      if (i > 0) {
        std::cout << " " << requests[i].id << ":" << requests[i].course << ":"
                  << requests[i].priority;
      } else {
        std::cout << requests[i].id << ":" << requests[i].course << ":"
                  << requests[i].priority;
      }
    }
    std::cout << "\n";
  }
}

void CheckCommand(std::vector<Request>& requests,
                  const std::vector<std::string>& words) {
  const std::string& command = words[0];
  if (command == "add" && words.size() == 4) {
    Request request{TransInInt(words[1]), TransInInt(words[2]),
                    TransInInt(words[3])};
    requests.push_back(request);
  } else if (command == "print" && words.size() == 1) {
    PrintRequests(requests);
  } else if (command == "filter_course" && words.size() == 2) {
    FilterRequests(requests, IsCourse(TransInInt(words[1])));
  } else if (command == "sort_priority" && words.size() == 1) {
    SortByPriority(requests);
  } else if (command == "filter_priority" && words.size() == 2) {
    int min_priority = TransInInt(words[1]);
    FilterRequests(requests, [min_priority](const Request& request) {
      return request.priority >= min_priority;
    });
  } else {
    throw CommandError("unknown command");
  }
}

int main() {
  std::vector<Request> requests;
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
        CheckCommand(requests, words);
      } catch (const RequestError&) {
        std::cout << "error\n";
      }
    }
  }
}