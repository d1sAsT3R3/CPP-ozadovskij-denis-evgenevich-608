#pragma once
#include <exception>
#include <string>

class FleetError : public std::exception {
  std::string command;

 public:
  explicit FleetError(std::string line) : command(std::move(line)) {}
  const char* what() const noexcept override { return command.c_str(); }
};


// блок 1) - невозможный аргумент
class InvalidArgument : public FleetError {
  using FleetError::FleetError;
};

class ScoreError : public InvalidArgument {
 public:
  ScoreError() : InvalidArgument("invalid number") {}
};

class EnergyError : public InvalidArgument {
 public:
  EnergyError() : InvalidArgument("negative energy") {}
};

class IDError : public InvalidArgument {
 public:
  IDError() : InvalidArgument("invalid ID") {}
};

class RegistryOverflow : public InvalidArgument {
 public:
  RegistryOverflow(const int MaxTransports)
      : InvalidArgument("you can`t registry over " +
                        std::to_string(MaxTransports) + " transport") {}
};

class OutOfRange : public InvalidArgument {
 public:
  OutOfRange() : InvalidArgument("index out of range") {}
};

class InvalidCapacity : public InvalidArgument {
 public:
  InvalidCapacity() : InvalidArgument("invalid capacity") {}
};
//конец блока 1)


//блок 2) - ошибка в Park.cpp
class InspectionRejected : public FleetError {
 public:
  InspectionRejected() : FleetError("inspection rejected") {}
};

class DuplicateId : public FleetError {
 public:
  DuplicateId() : FleetError("duplicate id") {}
};

class NotFound : public FleetError {
 public:
  NotFound() : FleetError("no such id") {}
};
// конец блока 2)