#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "hospital_data.txt";

struct Staff {
    int id{};
    string name, role, specialty, phone;
    double salary{}, consultationFee{};
};

struct Patient {
    int id{};
    string name, gender, phone, address, emergencyContact, bloodGroup;
    int age{};
    string diagnosis, doctor, admissionDate, status;
    double roomRate{}, deposit{};
};

struct Medicine {
    int id{};
    string name, category;
    int quantity{}, reorderLevel{};
    double price{};
};

struct BloodStock {
    string group;
    int units{};
};

struct Charge {
    int id{}, patientId{};
    string description, date;
    double amount{};
};

struct Payment {
    int id{}, patientId{};
    string method, reference, date;
    double amount{};
};

struct Prescription {
    int id{}, patientId{}, medicineId{}, quantity{};
    string doctor, instructions, date;
    bool dispensed{};
};

struct LabOrder {
    int id{}, patientId{};
    string testName, result, date, status;
    double cost{};
};

struct User {
    string username, password, role, name;
};

vector<Staff> staffList;
vector<Patient> patients;
vector<Medicine> medicines;
vector<BloodStock> bloodBank;
vector<Charge> charges;
vector<Payment> payments;
vector<Prescription> prescriptions;
vector<LabOrder> labOrders;
vector<string> auditLog;

int nextStaffId = 1, nextPatientId = 1, nextMedicineId = 1;
int nextChargeId = 1, nextPaymentId = 1, nextPrescriptionId = 1, nextLabId = 1;

const vector<User> users = {
    {"admin", "admin123", "admin", "Hospital Administrator"},
    {"doctor", "doctor123", "doctor", "Doctor"},
    {"pharmacist", "pharm123", "pharmacist", "Pharmacist"},
    {"reception", "reception123", "reception", "Receptionist"}
};

string nowText() {
    auto now = chrono::system_clock::to_time_t(chrono::system_clock::now());
    tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    ostringstream out;
    out << put_time(&local, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

string todayText() {
    return nowText().substr(0, 10);
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    string line;
    getline(cin, line);
}

string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt, int minimum = 0) {
    while (true) {
        string input = readLine(prompt);
        try {
            size_t pos = 0;
            int value = stoi(input, &pos);
            if (pos == input.size() && value >= minimum) return value;
        } catch (...) {}
        cout << "Please enter a valid number (minimum " << minimum << ").\n";
    }
}

double readDouble(const string& prompt, double minimum = 0.0) {
    while (true) {
        string input = readLine(prompt);
        try {
            size_t pos = 0;
            double value = stod(input, &pos);
            if (pos == input.size() && value >= minimum) return value;
        } catch (...) {}
        cout << "Please enter a valid amount (minimum " << minimum << ").\n";
    }
}

bool confirm(const string& prompt) {
    string answer = readLine(prompt + " (y/n): ");
    return answer == "y" || answer == "Y" || answer == "yes" || answer == "YES";
}

void logAction(const string& message) {
    auditLog.push_back(nowText() + " | " + message);
    if (auditLog.size() > 500) auditLog.erase(auditLog.begin());
}

Patient* findPatient(int id) {
    for (auto& p : patients) if (p.id == id) return &p;
    return nullptr;
}

Staff* findStaff(int id) {
    for (auto& s : staffList) if (s.id == id) return &s;
    return nullptr;
}

Medicine* findMedicine(int id) {
    for (auto& m : medicines) if (m.id == id) return &m;
    return nullptr;
}

double totalCharges(int patientId) {
    double total = 0;
    for (const auto& c : charges) if (c.patientId == patientId) total += c.amount;
    return total;
}

double totalPayments(int patientId) {
    double total = 0;
    for (const auto& p : payments) if (p.patientId == patientId) total += p.amount;
    return total;
}

double balanceDue(int patientId) {
    return max(0.0, totalCharges(patientId) - totalPayments(patientId));
}

void saveData() {
    ofstream out(DATA_FILE);
    if (!out) {
        cerr << "Error: could not save " << DATA_FILE << ".\n";
        return;
    }

    out << "HMS_CPP_1\n";
    out << nextStaffId << ' ' << nextPatientId << ' ' << nextMedicineId << ' '
        << nextChargeId << ' ' << nextPaymentId << ' ' << nextPrescriptionId << ' '
        << nextLabId << '\n';

    out << staffList.size() << '\n';
    for (const auto& s : staffList)
        out << s.id << ' ' << quoted(s.name) << ' ' << quoted(s.role) << ' '
            << quoted(s.specialty) << ' ' << quoted(s.phone) << ' '
            << s.salary << ' ' << s.consultationFee << '\n';

    out << patients.size() << '\n';
    for (const auto& p : patients)
        out << p.id << ' ' << quoted(p.name) << ' ' << quoted(p.gender) << ' '
            << quoted(p.phone) << ' ' << quoted(p.address) << ' '
            << quoted(p.emergencyContact) << ' ' << quoted(p.bloodGroup) << ' '
            << p.age << ' ' << quoted(p.diagnosis) << ' ' << quoted(p.doctor) << ' '
            << quoted(p.admissionDate) << ' ' << quoted(p.status) << ' '
            << p.roomRate << ' ' << p.deposit << '\n';

    out << medicines.size() << '\n';
    for (const auto& m : medicines)
        out << m.id << ' ' << quoted(m.name) << ' ' << quoted(m.category) << ' '
            << m.quantity << ' ' << m.reorderLevel << ' ' << m.price << '\n';

    out << bloodBank.size() << '\n';
    for (const auto& b : bloodBank)
        out << quoted(b.group) << ' ' << b.units << '\n';

    out << charges.size() << '\n';
    for (const auto& c : charges)
        out << c.id << ' ' << c.patientId << ' ' << quoted(c.description) << ' '
            << quoted(c.date) << ' ' << c.amount << '\n';

    out << payments.size() << '\n';
    for (const auto& p : payments)
        out << p.id << ' ' << p.patientId << ' ' << quoted(p.method) << ' '
            << quoted(p.reference) << ' ' << quoted(p.date) << ' ' << p.amount << '\n';

    out << prescriptions.size() << '\n';
    for (const auto& p : prescriptions)
        out << p.id << ' ' << p.patientId << ' ' << p.medicineId << ' '
            << p.quantity << ' ' << quoted(p.doctor) << ' '
            << quoted(p.instructions) << ' ' << quoted(p.date) << ' '
            << p.dispensed << '\n';

    out << labOrders.size() << '\n';
    for (const auto& l : labOrders)
        out << l.id << ' ' << l.patientId << ' ' << quoted(l.testName) << ' '
            << quoted(l.result) << ' ' << quoted(l.date) << ' '
            << quoted(l.status) << ' ' << l.cost << '\n';

    out << auditLog.size() << '\n';
    for (const auto& entry : auditLog) out << quoted(entry) << '\n';
}

void loadData() {
    ifstream in(DATA_FILE);
    if (!in) {
        for (const string group : {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"})
            bloodBank.push_back({group, 0});
        return;
    }

    string header;
    getline(in, header);
    if (header != "HMS_CPP_1") {
        cerr << "Warning: unsupported data file. Starting with empty records.\n";
        return;
    }

    in >> nextStaffId >> nextPatientId >> nextMedicineId >> nextChargeId
       >> nextPaymentId >> nextPrescriptionId >> nextLabId;

    size_t count{};
    in >> count;
    for (size_t i = 0; i < count; ++i) {
        Staff s;
        in >> s.id >> quoted(s.name) >> quoted(s.role) >> quoted(s.specialty)
           >> quoted(s.phone) >> s.salary >> s.consultationFee;
        staffList.push_back(s);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        Patient p;
        in >> p.id >> quoted(p.name) >> quoted(p.gender) >> quoted(p.phone)
           >> quoted(p.address) >> quoted(p.emergencyContact) >> quoted(p.bloodGroup)
           >> p.age >> quoted(p.diagnosis) >> quoted(p.doctor)
           >> quoted(p.admissionDate) >> quoted(p.status) >> p.roomRate >> p.deposit;
        patients.push_back(p);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        Medicine m;
        in >> m.id >> quoted(m.name) >> quoted(m.category)
           >> m.quantity >> m.reorderLevel >> m.price;
        medicines.push_back(m);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        BloodStock b;
        in >> quoted(b.group) >> b.units;
        bloodBank.push_back(b);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        Charge c;
        in >> c.id >> c.patientId >> quoted(c.description) >> quoted(c.date) >> c.amount;
        charges.push_back(c);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        Payment p;
        in >> p.id >> p.patientId >> quoted(p.method) >> quoted(p.reference)
           >> quoted(p.date) >> p.amount;
        payments.push_back(p);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        Prescription p;
        in >> p.id >> p.patientId >> p.medicineId >> p.quantity
           >> quoted(p.doctor) >> quoted(p.instructions) >> quoted(p.date) >> p.dispensed;
        prescriptions.push_back(p);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        LabOrder l;
        in >> l.id >> l.patientId >> quoted(l.testName) >> quoted(l.result)
           >> quoted(l.date) >> quoted(l.status) >> l.cost;
        labOrders.push_back(l);
    }

    in >> count;
    for (size_t i = 0; i < count; ++i) {
        string entry;
        in >> quoted(entry);
        auditLog.push_back(entry);
    }

    if (!in && !in.eof()) cerr << "Warning: data file may be incomplete.\n";
}

void printPatient(const Patient& p) {
    cout << "\nPatient ID: " << p.id << "\nName: " << p.name
         << "\nAge: " << p.age << "\nGender: " << p.gender
         << "\nPhone: " << p.phone << "\nAddress: " << p.address
         << "\nEmergency contact: " << p.emergencyContact
         << "\nBlood group: " << p.bloodGroup
         << "\nDiagnosis: " << p.diagnosis << "\nDoctor: " << p.doctor
         << "\nAdmission date: " << p.admissionDate
         << "\nStatus: " << p.status << "\nRoom rate: Rs " << p.roomRate
         << "\nAdvance paid: Rs " << p.deposit
         << "\nTotal charges: Rs " << totalCharges(p.id)
         << "\nPayments: Rs " << totalPayments(p.id)
         << "\nBalance: Rs " << balanceDue(p.id) << '\n';
}

void listPatients(bool activeOnly = false) {
    cout << "\nPATIENT RECORDS\n";
    bool found = false;
    for (const auto& p : patients) {
        if (activeOnly && p.status != "Admitted") continue;
        found = true;
        cout << left << setw(8) << p.id << setw(24) << p.name
             << setw(14) << p.bloodGroup << setw(14) << p.status
             << "Due: Rs " << fixed << setprecision(2) << balanceDue(p.id) << '\n';
    }
    if (!found) cout << "No patients found.\n";
}

void registerPatient() {
    Patient p;
    p.id = nextPatientId++;
    p.name = readLine("Full name: ");
    if (p.name.empty()) {
        cout << "Name is required.\n";
        --nextPatientId;
        return;
    }
    p.age = readInt("Age: ", 0);
    p.gender = readLine("Gender: ");
    p.phone = readLine("Phone: ");
    p.address = readLine("Address: ");
    p.emergencyContact = readLine("Emergency contact: ");
    p.bloodGroup = readLine("Blood group (A+, A-, B+, B-, AB+, AB-, O+, O- or Unknown): ");
    p.diagnosis = readLine("Diagnosis / reason for visit: ");
    p.doctor = readLine("Assigned doctor: ");
    p.status = "Admitted";
    p.admissionDate = todayText();
    p.roomRate = readDouble("Daily room charge (0 for OPD): Rs ", 0);
    p.deposit = readDouble("Advance payment: Rs ", 0);

    patients.push_back(p);
    if (p.deposit > 0)
        payments.push_back({nextPaymentId++, p.id, "Advance", "Initial deposit", nowText(), p.deposit});
    if (p.roomRate > 0)
        charges.push_back({nextChargeId++, p.id, "Initial admission / room charge", nowText(), p.roomRate});
    logAction("Registered patient #" + to_string(p.id) + " " + p.name);
    saveData();
    cout << "Patient registered. Patient ID: " << p.id << '\n';
}

void searchPatient() {
    string query = readLine("Enter patient ID or name: ");
    bool found = false;
    for (const auto& p : patients) {
        if (to_string(p.id) == query || p.name.find(query) != string::npos) {
            printPatient(p);
            found = true;
        }
    }
    if (!found) cout << "No matching patient found.\n";
}

void addStaff() {
    Staff s;
    s.id = nextStaffId++;
    s.name = readLine("Staff name: ");
    if (s.name.empty()) {
        cout << "Name is required.\n";
        --nextStaffId;
        return;
    }
    s.role = readLine("Role (Doctor/Nurse/Technician/etc.): ");
    s.specialty = readLine("Specialty / department: ");
    s.phone = readLine("Phone: ");
    s.salary = readDouble("Monthly salary: Rs ", 0);
    s.consultationFee = readDouble("Consultation fee (0 if not applicable): Rs ", 0);
    staffList.push_back(s);
    logAction("Added staff #" + to_string(s.id) + " " + s.name);
    saveData();
    cout << "Staff member added. ID: " << s.id << '\n';
}

void listStaff() {
    cout << "\nSTAFF DIRECTORY\n";
    if (staffList.empty()) cout << "No staff registered.\n";
    for (const auto& s : staffList)
        cout << s.id << " | " << s.name << " | " << s.role << " | "
             << s.specialty << " | Phone: " << s.phone
             << " | Salary: Rs " << s.salary
             << " | Fee: Rs " << s.consultationFee << '\n';
}

void removeStaff() {
    listStaff();
    int id = readInt("Staff ID to remove: ", 1);
    auto oldSize = staffList.size();
    staffList.erase(remove_if(staffList.begin(), staffList.end(),
                              [id](const Staff& s) { return s.id == id; }),
                    staffList.end());
    if (staffList.size() == oldSize) cout << "Staff ID not found.\n";
    else {
        logAction("Removed staff #" + to_string(id));
        saveData();
        cout << "Staff removed.\n";
    }
}

void addMedicine() {
    Medicine m;
    m.id = nextMedicineId++;
    m.name = readLine("Medicine name: ");
    if (m.name.empty()) {
        cout << "Medicine name is required.\n";
        --nextMedicineId;
        return;
    }
    m.category = readLine("Category: ");
    m.quantity = readInt("Opening stock quantity: ", 0);
    m.reorderLevel = readInt("Low-stock alert level: ", 0);
    m.price = readDouble("Unit price: Rs ", 0);
    medicines.push_back(m);
    logAction("Added medicine #" + to_string(m.id) + " " + m.name);
    saveData();
    cout << "Medicine added. ID: " << m.id << '\n';
}

void listMedicines() {
    cout << "\nPHARMACY INVENTORY\n";
    if (medicines.empty()) cout << "No medicines in inventory.\n";
    for (const auto& m : medicines)
        cout << m.id << " | " << m.name << " | " << m.category
             << " | Stock: " << m.quantity << " | Price: Rs " << m.price
             << (m.quantity <= m.reorderLevel ? " | LOW STOCK" : "") << '\n';
}

void restockMedicine() {
    listMedicines();
    int id = readInt("Medicine ID to restock: ", 1);
    Medicine* m = findMedicine(id);
    if (!m) {
        cout << "Medicine not found.\n";
        return;
    }
    int amount = readInt("Quantity to add: ", 1);
    m->quantity += amount;
    logAction("Restocked medicine #" + to_string(id) + " by " + to_string(amount));
    saveData();
    cout << "Stock updated.\n";
}

void addBloodStock() {
    cout << "\nBLOOD BANK STOCK\n";
    for (const auto& b : bloodBank) cout << b.group << ": " << b.units << " units\n";
    string group = readLine("Blood group: ");
    auto it = find_if(bloodBank.begin(), bloodBank.end(),
                      [&](const BloodStock& b) { return b.group == group; });
    if (it == bloodBank.end()) {
        cout << "Invalid blood group.\n";
        return;
    }
    int units = readInt("Units to add: ", 1);
    it->units += units;
    logAction("Added " + to_string(units) + " blood units to " + group);
    saveData();
    cout << "Blood stock updated.\n";
}

void issueBlood() {
    cout << "\nBLOOD BANK STOCK\n";
    for (const auto& b : bloodBank) cout << b.group << ": " << b.units << " units\n";
    int patientId = readInt("Patient ID: ", 1);
    Patient* patient = findPatient(patientId);
    if (!patient) {
        cout << "Patient not found.\n";
        return;
    }
    string group = readLine("Blood group to issue: ");
    auto it = find_if(bloodBank.begin(), bloodBank.end(),
                      [&](const BloodStock& b) { return b.group == group; });
    if (it == bloodBank.end()) {
        cout << "Invalid blood group.\n";
        return;
    }
    int units = readInt("Units required: ", 1);
    if (it->units < units) {
        cout << "Insufficient stock. Available: " << it->units << '\n';
        return;
    }
    it->units -= units;
    double cost = readDouble("Blood bank service charge per unit: Rs ", 0);
    if (cost > 0)
        charges.push_back({nextChargeId++, patientId, "Blood bank " + group + " x" + to_string(units),
                           nowText(), cost * units});
    logAction("Issued " + to_string(units) + " units of " + group + " to patient #" + to_string(patientId));
    saveData();
    cout << "Blood issue recorded. Ensure compatibility testing and clinical authorization are completed by qualified staff.\n";
}

void prescribeMedicine(const User& currentUser) {
    listPatients(true);
    int patientId = readInt("Patient ID: ", 1);
    Patient* patient = findPatient(patientId);
    if (!patient || patient->status != "Admitted") {
        cout << "Active patient not found.\n";
        return;
    }
    listMedicines();
    int medicineId = readInt("Medicine ID: ", 1);
    Medicine* medicine = findMedicine(medicineId);
    if (!medicine) {
        cout << "Medicine not found.\n";
        return;
    }
    int quantity = readInt("Quantity prescribed: ", 1);
    string instructions = readLine("Dosage / instructions: ");
    prescriptions.push_back({nextPrescriptionId++, patientId, medicineId, quantity,
                             currentUser.name, instructions, nowText(), false});
    logAction("Prescription created for patient #" + to_string(patientId));
    saveData();
    cout << "Prescription saved. Pharmacy must dispense it separately.\n";
}

void listPrescriptions() {
    cout << "\nPRESCRIPTIONS\n";
    bool found = false;
    for (const auto& p : prescriptions) {
        found = true;
        Patient* patient = findPatient(p.patientId);
        Medicine* medicine = findMedicine(p.medicineId);
        cout << "Rx #" << p.id << " | Patient: "
             << (patient ? patient->name : "Unknown")
             << " | Medicine: " << (medicine ? medicine->name : "Unknown")
             << " | Qty: " << p.quantity << " | By: " << p.doctor
             << " | " << p.instructions << " | "
             << (p.dispensed ? "Dispensed" : "Pending") << '\n';
    }
    if (!found) cout << "No prescriptions.\n";
}

void dispensePrescription() {
    listPrescriptions();
    int id = readInt("Prescription ID to dispense: ", 1);
    auto it = find_if(prescriptions.begin(), prescriptions.end(),
                      [id](const Prescription& p) { return p.id == id; });
    if (it == prescriptions.end()) {
        cout << "Prescription not found.\n";
        return;
    }
    if (it->dispensed) {
        cout << "This prescription has already been dispensed.\n";
        return;
    }
    Medicine* medicine = findMedicine(it->medicineId);
    Patient* patient = findPatient(it->patientId);
    if (!medicine || !patient) {
        cout << "Related record is missing.\n";
        return;
    }
    if (medicine->quantity < it->quantity) {
        cout << "Insufficient stock. Available: " << medicine->quantity << '\n';
        return;
    }
    medicine->quantity -= it->quantity;
    double total = medicine->price * it->quantity;
    charges.push_back({nextChargeId++, it->patientId, "Pharmacy: " + medicine->name +
                       " x" + to_string(it->quantity), nowText(), total});
    it->dispensed = true;
    logAction("Dispensed prescription #" + to_string(id));
    saveData();
    cout << "Dispensed successfully. Patient bill increased by Rs " << total << ".\n";
}

void addLabOrder() {
    listPatients(true);
    int patientId = readInt("Patient ID: ", 1);
    Patient* patient = findPatient(patientId);
    if (!patient || patient->status != "Admitted") {
        cout << "Active patient not found.\n";
        return;
    }
    string test = readLine("Test name: ");
    if (test.empty()) {
        cout << "Test name is required.\n";
        return;
    }
    double cost = readDouble("Test price: Rs ", 0);
    labOrders.push_back({nextLabId++, patientId, test, "", nowText(), "Pending", cost});
    charges.push_back({nextChargeId++, patientId, "Laboratory: " + test, nowText(), cost});
    logAction("Created lab order for patient #" + to_string(patientId) + ": " + test);
    saveData();
    cout << "Lab order created and charge added.\n";
}

void updateLabResult() {
    cout << "\nLAB ORDERS\n";
    for (const auto& l : labOrders) {
        Patient* p = findPatient(l.patientId);
        cout << l.id << " | " << (p ? p->name : "Unknown") << " | "
             << l.testName << " | " << l.status << " | Rs " << l.cost << '\n';
    }
    int id = readInt("Lab order ID: ", 1);
    auto it = find_if(labOrders.begin(), labOrders.end(),
                      [id](const LabOrder& l) { return l.id == id; });
    if (it == labOrders.end()) {
        cout << "Lab order not found.\n";
        return;
    }
    it->result = readLine("Result / report summary: ");
    it->status = "Completed";
    logAction("Updated lab order #" + to_string(id));
    saveData();
    cout << "Lab result saved.\n";
}

void addCharge() {
    listPatients();
    int patientId = readInt("Patient ID: ", 1);
    if (!findPatient(patientId)) {
        cout << "Patient not found.\n";
        return;
    }
    string description = readLine("Charge description: ");
    double amount = readDouble("Amount: Rs ", 0.01);
    charges.push_back({nextChargeId++, patientId, description, nowText(), amount});
    logAction("Added charge to patient #" + to_string(patientId));
    saveData();
    cout << "Charge added.\n";
}

void showBill() {
    listPatients();
    int patientId = readInt("Patient ID: ", 1);
    Patient* patient = findPatient(patientId);
    if (!patient) {
        cout << "Patient not found.\n";
        return;
    }
    cout << "\n========== HOSPITAL BILL ==========\n";
    cout << "Patient: " << patient->name << "  |  ID: " << patient->id << '\n';
    cout << "Date: " << nowText() << "\n\n";
    for (const auto& c : charges) {
        if (c.patientId == patientId)
            cout << c.date << " | " << c.description << " | Rs "
                 << fixed << setprecision(2) << c.amount << '\n';
    }
    cout << "\nTotal charges: Rs " << totalCharges(patientId)
         << "\nTotal payments: Rs " << totalPayments(patientId)
         << "\nBALANCE DUE: Rs " << balanceDue(patientId) << '\n';
    cout << "===================================\n";
}

void recordPayment() {
    listPatients();
    int patientId = readInt("Patient ID: ", 1);
    Patient* patient = findPatient(patientId);
    if (!patient) {
        cout << "Patient not found.\n";
        return;
    }
    double due = balanceDue(patientId);
    cout << "Outstanding balance: Rs " << fixed << setprecision(2) << due << '\n';
    if (due <= 0) {
        cout << "No outstanding balance.\n";
        return;
    }
    double amount = readDouble("Payment amount: Rs ", 0.01);
    if (amount > due) {
        cout << "Payment exceeds balance. Maximum accepted: Rs " << due << '\n';
        return;
    }
    cout << "1. Cash\n2. Card\n3. Bank transfer\n4. QR / mobile wallet (manual confirmation)\n";
    int choice = readInt("Payment method: ", 1);
    if (choice < 1 || choice > 4) {
        cout << "Invalid payment method.\n";
        return;
    }
    const vector<string> methods = {"Cash", "Card", "Bank transfer", "QR / mobile wallet"};
    string reference = readLine("Transaction/reference number (or '-' if none): ");
    if (choice != 1 && (reference.empty() || reference == "-")) {
        cout << "Enter a reference for non-cash payment.\n";
        return;
    }
    payments.push_back({nextPaymentId++, patientId, methods[choice - 1],
                        reference, nowText(), amount});
    logAction("Recorded payment for patient #" + to_string(patientId) +
              " amount Rs " + to_string(amount));
    saveData();
    cout << "\nPAYMENT RECEIPT\nPatient: " << patient->name
         << "\nAmount received: Rs " << amount
         << "\nMethod: " << methods[choice - 1]
         << "\nReference: " << reference
         << "\nRemaining balance: Rs " << balanceDue(patientId) << '\n';
}

void dischargePatient() {
    listPatients(true);
    int id = readInt("Patient ID to discharge: ", 1);
    Patient* patient = findPatient(id);
    if (!patient || patient->status != "Admitted") {
        cout << "Active patient not found.\n";
        return;
    }
    if (patient->roomRate > 0) {
        int extraDays = readInt("Additional room-charge days since last billing (0 if already billed): ", 0);
        if (extraDays > 0)
            charges.push_back({nextChargeId++, id, "Room charges (" + to_string(extraDays) + " days)",
                               nowText(), patient->roomRate * extraDays});
    }
    showBill();
    if (balanceDue(id) > 0 && !confirm("Patient still has an outstanding balance. Discharge anyway?"))
        return;
    if (confirm("Confirm discharge")) {
        patient->status = "Discharged";
        logAction("Discharged patient #" + to_string(id));
        saveData();
        cout << "Patient discharged.\n";
    }
}

void dashboard() {
    int admitted = 0;
    for (const auto& p : patients) if (p.status == "Admitted") ++admitted;
    double revenue = 0;
    for (const auto& p : payments) revenue += p.amount;
    cout << "\n========== HOSPITAL DASHBOARD ==========\n"
         << "Total patients: " << patients.size()
         << "\nCurrently admitted: " << admitted
         << "\nStaff members: " << staffList.size()
         << "\nMedicines in catalogue: " << medicines.size()
         << "\nPrescriptions pending: ";
    cout << count_if(prescriptions.begin(), prescriptions.end(),
                     [](const Prescription& p) { return !p.dispensed; });
    cout << "\nLab orders pending: "
         << count_if(labOrders.begin(), labOrders.end(),
                     [](const LabOrder& l) { return l.status == "Pending"; })
         << "\nPayments received: Rs " << fixed << setprecision(2) << revenue
         << "\nOutstanding patient balances: Rs ";
    double outstanding = 0;
    for (const auto& p : patients) outstanding += balanceDue(p.id);
    cout << outstanding << "\n========================================\n";
}

void showAudit() {
    cout << "\nACTIVITY LOG\n";
    if (auditLog.empty()) cout << "No activity recorded.\n";
    for (const auto& entry : auditLog) cout << entry << '\n';
}

void bloodMenu() {
    while (true) {
        cout << "\nBLOOD BANK\n1. View stock\n2. Add donated units\n3. Issue blood to patient\n0. Back\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        if (choice == 1) {
            for (const auto& b : bloodBank) cout << b.group << ": " << b.units << " units\n";
        } else if (choice == 2) addBloodStock();
        else if (choice == 3) issueBlood();
        else cout << "Invalid choice.\n";
        pauseScreen();
    }
}

void pharmacyMenu() {
    while (true) {
        cout << "\nPHARMACY\n1. View inventory\n2. Add medicine\n3. Restock medicine\n4. View prescriptions\n5. Dispense prescription\n0. Back\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        if (choice == 1) listMedicines();
        else if (choice == 2) addMedicine();
        else if (choice == 3) restockMedicine();
        else if (choice == 4) listPrescriptions();
        else if (choice == 5) dispensePrescription();
        else cout << "Invalid choice.\n";
        pauseScreen();
    }
}

void labMenu() {
    while (true) {
        cout << "\nLABORATORY\n1. Create lab order\n2. Update lab result\n3. View lab orders\n0. Back\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        if (choice == 1) addLabOrder();
        else if (choice == 2) updateLabResult();
        else if (choice == 3) {
            for (const auto& l : labOrders) {
                Patient* p = findPatient(l.patientId);
                cout << "Order #" << l.id << " | " << (p ? p->name : "Unknown")
                     << " | " << l.testName << " | " << l.status
                     << " | Cost: Rs " << l.cost << " | Result: " << l.result << '\n';
            }
        } else cout << "Invalid choice.\n";
        pauseScreen();
    }
}

void adminMenu() {
    while (true) {
        cout << "\n========== ADMIN MENU ==========\n"
             << "1. Dashboard\n2. Register patient\n3. Search patient\n4. List patients\n"
             << "5. Discharge patient\n6. Staff management\n7. Pharmacy management\n"
             << "8. Blood bank\n9. Laboratory\n10. Add patient charge\n"
             << "11. View bill\n12. Record payment\n13. Finance summary\n"
             << "14. Activity log\n0. Logout\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        switch (choice) {
            case 1: dashboard(); break;
            case 2: registerPatient(); break;
            case 3: searchPatient(); break;
            case 4: listPatients(); break;
            case 5: dischargePatient(); break;
            case 6: {
                cout << "\n1. Add staff\n2. List staff\n3. Remove staff\n0. Back\n";
                int sub = readInt("Choice: ", 0);
                if (sub == 1) addStaff();
                else if (sub == 2) listStaff();
                else if (sub == 3) removeStaff();
                break;
            }
            case 7: pharmacyMenu(); break;
            case 8: bloodMenu(); break;
            case 9: labMenu(); break;
            case 10: addCharge(); break;
            case 11: showBill(); break;
            case 12: recordPayment(); break;
            case 13: dashboard(); break;
            case 14: showAudit(); break;
            default: cout << "Invalid choice.\n";
        }
        saveData();
        pauseScreen();
    }
}

void doctorMenu(const User& user) {
    while (true) {
        cout << "\n========== DOCTOR MENU ==========\n"
             << "1. View admitted patients\n2. Search patient\n3. Create prescription\n"
             << "4. View prescriptions\n5. Create lab order\n6. View lab orders\n0. Logout\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        if (choice == 1) listPatients(true);
        else if (choice == 2) searchPatient();
        else if (choice == 3) prescribeMedicine(user);
        else if (choice == 4) listPrescriptions();
        else if (choice == 5) addLabOrder();
        else if (choice == 6) {
            for (const auto& l : labOrders) {
                Patient* p = findPatient(l.patientId);
                cout << l.id << " | " << (p ? p->name : "Unknown") << " | "
                     << l.testName << " | " << l.status << " | " << l.result << '\n';
            }
        } else cout << "Invalid choice.\n";
        saveData();
        pauseScreen();
    }
}

void pharmacistMenu(const User&) {
    while (true) {
        cout << "\n========== PHARMACIST MENU ==========\n"
             << "1. View inventory\n2. View prescriptions\n3. Dispense prescription\n"
             << "4. Restock medicine\n0. Logout\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        if (choice == 1) listMedicines();
        else if (choice == 2) listPrescriptions();
        else if (choice == 3) dispensePrescription();
        else if (choice == 4) restockMedicine();
        else cout << "Invalid choice.\n";
        saveData();
        pauseScreen();
    }
}

void receptionistMenu(const User&) {
    while (true) {
        cout << "\n========== RECEPTION MENU ==========\n"
             << "1. Register patient\n2. Search patient\n3. List patients\n"
             << "4. View bill\n5. Record payment\n6. Discharge patient\n0. Logout\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;
        if (choice == 1) registerPatient();
        else if (choice == 2) searchPatient();
        else if (choice == 3) listPatients();
        else if (choice == 4) showBill();
        else if (choice == 5) recordPayment();
        else if (choice == 6) dischargePatient();
        else cout << "Invalid choice.\n";
        saveData();
        pauseScreen();
    }
}

bool login(User& currentUser) {
    cout << "\n========== HOSPITAL MANAGEMENT SYSTEM ==========\n";
    cout << "Demo accounts:\n"
         << "Admin:       admin / admin123\n"
         << "Doctor:      doctor / doctor123\n"
         << "Pharmacist:  pharmacist / pharm123\n"
         << "Reception:   reception / reception123\n\n";
    for (int attempt = 0; attempt < 3; ++attempt) {
        string username = readLine("Username: ");
        string password = readLine("Password: ");
        auto it = find_if(users.begin(), users.end(), [&](const User& u) {
            return u.username == username && u.password == password;
        });
        if (it != users.end()) {
            currentUser = *it;
            logAction("Login: " + currentUser.username);
            saveData();
            cout << "Welcome, " << currentUser.name << ".\n";
            return true;
        }
        cout << "Invalid username or password. Attempts remaining: " << 2 - attempt << '\n';
    }
    return false;
}

int main() {
    loadData();
    User currentUser;
    if (!login(currentUser)) {
        cout << "Too many failed login attempts.\n";
        return 1;
    }

    if (currentUser.role == "admin") adminMenu();
    else if (currentUser.role == "doctor") doctorMenu(currentUser);
    else if (currentUser.role == "pharmacist") pharmacistMenu(currentUser);
    else if (currentUser.role == "reception") receptionistMenu(currentUser);

    logAction("Logout: " + currentUser.username);
    saveData();
    cout << "\nLogged out. Data saved in " << DATA_FILE << ".\n";
    return 0;
}
