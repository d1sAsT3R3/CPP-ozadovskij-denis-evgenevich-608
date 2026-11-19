#pragma once
#include "Inventory.hpp"
#include <string>

class Helmet : public NamedItem {
public:
    Helmet(std::string id, std::string name)
        : NamedItem(std::move(id), std::move(name)) {}
};

class DockStation : public NamedItem, public EnergyConsumer {
    double energy_;
public:
    DockStation(std::string id, std::string name, double energy)
        : NamedItem(std::move(id), std::move(name)), energy_(energy) {
        if (energy_ < 0) throw EnergyError();
    }
    double energy() const override { return energy_; }
};