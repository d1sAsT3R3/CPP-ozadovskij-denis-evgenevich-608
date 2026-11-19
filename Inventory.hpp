#pragma once
#include <iostream>

#include "Error.hpp"

class InventoryItem {
 public:
  virtual std::string describe() const = 0;
  virtual std::string name() const = 0;
  virtual std::string id() const = 0;
  virtual bool noviceFriendly() const { return false; }
  virtual ~InventoryItem() = default;
};

inline bool operator<(const InventoryItem& lhs, const InventoryItem& rhs) {
    return lhs.id() < rhs.id();
}

inline std::ostream& operator<<(std::ostream& os, const InventoryItem& element) {
    return os << element.describe();
}

class NamedItem : public InventoryItem {
  std::string id_;
  std::string name_;

 public:
  NamedItem(std::string id, std::string name)
      : id_(std::move(id)), name_(std::move(name)) {
    if (id_.empty()) throw IDError();
  }
  virtual std::string id() const override { return id_; }
  virtual std::string name() const override { return name_; }
  virtual std::string describe() const override { return id_ + " " + name_; }
  virtual ~NamedItem() = default;
};


class EnergyConsumer {
public:
    virtual double energy() const = 0;
    virtual ~EnergyConsumer() = default;
};