#pragma once
#include "Inventory.hpp"
#include "Registry.hpp"
#include <memory>
#include <ostream>
#include <string>
#include <vector>

class Park {
 public:
  static constexpr int kLogCap = 128;
  using RejectedLog = Registry<std::vector<std::string>, kLogCap>;

  void addTransport(std::unique_ptr<InventoryItem> item);
  void addThing(std::unique_ptr<InventoryItem> item);
  void remove(const std::string& id);

  std::size_t count() const { return items_.size(); }
  std::size_t countNovice() const;
  double totalEnergy() const;
  const InventoryItem* findById(const std::string& id) const;

  void printAll(std::ostream& os) const;
  void printNovice(std::ostream& os) const;
  void setFocus(const std::string& id);
  void showFocus(std::ostream& os) const;

  const RejectedLog& rejected() const { return rejectedLog_; }

 private:
  struct Entry {
    std::unique_ptr<InventoryItem> item;
    std::shared_ptr<int> beacon;
  };

  void insert(std::unique_ptr<InventoryItem> item);
  std::vector<const InventoryItem*> sortedView() const;

  std::vector<Entry> items_;
  RejectedLog rejectedLog_;
  std::weak_ptr<int> focusBeacon_;
  const InventoryItem* focusItem_ = nullptr;
  bool focusSet_ = false;
};