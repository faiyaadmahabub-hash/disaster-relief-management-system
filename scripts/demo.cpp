#include "DisasterReliefSystem.h"
#include <sstream>
#include <stdexcept>
#include <functional>

void check(const string& label, const string& input, const function<void()>& action,
           const string& first, const string& second) {
    istringstream fixture(input);
    ostringstream captured;
    streambuf* oldInput=cin.rdbuf(fixture.rdbuf());
    streambuf* oldOutput=cout.rdbuf(captured.rdbuf());
    action();
    cin.rdbuf(oldInput); cout.rdbuf(oldOutput); cin.clear();
    string output=captured.str();
    size_t a=output.find(first), b=output.find(second);
    if(a==string::npos || b==string::npos || a>=b) throw runtime_error(label+" ordering failed");
    cout << "\n" << label << "\n";
    // Keep genuine operation detail while omitting repetitive separators/prompts.
    istringstream lines(output); string line;
    while(getline(lines,line)) {
        if(line.find("ID: ")!=string::npos || line.find("Location: ")!=string::npos ||
           line.find("Next vehicle in rotation:")!=string::npos ||
           line.find("status updated to:")!=string::npos) cout << line << '\n';
    }
    cout << "Ordering assertion passed: " << first << " before " << second << "\n";
}

int main() {
    cout << "Disaster relief | fictional fixtures | MinGW GCC 6.3.0 | 2026-10-17\n";
    SupplyManager supply;
    check("Supply stack: last packed, first dispatched", "Water\n10\nDemo water\nFood\n20\nDemo food\n",[&]{
        supply.packSupplyBox();supply.packSupplyBox();supply.sendSupplyPackage();supply.sendSupplyPackage();
    },"ID: 2 | Type: Food","ID: 1 | Type: Water");
    VolunteerOfficer volunteers;
    check("Volunteer queue: first registered, first deployed", "Demo A\n0000\nPacking\nDemo B\n0000\nDriving\nExample site\nExample site\n",[&]{
        volunteers.registerVolunteer();volunteers.registerVolunteer();volunteers.deployVolunteerToField();volunteers.deployVolunteerToField();
    },"Name: Demo A","Name: Demo B");
    EmergencyCoordinator emergency;
    check("Emergency priority: critical ahead of earlier low request", "Example low\nFood\n4\nDemo low request\nExample critical\nMedical\n1\nDemo critical request\nDemo team\n10 minutes\nDemo team\n20 minutes\n",[&]{
        emergency.logEmergencyRequest();emergency.logEmergencyRequest();emergency.processMostCriticalRequest();emergency.processMostCriticalRequest();
    },"Location: Example critical","Location: Example low");
    TransportScheduler transport;
    check("Vehicle circular queue: rotated front moves behind second vehicle", "Truck\nDEMO-A\n1\nBus\nDEMO-B\n1\n2\n3\n",[&]{
        transport.addVehicleToSchedule();transport.addVehicleToSchedule();transport.rotateVehicleShift();transport.rotateVehicleShift();
    },"Next vehicle in rotation: DEMO-B","Next vehicle in rotation: DEMO-A");
    cout << "\nAll four real module ordering checks passed. Data is in memory only.\n";
}
