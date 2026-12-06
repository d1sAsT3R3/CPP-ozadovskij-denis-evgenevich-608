#include <iostream>

class PrinterGuard {
 private:
  std::string name_;
  static bool acquired_;

 public:
  explicit PrinterGuard(std::string name) : name_(std::move(name)) {
    if (acquired_) {
      throw std::runtime_error("resource is busy: " + name_);
    }
    acquired_ = true;
    std::cout << "acquired " << name_ << "\n";
  }

  ~PrinterGuard() {
    acquired_ = false;
    std::cout << "released " << name_ << "\n";
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;
  PrinterGuard(PrinterGuard&&) = delete;
  PrinterGuard& operator=(PrinterGuard&&) = delete;

  void Use() const {
    if (acquired_) {
      std::cout << "using " << name_ << "\n";
    }
  }

  void Rename(const std::string& new_name) {
    std::cout << "renamed " << name_ << " -> " << new_name << "\n";
    name_ = new_name;
  }

  static bool IsFree() { return !acquired_; }
};

bool PrinterGuard::acquired_ = false;

void PrintState() {
  if (PrinterGuard::IsFree()) {
    std::cout << "free\n";
  } else {
    std::cout << "busy\n";
  }
}

void NormalScenario() {
  {
    PrinterGuard guard("lab-printer");
    guard.Use();
  }
  PrintState();
}

void FailingScenario() {
  try {
    PrinterGuard guard("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << "\n";
  }
  PrintState();
}

void RenameScenario() {
  {
    PrinterGuard guard("lab-printer");
    guard.Rename("lab-printer-2");
    guard.Use();
  }
  PrintState();
}

int main() {
  NormalScenario();
  FailingScenario();
  RenameScenario();
}