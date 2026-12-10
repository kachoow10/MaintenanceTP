#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Intervention.h"
using namespace std;

class Equipment {
protected:
    string equipmentId;
    string model;
    string site;
    string nextMaintenanceDate;
    int commissioningYear;
    double operatingHours;
    double failureRatePerYear;
    bool isUnderWarranty;
    vector<Intervention> history;

public:
    Equipment() {
        equipmentId = "";
        model = "";
        site = "";
        nextMaintenanceDate = "";
        commissioningYear = 0;
        operatingHours = 0;
        failureRatePerYear = 0;
        isUnderWarranty = false;
    }

    Equipment(string id, string m, string s, string date, int year,
              double hours, double rate, bool warranty) {
        equipmentId = id;
        model = m;
        site = s;
        nextMaintenanceDate = date;
        commissioningYear = year;
        operatingHours = hours;
        failureRatePerYear = rate;
        isUnderWarranty = warranty;
    }

    Equipment(const Equipment& e) {
        equipmentId = e.equipmentId;
        model = e.model;
        site = e.site;
        nextMaintenanceDate = e.nextMaintenanceDate;
        commissioningYear = e.commissioningYear;
        operatingHours = e.operatingHours;
        failureRatePerYear = e.failureRatePerYear;
        isUnderWarranty = e.isUnderWarranty;
        history = e.history;
    }

    virtual ~Equipment() {}

    string getEquipmentId() const { return equipmentId; }
    string getModel() const { return model; }
    string getSite() const { return site; }
    string getNextMaintenanceDate() const { return nextMaintenanceDate; }
    int getCommissioningYear() const { return commissioningYear; }
    double getOperatingHours() const { return operatingHours; }
    double getFailureRatePerYear() const { return failureRatePerYear; }
    bool getIsUnderWarranty() const { return isUnderWarranty; }

    void setEquipmentId(string id) { equipmentId = id; }
    void setModel(string m) { model = m; }
    void setSite(string s) { site = s; }
    void setNextMaintenanceDate(string date) { nextMaintenanceDate = date; }
    void setCommissioningYear(int year) { commissioningYear = year; }
    void setOperatingHours(double hours) { operatingHours = hours; }
    void setFailureRatePerYear(double rate) { failureRatePerYear = rate; }
    void setIsUnderWarranty(bool warranty) { isUnderWarranty = warranty; }


    void inspect() const {
        if (isUnderWarranty) {
            cout << "Equipment " << equipmentId << " is under warranty" << endl;
        } else {
            cout << "Inspecting " << equipmentId << " after " << operatingHours << " h" << endl;
        }
    }


    bool operator<(const Equipment& other) const {
        return nextMaintenanceDate < other.nextMaintenanceDate;
    }

    virtual string getType() const = 0;

    virtual void printInfo() const {
        cout << getType() << ":" << endl;
        cout << "Equipment id : " << equipmentId << endl;
        cout << "Model : " << model << endl;
        cout << "Site : " << site << endl;
        cout << "Next maintenance : " << nextMaintenanceDate << endl;
        cout << "Commissioned in : " << commissioningYear << endl;
        cout << "Operating hours : " << operatingHours << " h" << endl;
        cout << "Failure rate : " << failureRatePerYear << " per year" << endl;
        if (isUnderWarranty) {
            cout << "This equipment is under warranty" << endl;
        } else {
            cout << "This equipment is out of warranty" << endl;
        }
    }

    void addIntervention(Intervention i) {
        history.push_back(i);
    }

    Intervention operator[](int index) const {
        if (index < 0 || index >= (int)history.size()) {
            throw out_of_range("Invalid intervention index");
        }
        return history[index];
    }

    double totalDowntime() const {
        double total = 0;
        for (int i = 0; i < (int)history.size(); i++) {
            total = total + history[i].getDurationHours();
        }
        return total;
    }

    Intervention lastIntervention() const {
        if (history.empty()) {
            throw runtime_error("No intervention in history");
        }
        Intervention last = history[0];
        for (int i = 1; i < (int)history.size(); i++) {
            if (last < history[i]) {
                last = history[i];
            }
        }
        return last;
    }
};