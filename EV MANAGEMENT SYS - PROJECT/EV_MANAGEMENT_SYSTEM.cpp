#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <iomanip>
#include <algorithm>
#include <cctype>

 using namespace std;

 

// ============================================================

// VEHICLE BASE CLASS

// ============================================================

class Vehicle {

protected:

    string name;

    double batteryCapacity;

    double currentCharge;

 

public:

    Vehicle(string n, double capacity, double charge)

        : name(n), batteryCapacity(capacity), currentCharge(charge) {}

 

    virtual ~Vehicle() {}

 

    virtual double getMaxACPower() const = 0;

    virtual double getMaxDCPower() const = 0;

 

    string getName() const {

        return name;

    }

 

    double getBatteryCapacity() const {

        return batteryCapacity;

    }

 

    double getCurrentCharge() const {

        return currentCharge;

    }

 

    friend ostream& operator<<(ostream& out, const Vehicle& v) {

        out << fixed << setprecision(1);

        out << "Vehicle          : " << v.name << "\n";

        out << "Battery Capacity : " << v.batteryCapacity << " kWh\n";

        out << "Current Charge   : " << v.currentCharge << " %\n";

        out << "Maximum AC Power : " << v.getMaxACPower() << " kW\n";

        out << "Maximum DC Power : " << v.getMaxDCPower() << " kW\n";

        return out;

    }

};

 

// ============================================================

// DERIVED VEHICLE CLASSES - RUNTIME POLYMORPHISM

// ============================================================

class TataNexon : public Vehicle {

public:

    TataNexon() : Vehicle("Tata Nexon EV", 45.0, 20.0) {}

 

    double getMaxACPower() const override {

        return 7.2;

    }

 

    double getMaxDCPower() const override {

        return 60.0;

    }

};

 

class MGZSEV : public Vehicle {

public:

    MGZSEV() : Vehicle("MG ZS EV", 50.3, 20.0) {}

 

    double getMaxACPower() const override {

        return 7.4;

    }

 

    double getMaxDCPower() const override {

        return 50.0;

    }

};

 

class HyundaiKona : public Vehicle {

public:

    HyundaiKona() : Vehicle("Hyundai Kona EV", 39.2, 20.0) {}

 

    double getMaxACPower() const override {

        return 7.2;

    }

 

    double getMaxDCPower() const override {

        return 50.0;

    }

};

 

class MahindraXUV400 : public Vehicle {

public:

    MahindraXUV400() : Vehicle("Mahindra XUV400", 39.4, 20.0) {}

 

    double getMaxACPower() const override {

        return 7.2;

    }

 

    double getMaxDCPower() const override {

        return 50.0;

    }

};

// ============================================================
// CUSTOM VEHICLE - DETAILS ENTERED BY THE USER
// ============================================================
class CustomVehicle : public Vehicle {

private:

    double maxACPower;

    double maxDCPower;

public:

    CustomVehicle(string n, double capacity, double charge,
                  double acPower, double dcPower)

        : Vehicle(n, capacity, charge),
          maxACPower(acPower), maxDCPower(dcPower) {}

    double getMaxACPower() const override {

        return maxACPower;

    }

    double getMaxDCPower() const override {

        return maxDCPower;

    }

};

 

// ============================================================

// TEMPLATE FUNCTION

// ============================================================

template <typename T>

T calculateChargingTime(T energyRequired, T chargingPower) {

    if (chargingPower <= 0)

        return 0;

 

    return energyRequired / chargingPower;

}

 

// ============================================================

// UTILITY FUNCTION

// ============================================================

string toLowerCase(string text) {

    transform(text.begin(), text.end(), text.begin(),

              [](unsigned char c) {

                  return static_cast<char>(tolower(c));

              });

 

    return text;

}

// ============================================================
// INPUT HELPER - READS A VALID NUMBER WITHIN A RANGE
// ============================================================
double readNumber(const string& prompt, double minValue,
                  double maxValue, bool includeMin) {

    while (true) {

        cout << prompt;

        double value;

        if (cin >> value) {

            cin.ignore(10000, '\n');

            bool aboveMin = includeMin ? (value >= minValue)
                                       : (value > minValue);

            if (aboveMin && value <= maxValue)
                return value;

        } else {

            cin.clear();

            cin.ignore(10000, '\n');

        }

        if (includeMin)
            cout << "Invalid value. Enter a number between "
                 << minValue << " and " << maxValue << ".\n";
        else
            cout << "Invalid value. Enter a number greater than "
                 << minValue << " and up to " << maxValue << ".\n";

    }

}

 

// ============================================================

// CHARGING STATION CLASS

// ============================================================

class ChargingStation {

private:

    double acNormalPower = 7.2;

    double acFastPower = 22.0;

    double dcFastPower = 50.0;

    double acNormalRate = 15.0;   // Rs. per kWh

    double acFastRate = 17.0;     // Rs. per kWh

    double dcFastRate = 20.0;     // Rs. per kWh

 

    map<string, shared_ptr<Vehicle>> vehicleDatabase;

 

public:

    ChargingStation() {

        vehicleDatabase["tata nexon ev"] = make_shared<TataNexon>();

        vehicleDatabase["mg zs ev"] = make_shared<MGZSEV>();

        vehicleDatabase["hyundai kona ev"] = make_shared<HyundaiKona>();

        vehicleDatabase["mahindra xuv400"] = make_shared<MahindraXUV400>();

    }

 

    // --------------------------------------------------------

    // Display predefined vehicles

    // --------------------------------------------------------

    void showVehicles() const {

        cout << "\n============================================================\n";

        cout << "                    AVAILABLE VEHICLES\n";

        cout << "============================================================\n";

        cout << "1. Tata Nexon EV\n";

        cout << "2. MG ZS EV\n";

        cout << "3. Hyundai Kona EV\n";

        cout << "4. Mahindra XUV400\n";

        cout << "5. Other Vehicle\n";

    }

 

    // --------------------------------------------------------

    // Search vehicle using map

    // --------------------------------------------------------

    shared_ptr<Vehicle> findVehicle(const string& model) const {

        string key = toLowerCase(model);

 

        auto it = vehicleDatabase.find(key);

 

        if (it != vehicleDatabase.end())

            return it->second;

 

        return nullptr;

    }

 

    // --------------------------------------------------------

    // Add a vehicle that is not stored in the database

    // --------------------------------------------------------

    shared_ptr<Vehicle> addCustomVehicle(const string& model) {

        cout << "\n============================================================\n";

        cout << "               ENTER VEHICLE BATTERY DETAILS\n";

        cout << "============================================================\n";

        cout << "Vehicle : " << model << "\n\n";

        double capacity =
            readNumber("Battery capacity (kWh)         : ", 0.0, 200.0, false);

        double charge =
            readNumber("Current charge (0-99 %)        : ", 0.0, 99.0, true);

        double acPower =
            readNumber("Maximum AC power (kW)          : ", 0.0, 43.0, false);

        double dcPower =
            readNumber("Maximum DC power (kW)          : ", 0.0, 350.0, false);

        shared_ptr<Vehicle> vehicle =
            make_shared<CustomVehicle>(model, capacity, charge,
                                       acPower, dcPower);

        // Remember the vehicle so it can be found again by name.
        vehicleDatabase[toLowerCase(model)] = vehicle;

        cout << "\nVehicle details saved. You can now use the charging station.\n";

        return vehicle;

    }

 

    // --------------------------------------------------------

    // Vehicle selection

    // --------------------------------------------------------

    shared_ptr<Vehicle> selectVehicle() {

        while (true) {

            showVehicles();

 

            cout << "\nEnter your choice (1-5): ";

 

            int choice;

 

            if (!(cin >> choice)) {

                cin.clear();

                cin.ignore(10000, '\n');

 

                cout << "\nInvalid input. Please enter a number from 1 to 5.\n";

                continue;

            }

 

            cin.ignore(10000, '\n');

 

            if (choice >= 1 && choice <= 4) {

                if (choice == 1)

                    return vehicleDatabase.at("tata nexon ev");

 

                if (choice == 2)

                    return vehicleDatabase.at("mg zs ev");

 

                if (choice == 3)

                    return vehicleDatabase.at("hyundai kona ev");

 

                if (choice == 4)

                    return vehicleDatabase.at("mahindra xuv400");

            }

 

            if (choice == 5) {

                while (true) {

                    string model;

 

                    cout << "\nEnter vehicle model name: ";

                    getline(cin, model);

 

                    if (model.empty()) {

                        cout << "\nVehicle name cannot be empty.\n";

                    } else {

                        shared_ptr<Vehicle> vehicle = findVehicle(model);

 

                        if (vehicle != nullptr) {

                            return vehicle;

                        }

 

                        cout << "\nVehicle not found in the station database.\n";

                        cout << "Charging cannot be started because the vehicle's\n";

                        cout << "battery and charging specifications are unknown.\n";

 

                        cout << "\n1. Try Again";

                        cout << "\n2. Add Vehicle Details";

                        cout << "\n3. Exit";

                        cout << "\nEnter your choice: ";

 

                        int retryChoice;

 

                        if (!(cin >> retryChoice)) {

                            cin.clear();

                            cin.ignore(10000, '\n');

 

                            cout << "\nInvalid choice. Returning to vehicle selection.\n";

                            continue;

                        }

 

                        cin.ignore(10000, '\n');

 

                        if (retryChoice == 1) {

                            continue;

                        }

 

                        if (retryChoice == 2) {

                            return addCustomVehicle(model);

                        }

 

                        if (retryChoice == 3) {

                            return nullptr;

                        }

 

                        cout << "\nInvalid choice. Please select 1, 2 or 3.\n";

                    }

                }

            }

 

            cout << "\nInvalid choice. Please select 1 to 5.\n";

        }

    }

 

    // --------------------------------------------------------

    // Target charge selection

    // --------------------------------------------------------

    double chooseTargetPercentage(double currentCharge) const {

        while (true) {

            cout << "\n============================================================\n";

            cout << "                     CHARGING TARGET\n";

            cout << "============================================================\n";

            cout << "1. Charge to 50%\n";

            cout << "2. Charge to 80%\n";

            cout << "3. Full Charge (100%)\n";

            cout << "4. Custom Percentage\n";

 

            cout << "\nSelect your charging target: ";

 

            int choice;

 

            if (!(cin >> choice)) {

                cin.clear();

                cin.ignore(10000, '\n');

 

                cout << "\nInvalid input. Please enter 1 to 4.\n";

                continue;

            }

 

            if (choice >= 1 && choice <= 3) {

                double target = (choice == 1) ? 50.0
                              : (choice == 2) ? 80.0 : 100.0;

                if (target > currentCharge)
                    return target;

                cout << "\nTarget percentage must be greater than current charge ("
                     << currentCharge << "%).\n";

                continue;

            }

 

            if (choice == 4) {

                double percentage;

 

                cout << "Enter target percentage ("
                     << static_cast<int>(currentCharge) + 1 << "-100): ";

 

                if (!(cin >> percentage)) {

                    cin.clear();

                    cin.ignore(10000, '\n');

 

                    cout << "\nInvalid percentage.\n";

                    continue;

                }

 

                if (percentage > currentCharge && percentage <= 100.0)

                    return percentage;

 

                cout << "\nTarget percentage must be greater than current charge "

                     << "and not more than 100%.\n";

                continue;

            }

 

            cout << "\nInvalid choice. Please select 1 to 4.\n";

        }

    }

 

    // --------------------------------------------------------

    // Display time

    // --------------------------------------------------------

    void displayTime(double hours) const {

        int totalMinutes = static_cast<int>(hours * 60 + 0.5);

 

        int h = totalMinutes / 60;

        int m = totalMinutes % 60;

 

        cout << h << " hr " << m << " min";

    }

 

    // --------------------------------------------------------

    // Select charging type

    // --------------------------------------------------------

    int chooseChargingType(shared_ptr<Vehicle> vehicle,

                           double targetPercentage) const {

        double energyRequired =

            vehicle->getBatteryCapacity() *

            (targetPercentage - vehicle->getCurrentCharge()) / 100.0;

 

        double normalActualPower =

            min(acNormalPower, vehicle->getMaxACPower());

 

        double fastACActualPower =

            min(acFastPower, vehicle->getMaxACPower());

 

        double dcActualPower =

            min(dcFastPower, vehicle->getMaxDCPower());

 

        double normalTime =

            calculateChargingTime(energyRequired, normalActualPower);

 

        double fastACTime =

            calculateChargingTime(energyRequired, fastACActualPower);

 

        double dcTime =

            calculateChargingTime(energyRequired, dcActualPower);

 

        cout << "\n============================================================\n";

        cout << "                 AVAILABLE CHARGING OPTIONS\n";

        cout << "============================================================\n";

        cout << "Vehicle           : " << vehicle->getName() << "\n";

        cout << fixed << setprecision(2);

        cout << "Current Battery   : " << vehicle->getCurrentCharge() << "%\n";

        cout << "Target Battery    : " << targetPercentage << "%\n";

        cout << "Energy Required   : " << energyRequired << " kWh\n";

 

        int optionNumber = 1;

 

        int normalOption = optionNumber++;

 

        cout << "\n" << normalOption << ". AC Normal Charging";

        cout << "\n   Station Provides : " << fixed << setprecision(2)

             << acNormalPower << " kW";

        cout << "\n   Vehicle Draws    : " << normalActualPower << " kW";

        cout << "\n   Estimated Time   : ";

        displayTime(normalTime);

        cout << "\n";

 

        int fastACOption = -1;

 

        // Show AC Fast only when it actually gives more charging power

        // than AC Normal for the selected vehicle.

        if (fastACActualPower > normalActualPower) {

            fastACOption = optionNumber++;

 

            cout << "\n" << fastACOption << ". AC Fast Charging";

            cout << "\n   Station Provides : " << acFastPower << " kW";

            cout << "\n   Vehicle Draws    : " << fastACActualPower << " kW";

            cout << "\n   Estimated Time   : ";

            displayTime(fastACTime);

            cout << "\n";

        }

 

        int dcOption = optionNumber++;

 

        cout << "\n" << dcOption << ". DC Fast Charging";

        cout << "\n   Station Provides : " << dcFastPower << " kW";

        cout << "\n   Vehicle Draws    : " << dcActualPower << " kW";

        cout << "\n   Estimated Time   : ";

        displayTime(dcTime);

        cout << "\n";

 

        cout << "\nSelect your charging option: ";

 

        int choice;

 

        while (true) {

            if (!(cin >> choice)) {

                cin.clear();

                cin.ignore(10000, '\n');

 

                cout << "Invalid input. Enter a valid option: ";

                continue;

            }

 

            if (choice == normalOption)

                return 1;

 

            if (choice == fastACOption)

                return 2;

 

            if (choice == dcOption)

                return 3;

 

            cout << "Invalid option. Please select a displayed option: ";

        }

    }

 

    // --------------------------------------------------------

    // Start charging and generate bill

    // --------------------------------------------------------

    void startCharging(shared_ptr<Vehicle> vehicle,

                       double targetPercentage) const {

        double energyRequired =

            vehicle->getBatteryCapacity() *

            (targetPercentage - vehicle->getCurrentCharge()) / 100.0;

 

        int chargingType =

            chooseChargingType(vehicle, targetPercentage);

 

        double stationPower = 0.0;

        double vehiclePower = 0.0;

        double ratePerKWh = 0.0;

        string chargingName;

 

        if (chargingType == 1) {

            stationPower = acNormalPower;

            vehiclePower = vehicle->getMaxACPower();

            ratePerKWh = acNormalRate;

            chargingName = "AC Normal";

        }

        else if (chargingType == 2) {

            stationPower = acFastPower;

            vehiclePower = vehicle->getMaxACPower();

            ratePerKWh = acFastRate;

            chargingName = "AC Fast";

        }

        else {

            stationPower = dcFastPower;

            vehiclePower = vehicle->getMaxDCPower();

            ratePerKWh = dcFastRate;

            chargingName = "DC Fast";

        }

 

        // Actual power is limited by whichever is lower:

        // station capability or vehicle capability.

        double actualChargingPower =

            min(stationPower, vehiclePower);

 

        double chargingTime =

            calculateChargingTime(energyRequired,

                                  actualChargingPower);

 

        double cost = energyRequired * ratePerKWh;

 

        cout << "\n============================================================\n";

        cout << "                  CHARGING SUMMARY\n";

        cout << "============================================================\n";

 

        cout << fixed << setprecision(2);

        cout << "Vehicle             : " << vehicle->getName() << "\n";

        cout << "Charging Type       : " << chargingName << "\n";

        cout << "Target Charge       : " << targetPercentage << " %\n";

        cout << "Energy Required     : " << energyRequired << " kWh\n";

        cout << "Station Provides    : " << stationPower << " kW\n";

        cout << "Vehicle Maximum     : " << vehiclePower << " kW\n";

        cout << "Vehicle Draws       : " << actualChargingPower << " kW\n";

        cout << "Estimated Time      : ";

        displayTime(chargingTime);

        cout << "\n";

        cout << "Charging Cost       : Rs. " << cost << "\n";

 

        cout << "\n------------------------------------------------------------\n";

        cout << "Start charging? (Y/N): ";

 

        char confirm;

        cin >> confirm;

 

        if (confirm == 'Y' || confirm == 'y') {

            cout << "\nCharging started successfully.\n";

            cout << "Please do not disconnect the vehicle during charging.\n";

 

            cout << "\n============================================================\n";

            cout << "                    CHARGING BILL\n";

            cout << "============================================================\n";

            cout << "Vehicle             : " << vehicle->getName() << "\n";

            cout << "Charging Type       : " << chargingName << "\n";

            cout << "Energy Delivered    : " << energyRequired << " kWh\n";

            cout << "Station Provides    : " << stationPower << " kW\n";

            cout << "Vehicle Draws       : " << actualChargingPower << " kW\n";

            cout << "Estimated Time      : ";

            displayTime(chargingTime);

            cout << "\n";

            cout << "Rate                : Rs. " << ratePerKWh << " / kWh\n";

            cout << "Total Cost          : Rs. " << cost << "\n";

            cout << "============================================================\n";

        }

        else {

            cout << "\nCharging cancelled.\n";

        }

    }

};

 

// ============================================================

// MAIN FUNCTION

// ============================================================

int main() {

    ChargingStation station;

 

    cout << "============================================================\n";

    cout << "       ELECTRIC VEHICLE CHARGING STATION MANAGEMENT SYSTEM\n";

    cout << "============================================================\n";

 

    shared_ptr<Vehicle> vehicle = station.selectVehicle();

 

    // IMPORTANT:

    // If the user selects Other Vehicle and enters an unknown

    // model, selectVehicle() returns nullptr only after the user

    // explicitly chooses Exit.

    if (vehicle == nullptr) {

        cout << "\nThank you for using the EV Charging Station.\n";

        return 0;

    }

 

    cout << "\n============================================================\n";

    cout << "                 VEHICLE INFORMATION\n";

    cout << "============================================================\n";

    cout << *vehicle;

 

    double targetPercentage =

        station.chooseTargetPercentage(vehicle->getCurrentCharge());

 

    station.startCharging(vehicle, targetPercentage);

 

    cout << "\n\nThank you for using the EV Charging Station.\n";

 

    return 0;

}