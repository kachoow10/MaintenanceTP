#pragma once
#include "Equipment.h"

class Conveyor : public Equipment {
private:
    int beltLengthM;

public:
    Conveyor() {
        beltLengthM = 0;
    }

    Conveyor(string id, string m, string s, string date, int year,
             double hours, double rate, bool warranty, int length)
        : Equipment(id, m, s, date, year, hours, rate, warranty) {
        beltLengthM = length;
    }

    int getBeltLengthM() const { return beltLengthM; }
    void setBeltLengthM(int n) { beltLengthM = n; }

    string getType() const { return "Conveyor"; }

    void printInfo() const {
        Equipment::printInfo();
        cout << "Belt length : " << beltLengthM << " m" << endl;
    }
};
