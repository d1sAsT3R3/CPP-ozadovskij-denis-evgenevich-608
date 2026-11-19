#pragma once
#include "Error.hpp"
#include "ServiceCenter.hpp"
#include "Park.hpp"
#include <algorithm>

void Park::addTransport(std::unique_ptr<InventoryItem> item) {
    if (item == nullptr) throw FleetError("null item");
    try {
        ServiceCenter::inspect(*item);
    }
    catch (const InspectionRejected&) {
        if (rejectedLog_.size() < kLogCap) rejectedLog_.add(item->id());
        throw;
    }
    insert(std::move(item));
}

void Park::addThing(std::unique_ptr<InventoryItem> item) {
    insert(std::move(item));
}

void Park::insert(std::unique_ptr<InventoryItem> item) {
    if (item == nullptr) throw FleetError("null item");
    if (findById(item->id()) != nullptr) throw DuplicateId();
    items_.push_back(Entry{std::move(item), std::make_shared<int>(0)});
}

void Park::remove(const std::string& id) {
    bool found = false;
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if (it->item->id() == id) {
            items_.erase(it);
            found = true;
            break;
        }
    }
    if (!found) throw NotFound();
}

std::size_t Park::countNovice() const {
    std::size_t count = 0;
    for (const auto& entry : items_) {
        if (entry.item->noviceFriendly()) count++;
    }
    return count;
}

double Park::totalEnergy() const {
    double total = 0;
    for (const auto& entry : items_) {
        const EnergyConsumer* consumer = dynamic_cast<const EnergyConsumer*>(entry.item.get());
        if (consumer != nullptr) total += consumer->energy();
    }
    return total;
}

const InventoryItem* Park::findById(const std::string& id) const {
    for (const auto& entry : items_) {
        if (entry.item->id() == id) return entry.item.get();
    }
    return nullptr;
}

std::vector<const InventoryItem*> Park::sortedView() const {
    std::vector<const InventoryItem*> sortedItems;
    for (const auto& entry : items_) sortedItems.push_back(entry.item.get());
    std::sort(sortedItems.begin(), sortedItems.end(),
        [](const InventoryItem* first, const InventoryItem* second) {
            return *first < *second;
        });
    return sortedItems;
}

void Park::printAll(std::ostream& os) const {
    std::vector<const InventoryItem*> sortedItems = sortedView();
    for (const InventoryItem* item : sortedItems) os << *item << '\n';
}

void Park::printNovice(std::ostream& os) const {
    std::vector<const InventoryItem*> sortedItems = sortedView();
    for (const InventoryItem* item : sortedItems) {
        if (item->noviceFriendly()) os << *item << '\n';
    }
}

void Park::setFocus(const std::string& id) {
    bool found = false;
    for (const auto& entry : items_) {
        if (entry.item->id() == id) {
            focusBeacon_ = entry.beacon;
            focusItem_ = entry.item.get();
            focusSet_ = true;
            found = true;
            break;
        }
    }
    if (!found) throw NotFound();
}

void Park::showFocus(std::ostream& os) const {
    if (!focusSet_) {
        os << "removed\n";
    }
    else if (focusBeacon_.expired()) {
        os << "expired\n";
    }
    else {
        os << *focusItem_ << '\n';
    }
}