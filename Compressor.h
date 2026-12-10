#pragma once
#include "Equipment.h"

class Compressor : public Equipment {
private:
    int stageCount;

public:
    Compressor() {
        stageCount = 0;
    }

    Compressor(string id, string m, string s, string date, int year,
               double hours, double rate, bool warranty, int stages)
        : Equipment(id, m, s, date, year, hours, rate, warranty) {
        stageCount = stages;
    }

    int getStageCount() const { return stageCount; }
    void setStageCount(int n) { stageCount = n; }

    string getType() const { return "Compressor"; }

    void printInfo() const {
        Equipment::printInfo();
        cout << "Stages : " << stageCount << endl;
    }
};
