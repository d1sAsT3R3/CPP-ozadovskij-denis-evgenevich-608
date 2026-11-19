#pragma once
#include "Inventory.hpp"

class ServiceCenter {
 public:
  static void inspect(const InventoryItem& item);

 private:
  static bool isBroken(const InventoryItem& item);
};