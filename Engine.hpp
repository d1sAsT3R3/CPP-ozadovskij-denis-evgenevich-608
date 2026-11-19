#pragma once
#include "Inventory.hpp"
#include <string>

class Engine : public EnergyConsumer {
public:
    virtual std::string type() const = 0;
    ~Engine() override = default;
};

class ElectricEngine : public Engine {
    double energy_;
public:
    explicit ElectricEngine(double energy) : energy_(energy) {
        if (energy_ < 0) throw EnergyError();
    }
    double energy() const override { return energy_; }
    std::string type() const override { return "electric"; }
};

class DieselEngine : public Engine {
    double energy_;
public:
    explicit DieselEngine(double energy) : energy_(energy) {
        if (energy_ < 0) throw EnergyError();
    }
    double energy() const override { return energy_; }
    std::string type() const override { return "diesel"; }
};
