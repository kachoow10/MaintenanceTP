#pragma once
#include "Equipment.h"

class UncatalogedEquipment : public Equipment {
public:
    UncatalogedEquipment() {}

    UncatalogedEquipment(string id, string m, string s, string date, int year,
                         double hours, double rate, bool warranty)
        : Equipment(id, m, s, date, year, hours, rate, warranty) {}

    string getType() const { return "Unknown"; }
};