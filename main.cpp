#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include "Error.hpp"
#include "Park.hpp"
#include "Things.hpp"
#include "Transport.hpp"

static void checkInput() {
    if (!std::cin) throw FleetError("not enough arguments");
}

static double parseEnergy(const std::string& s) {
    try {
        double v = std::stod(s);
        if (v < 0) throw EnergyError();
        return v;
    } catch (const FleetError&) {
        throw;
    } catch (...) {
        throw EnergyError();
    }
}

static int parseScore(const std::string& s) {
    try {
        return std::stoi(s);
    } catch (...) {
        throw ScoreError();
    }
}

static int parseDoors(const std::string& s) {
    try {
        int v = std::stoi(s);
        if (v < 2 || v > 6) throw InvalidCapacity();
        return v;
    } catch (const FleetError&) {
        throw;
    } catch (...) {
        throw InvalidCapacity();
    }
}

static int parseSpeed(const std::string& s) {
    try {
        int v = std::stoi(s);
        if (v < 25 || v > 45) throw InvalidCapacity();
        return v;
    } catch (const FleetError&) {
        throw;
    } catch (...) {
        throw InvalidCapacity();
    }
}

int main() {
    Park park;
    std::string command;

    while (std::cin >> command) {
        try {
            if (command == "quit") break;

            if (command == "add") {
                std::string kind, id, name;
                std::cin >> kind >> id >> name;
                checkInput();

                if (kind == "scooter") {
                    std::string es, ss;
                    std::cin >> es >> ss;
                    checkInput();
                    park.addTransport(std::make_unique<ElectricScooter>(
                        id, name, parseEnergy(es),
                        std::make_shared<ModelSpec>(name, parseScore(ss))));
                }
                else if (kind == "ebike") {
                    std::string es, ss;
                    std::cin >> es >> ss;
                    checkInput();
                    park.addTransport(std::make_unique<ElectricBike>(
                        id, name, parseEnergy(es),
                        std::make_shared<ModelSpec>(name, parseScore(ss))));
                }
                else if (kind == "bike") {
                    std::string ss;
                    std::cin >> ss;
                    checkInput();
                    park.addTransport(std::make_unique<Bike>(
                        id, name,
                        std::make_shared<ModelSpec>(name, parseScore(ss))));
                }
                else if (kind == "car") {
                    std::string es, ss, ds;
                    std::cin >> es >> ss >> ds;
                    checkInput();
                    park.addTransport(std::make_unique<Car>(
                        id, name, parseEnergy(es),
                        std::make_shared<ModelSpec>(name, parseScore(ss)),
                        parseDoors(ds)));
                }
                else if (kind == "sportbike") {
                    std::string es, ss, vs;
                    std::cin >> es >> ss >> vs;
                    checkInput();
                    park.addTransport(std::make_unique<SportBike>(
                        id, name, parseEnergy(es),
                        std::make_shared<ModelSpec>(name, parseScore(ss)),
                        parseSpeed(vs)));
                }
                else if (kind == "helmet") {
                    park.addThing(std::make_unique<Helmet>(id, name));
                }
                else if (kind == "dock") {
                    std::string es;
                    std::cin >> es;
                    checkInput();
                    park.addThing(std::make_unique<DockStation>(
                        id, name, parseEnergy(es)));
                }
                else {
                    throw FleetError("unknown kind: " + kind);
                }
            }
            else if (command == "energy") {
                std::cout << std::fixed << std::setprecision(1)
                          << park.totalEnergy() << '\n';
            }
            else if (command == "novice") {
                park.printNovice(std::cout);
            }
            else if (command == "list") {
                park.printAll(std::cout);
            }
            else if (command == "count_novice") {
                std::cout << park.countNovice() << '\n';
            }
            else if (command == "rejected") {
                std::cout << park.rejected();
            }
            else if (command == "focus") {
                std::string id;
                std::cin >> id;
                checkInput();
                park.setFocus(id);
            }
            else if (command == "show_focus") {
                park.showFocus(std::cout);
            }
            else if (command == "remove") {
                std::string id;
                std::cin >> id;
                checkInput();
                park.remove(id);
            }
            else {
                throw FleetError("unknown command: " + command);
            }
        }
        catch (const FleetError& e) {
            std::cerr << "error: " << e.what() << '\n';
            std::string rest;
            std::getline(std::cin, rest);
        }
    }
}