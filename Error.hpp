#include <exception>
#include <string>

class LabError : public std::exception {
  std::string command;

 public:
  explicit LabError(std::string line) : command(std::move(line)) {}
  const char* what() const noexcept override { return command.c_str(); }
};

class ParseError : public LabError {
 public:
  ParseError(const std::string& text) : LabError(text) {}
};

class RangeError : public LabError {
 public:
  RangeError() : LabError("invalid score") {}
};

class StateError : public LabError {
 public:
  StateError() : LabError("journal is empty") {}
};

class DuplicatedError : public LabError {
 public:
  DuplicatedError() : LabError("you can`t add duplicate id") {}
};
