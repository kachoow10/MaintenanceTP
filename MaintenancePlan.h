#pragma once
#include <map>
#include "Equipment.h"

class MaintenancePlan {
private:
    string name;
    vector<Equipment*> equipments;
    map<string, Equipment*> index;

public:
    static int MAX_EQUIPMENTS;

    MaintenancePlan(string n) {
        name = n;
    }

    string getName() const { return name; }

    void listEquipments() const {
        cout << "=== Plan : " << name << " (" << equipments.size() << " equipements) ===" << endl;
        for (int i = 0; i < (int)equipments.size(); i++) {
            equipments[i]->printInfo();
            cout << endl;
        }
    }

    void addEquipment(Equipment* e) {
        if (index.count(e->getEquipmentId()) > 0) {
            throw runtime_error("Equipment " + e->getEquipmentId() + " already in the plan");
        }
        if ((int)equipments.size() >= MAX_EQUIPMENTS) {
            throw runtime_error("Maintenance plan is full");
        }

        int pos = 0;
        while (pos < (int)equipments.size() && !(*e < *equipments[pos])) {
            pos++;
        }
        equipments.insert(equipments.begin() + pos, e);
        index[e->getEquipmentId()] = e;
    }

    Equipment* searchEquipmentById(string id) const {
        map<string, Equipment*>::const_iterator it = index.find(id);
        if (it == index.end()) {
            return nullptr;
        }
        return it->second;
    }

    bool removeEquipmentById(string id) {
        Equipment* e = searchEquipmentById(id);
        if (e == nullptr) {
            return false;
        }
        for (int i = 0; i < (int)equipments.size(); i++) {
            if (equipments[i] == e) {
                equipments.erase(equipments.begin() + i);
                break;
            }
        }
        index.erase(id);
        return true;
    }

    double averageOperatingHoursByType(string type) const {
        double total = 0;
        int count = 0;
        for (int i = 0; i < (int)equipments.size(); i++) {
            if (equipments[i]->getType() == type) {
                total = total + equipments[i]->getOperatingHours();
                count++;
            }
        }
        if (count == 0) {
            return 0;
        }
        return total / count;
    }

    vector<Equipment*> dueBefore(string date) const {
        vector<Equipment*> result;
        for (int i = 0; i < (int)equipments.size(); i++) {
            if (equipments[i]->getNextMaintenanceDate() < date) {
                result.push_back(equipments[i]);
            }
        }
        return result;
    }
};

int MaintenancePlan::MAX_EQUIPMENTS = 100;
