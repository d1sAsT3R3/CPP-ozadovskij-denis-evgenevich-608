#pragma once
#include <memory>
#include "Engine.hpp"
#include "Inventory.hpp"

class ModelSpec {
  std::string model_;
  int score_;

 public:
  ModelSpec(std::string model, const int score)
      : model_(std::move(model)), score_(score) {
    if (score < 1 || score > 10) throw ScoreError();
  }
  const std::string& model() const { return model_; }
  const int score() const { return score_; }
};

class Rental : virtual public NamedItem {
  std::shared_ptr<const ModelSpec> spec_;

 public:
  Rental(const std::string& id, const std::string& name,
         std::shared_ptr<const ModelSpec> spec)
      : NamedItem(id, name), spec_(std::move(spec)) {
    if (!spec_) throw FleetError("rental must have a model spec");
  }
  bool noviceFriendly() const override { return spec_->score() >= 6; }
  const ModelSpec& spec() const { return *spec_; }
};

class PoweredItem : virtual public NamedItem, public EnergyConsumer {
  std::unique_ptr<Engine> engine_;

 public:
  PoweredItem(const std::string& id, const std::string& name,
              std::unique_ptr<Engine> engine)
      : NamedItem(id, name), engine_(std::move(engine)) {
    if (!engine_) throw FleetError("item must have an engine");
  }
  double energy() const override { return engine_->energy(); }
};

class Bike : public Rental {
 public:
  Bike(const std::string& id, const std::string& name,
       std::shared_ptr<const ModelSpec> spec)
      : NamedItem(id, name), Rental(id, name, std::move(spec)) {}
};

class Transport : public Rental, public PoweredItem {
 public:
  Transport(const std::string& id, const std::string& name,
            std::unique_ptr<Engine> engine,
            std::shared_ptr<const ModelSpec> spec)
      : NamedItem(id, name),
        Rental(id, name, std::move(spec)),
        PoweredItem(id, name, std::move(engine)) {}
};

class ElectricScooter : public Transport {
 public:
  ElectricScooter(const std::string& id, const std::string& name,
                  const double energy, std::shared_ptr<const ModelSpec> spec)
      : NamedItem(id, name),
        Transport(id, name, std::make_unique<ElectricEngine>(energy),
                  std::move(spec)) {}
};

class ElectricBike : public Transport {
 public:
  ElectricBike(const std::string& id, const std::string& name, double energy,
               std::shared_ptr<const ModelSpec> spec)
      : NamedItem(id, name),
        Transport(id, name, std::make_unique<ElectricEngine>(energy),
                  std::move(spec)) {}
};

class Car : public Transport {
  int doors_;

 public:
  Car(const std::string& id, const std::string& name, double energy,
      std::shared_ptr<const ModelSpec> spec, int doors)
      : NamedItem(id, name),
        Transport(id, name, std::make_unique<ElectricEngine>(energy),
                  std::move(spec)),
        doors_(doors) {
    if (doors_ < 2 || doors_ > 6) throw InvalidCapacity();
  }
  std::string describe() const override {
    return NamedItem::describe() + " car doors=" + std::to_string(doors_);
  }
  int doors() const { return doors_; }
};

class SportBike : public Transport {
  int maxSpeed_;

 public:
  SportBike(const std::string& id, const std::string& name, double energy,
            std::shared_ptr<const ModelSpec> spec, int maxSpeed)
      : NamedItem(id, name),
        Transport(id, name, std::make_unique<ElectricEngine>(energy),
                  std::move(spec)),
        maxSpeed_(maxSpeed) {
    if (maxSpeed_ < 25 || maxSpeed_ > 45) throw InvalidCapacity();
  }
  std::string describe() const override {
    return NamedItem::describe() +
           " sport max_speed=" + std::to_string(maxSpeed_) + "km/h";
  }
  int maxSpeed() const { return maxSpeed_; }
};