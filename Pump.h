#pragma once
#include "Equipment.h"

class Pump : public Equipment {
private:
    int impellerCount;

public:
    Pump() {
        impellerCount = 0;
    }

    Pump(string id, string m, string s, string date, int year,
         double hours, double rate, bool warranty, int impellers)
        : Equipment(id, m, s, date, year, hours, rate, warranty) {
        impellerCount = impellers;
    }

    int getImpellerCount() const { return impellerCount; }
    void setImpellerCount(int n) { impellerCount = n; }

    string getType() const { return "Pump"; }

    void printInfo() const {
        Equipment::printInfo();
        cout << "Impellers : " << impellerCount << endl;
    }
};
