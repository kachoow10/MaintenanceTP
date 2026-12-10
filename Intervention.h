#pragma once
#include <iostream>
#include <string>
using namespace std;

class Intervention {
private:
    string date;
    string technician;
    double durationHours;
    bool isCurative;

public:
    Intervention() {
        date = "";
        technician = "";
        durationHours = 0;
        isCurative = false;
    }

    Intervention(string d, string t, double h, bool c) {
        date = d;
        technician = t;
        durationHours = h;
        isCurative = c;
    }

    string getDate() const { return date; }
    string getTechnician() const { return technician; }
    double getDurationHours() const { return durationHours; }
    bool getIsCurative() const { return isCurative; }

    bool operator<(const Intervention& other) const {
        return date < other.date;
    }
};

inline ostream& operator<<(ostream& out, const Intervention& i) {
    out << "[" << i.getDate() << "] " << i.getTechnician() << " - "
        << i.getDurationHours() << " h ";
    if (i.getIsCurative()) {
        out << "(curative)";
    } else {
        out << "(preventive)";
    }
    return out;
}
