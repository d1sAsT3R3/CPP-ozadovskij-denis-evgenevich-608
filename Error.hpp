#include <exception>
#include <string>

class RequestError : public std::exception {
  std::string command;

 public:
  explicit RequestError(std::string text) : command(std::move(text)) {}
  const char* what() const noexcept override { return command.c_str(); }
};

class CommandError : public RequestError {
 public:
  CommandError(const std::string& text) : RequestError(text) {}
};