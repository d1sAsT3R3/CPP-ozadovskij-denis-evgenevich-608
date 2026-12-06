#include <exception>
#include <string>
 
class BufferError : public std::exception {
  std::string command;
 
 public:
  explicit BufferError(std::string line) : command(std::move(line)) {}
  const char* what() const noexcept override { return command.c_str(); }
};
 
class CommandError : public BufferError {
 public:
  CommandError(const std::string& text) : BufferError(text) {}
};
 