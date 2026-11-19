#include "ServiceCenter.hpp"
#include "Error.hpp"
#include <algorithm>
#include <string>
#include <cctype>

bool ServiceCenter::isBroken(const InventoryItem& item) {
  std::string name = item.name();
  std::transform(name.begin(), name.end(), name.begin(), [](char letter) {
    return static_cast<char>(std::tolower(letter));
  });
  return name.find("broke") != std::string::npos;
}

void ServiceCenter::inspect(const InventoryItem& item) {
  if (isBroken(item)) throw InspectionRejected();
}