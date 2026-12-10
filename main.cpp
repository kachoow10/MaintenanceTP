#include <iostream>
#include "Pump.h"
#include "Compressor.h"
#include "Conveyor.h"
#include "UncatalogedEquipment.h"
#include "MaintenancePlan.h"
using namespace std;

int main() {
    MaintenancePlan::MAX_EQUIPMENTS = 5;

    Pump pump1("eqp-0031", "KSB-220", "Atelier Nord", "2027-03-14", 2019, 19200, 4, false, 2);
    Pump pump2("eqp-0045", "CR-15", "Atelier Sud", "2026-12-20", 2021, 8400, 1, true, 3);
    Compressor comp1("eqp-0102", "GA-30", "Atelier Nord", "2027-01-10", 2017, 31000, 3, false, 2);
    Conveyor conv1("eqp-0210", "X-500", "Entrepot", "2026-12-15", 2020, 12500, 2, true, 45);
    UncatalogedEquipment unk1("eqp-0999", "Inconnu", "Ancienne usine", "2027-06-01", 2005, 50000, 6, false);

    pump1.addIntervention(Intervention("2026-03-14", "Dupont", 2.5, true));
    pump1.addIntervention(Intervention("2026-09-02", "Martin", 1.5, false));
    pump1.addIntervention(Intervention("2025-11-20", "Dupont", 4, true));
    comp1.addIntervention(Intervention("2026-05-10", "Durand", 3, false));

    cout << "--- Interventions ---" << endl;
    cout << pump1[0] << endl;
    cout << pump1[1] << endl;
    cout << "Temps d'arret pump1 : " << pump1.totalDowntime() << " h" << endl;
    cout << "Derniere intervention pump1 : " << pump1.lastIntervention() << endl;
    cout << "pump1[2] < pump1[0] ? " << (pump1[2] < pump1[0]) << endl;

    try {
        cout << pump1[10] << endl;
    } catch (exception& e) {
        cout << "Erreur : " << e.what() << endl;
    }
    try {
        cout << pump2.lastIntervention() << endl;
    } catch (exception& e) {
        cout << "Erreur : " << e.what() << endl;
    }

    cout << endl << "--- Inspect ---" << endl;
    pump1.inspect();
    pump2.inspect();

    cout << endl << "--- Comparaison ---" << endl;
    cout << "pump2 < pump1 ? " << (pump2 < pump1) << endl;

    MaintenancePlan plan("Plan 2027");
    plan.addEquipment(&pump1);
    plan.addEquipment(&pump2);
    plan.addEquipment(&comp1);
    plan.addEquipment(&conv1);
    plan.addEquipment(&unk1);

    cout << endl;
    plan.listEquipments();

    try {
        plan.addEquipment(&pump1);
    } catch (exception& e) {
        cout << "Erreur : " << e.what() << endl;
    }

    Conveyor conv2("eqp-0300", "X-700", "Entrepot", "2027-02-01", 2022, 5000, 1, true, 30);
    try {
        plan.addEquipment(&conv2);
    } catch (exception& e) {
        cout << "Erreur : " << e.what() << endl;
    }

    cout << endl << "--- Recherche ---" << endl;
    Equipment* found = plan.searchEquipmentById("eqp-0102");
    if (found != nullptr) {
        cout << "Trouve : " << found->getEquipmentId() << " (" << found->getType() << ")" << endl;
    }
    if (plan.searchEquipmentById("eqp-0000") == nullptr) {
        cout << "eqp-0000 introuvable" << endl;
    }

    cout << endl << "--- Moyennes des heures ---" << endl;
    cout << "Pump : " << plan.averageOperatingHoursByType("Pump") << " h" << endl;
    cout << "Compressor : " << plan.averageOperatingHoursByType("Compressor") << " h" << endl;
    cout << "Unknown : " << plan.averageOperatingHoursByType("Unknown") << " h" << endl;

    cout << endl << "--- Maintenance avant 2027-02-01 ---" << endl;
    vector<Equipment*> due = plan.dueBefore("2027-02-01");
    for (int i = 0; i < (int)due.size(); i++) {
        cout << due[i]->getEquipmentId() << " : " << due[i]->getNextMaintenanceDate() << endl;
    }

    cout << endl << "--- Suppression ---" << endl;
    if (plan.removeEquipmentById("eqp-0045")) {
        cout << "eqp-0045 supprime" << endl;
    }
    if (!plan.removeEquipmentById("eqp-0045")) {
        cout << "eqp-0045 n'existe plus" << endl;
    }

    plan.addEquipment(&conv2);
    cout << endl;
    plan.listEquipments();

    return 0;
}
