// Guesthouse Management System - Single File Version (Android C++ compatible)
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <ctime>
using namespace std;

const int TOTAL_ROOMS = 100;
const int MAX_GUESTS = 200;
const int MAX_SERVICES = 300;
const int MAX_RECEIPTS = 200;

// --- Structures ---
struct Guest {
    int id; char name[60]; char phone[20]; char idPassport[30];
    bool checkedIn; int roomNo; int nights;
    double roomCharge; double serviceCharge; int roomType;
};
struct ServiceLog { int guestId; char serviceName[40]; double cost; };
struct Receipt {
    int receiptNo; int guestId; char guestName[60];
    int roomNo; int nights; double roomTotal;
    double serviceTotal; double grandTotal; char date[15];
};

// --- Global Arrays ---
int roomNumbers[TOTAL_ROOMS];
int roomTypes[TOTAL_ROOMS];
double roomRates[TOTAL_ROOMS];
bool roomOccupied[TOTAL_ROOMS];
int roomGuestIndex[TOTAL_ROOMS];
Guest guests[MAX_GUESTS];
int guestCount = 0;
ServiceLog services[MAX_SERVICES];
int serviceCount = 0;
Receipt receipts[MAX_RECEIPTS];
int receiptCount = 0;

// --- Pointers ---
Guest* guestPtr = guests;
int* roomNumPtr = roomNumbers;
bool* roomOccPtr = roomOccupied;
ServiceLog* servicePtr = services;
Receipt* receiptPtr = receipts;

// --- Function Prototypes ---
void displayMainMenu();
void initRooms();
void saveAllData();
void loadAllData();
string getCurrentDate();
string toUpperStr(string s);
string trimStr(const string& s);
int findGuestByIdPtr(int id);
int findRoomIndexPtr(int roomNo);
const char* getRoomTypeName(int type);
void displayRoomStatus();
void registerGuest();
void checkInGuest();
void addServiceToGuest();
void checkOutGuest();
void displayGuests();
void searchGuest();
void updateGuest();
void deleteGuest();
void showStatsTab();
void resetAllData();

// --- MAIN ---
int main() {
    initRooms();
    loadAllData();

    int choice = -1;
    do {
        displayMainMenu();
        cin >> choice;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); choice = -1; continue; }

        switch (choice) {
            case 1: displayRoomStatus(); break;
            case 2: registerGuest(); break;
            case 3: checkInGuest(); break;
            case 4: addServiceToGuest(); break;
            case 5: checkOutGuest(); break;
            case 6: displayGuests(); break;
            case 7: searchGuest(); break;
            case 8: updateGuest(); break;
            case 9: deleteGuest(); break;
            case 10: showStatsTab(); break;
            case 11: resetAllData(); break;
            case 0: saveAllData(); cout << "Saved. Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
    return 0;
}

// --- Chapter 1: Functions ---
void displayMainMenu() {
    cout << "\n======================================================\n";
    cout << " Guesthouse Manager - 100 rooms (101-610)\n";
    cout << "======================================================\n";
    cout << " 1. Rooms\n 2. Register Guest\n 3. Check-in Guest\n";
    cout << " 4. Services\n 5. Check-out & Pay\n 6. Guests (View All)\n";
    cout << " 7. Search Guest\n 8. Update Guest\n 9. Delete Guest\n";
    cout << "10. Stats\n11. Reset All Data\n 0. Save & Exit\n";
    cout << "------------------------------------------------------\n";
    cout << "Enter choice: ";
}

string getCurrentDate() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char buf[15];
    strftime(buf, sizeof(buf), "%Y-%m-%d", lt);
    return string(buf);
}

// --- Chapter 2: Arrays ---
void initRooms() {
    int idx = 0;
    for (int floor = 1; floor <= 6; floor++) {
        for (int r = 1; r <= 10; r++) {
            *(roomNumPtr + idx) = floor * 100 + r;
            if (r <= 5) { roomTypes[idx] = 0; roomRates[idx] = 1200.00; }
            else if (r <= 8) { roomTypes[idx] = 1; roomRates[idx] = 2000.00; }
            else { roomTypes[idx] = 2; roomRates[idx] = 3500.00; }
            *(roomOccPtr + idx) = false;
            roomGuestIndex[idx] = -1;
            idx++;
        }
    }
}

const char* getRoomTypeName(int type) {
    if (type == 0) return "Single";
    if (type == 1) return "Double";
    return "Suite";
}

// --- Chapter 3: Pointers ---
int findRoomIndexPtr(int roomNo) {
    for (int i = 0; i < TOTAL_ROOMS; i++)
        if (*(roomNumPtr + i) == roomNo) return i;
    return -1;
}

int findGuestByIdPtr(int id) {
    for (int i = 0; i < guestCount; i++) {
        Guest* g = guestPtr + i;
        if (g->id == id) return i;
    }
    return -1;
}

// --- Room Display ---
void displayRoomStatus() {
    int freeCount = 0, occCount = 0;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (*(roomOccPtr + i)) occCount++; else freeCount++;
    }
    cout << "\nFree " << freeCount << " - Occupied " << occCount << "\n";
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        cout << setw(5) << roomNumbers[i] << (roomOccupied[i] ? "[X]" : "[ ]");
        if ((i + 1) % 5 == 0) cout << "\n";
    }
    cout << "\nEnter room number for details (0 to skip): ";
    int rno; cin >> rno;
    if (rno == 0) return;
    int idx = findRoomIndexPtr(rno);
    if (idx == -1) { cout << "Room not found!\n"; return; }
    cout << "\n--- Room " << roomNumbers[idx] << " Details ---\n";
    cout << "Type  : " << getRoomTypeName(roomTypes[idx]) << "\n";
    cout << "Rate  : " << fixed << setprecision(2) << roomRates[idx] << " Birr/night\n";
    cout << "Status: " << (roomOccupied[idx] ? "Occupied" : "Free") << "\n";
    if (roomOccupied[idx]) {
        int gi = roomGuestIndex[idx];
        if (gi >= 0) {
            cout << "Guest : " << guests[gi].name << "\n";
            cout << "Nights: " << guests[gi].nights << "\n";
        }
    }
}

// --- Registration ---
void registerGuest() {
    if (guestCount >= MAX_GUESTS) { cout << "Guest storage full!\n"; return; }
    Guest* g = guestPtr + guestCount;
    g->id = guestCount + 1;
    g->checkedIn = false; g->roomNo = 0; g->nights = 0;
    g->roomCharge = 0; g->serviceCharge = 0; g->roomType = 0;

    cin.ignore();
    cout << "Full name: "; cin.getline(g->name, 60);
    cout << "Phone (digits only): "; cin.getline(g->phone, 20);
    cout << "ID / Passport: "; cin.getline(g->idPassport, 30);
    guestCount++;
    cout << "Guest registered! Assigned ID: " << g->id << "\n";
    saveAllData();
}

// --- Check-in ---
void checkInGuest() {
    if (guestCount == 0) { cout << "No registered guests.\n"; return; }
    for (int i = 0; i < guestCount; i++) {
        Guest* g = guestPtr + i;
        if (!g->checkedIn) cout << "  ID " << g->id << " : " << g->name << "\n";
    }
    int gid; cout << "Enter Guest ID: "; cin >> gid;
    int gi = findGuestByIdPtr(gid);
    if (gi == -1 || guests[gi].checkedIn) { cout << "Invalid guest!\n"; return; }

    cout << "Room type [0:All,1:Single,2:Double,3:Suite]: ";
    int tc; cin >> tc;
    int filterType = tc - 1;

    int freeIdx = -1;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (!roomOccupied[i] && (filterType == -1 || roomTypes[i] == filterType)) {
            freeIdx = i; break;
        }
    }
    if (freeIdx == -1) { cout << "No free rooms!\n"; return; }

    int nights; cout << "Nights: "; cin >> nights;
    if (nights < 1) nights = 1;

    Guest* g = guestPtr + gi;
    g->checkedIn = true;
    g->roomNo = roomNumbers[freeIdx];
    g->nights = nights;
    g->roomCharge = nights * roomRates[freeIdx];
    g->serviceCharge = 0;
    g->roomType = roomTypes[freeIdx];

    roomOccupied[freeIdx] = true;
    roomGuestIndex[freeIdx] = gi;
    cout << "Checked in " << g->name << " to Room " << g->roomNo << "\n";
    saveAllData();
}

// --- Services ---
void addServiceToGuest() {
    bool any = false;
    for (int i = 0; i < guestCount; i++)
        if (guests[i].checkedIn) {
            cout << "  ID " << guests[i].id << " : " << guests[i].name << "\n";
            any = true;
        }
    if (!any) { cout << "Nobody is checked in.\n"; return; }

    int gid; cout << "Enter Guest ID: "; cin >> gid;
    int gi = findGuestByIdPtr(gid);
    if (gi == -1 || !guests[gi].checkedIn) { cout << "Invalid!\n"; return; }

    cout << "1.Breakfast(150) 2.Meals(300) 3.Laundry(200) 4.RoomService(250)\nChoice: ";
    int choice; cin >> choice;
    if (serviceCount >= MAX_SERVICES) { cout << "Full!\n"; return; }

    ServiceLog* s = servicePtr + serviceCount;
    s->guestId = gid;
    switch (choice) {
        case 1: strcpy(s->serviceName, "Breakfast"); s->cost = 150; break;
        case 2: strcpy(s->serviceName, "Meals"); s->cost = 300; break;
        case 3: strcpy(s->serviceName, "Laundry"); s->cost = 200; break;
        case 4: strcpy(s->serviceName, "RoomService"); s->cost = 250; break;
        default: return;
    }
    guests[gi].serviceCharge += s->cost;
    serviceCount++;
    cout << "Added " << s->serviceName << "\n";
    saveAllData();
}

// --- Check-out ---
void checkOutGuest() {
    bool any = false;
    for (int i = 0; i < guestCount; i++)
        if (guests[i].checkedIn) {
            cout << "  ID " << guests[i].id << " : " << guests[i].name
                 << " (Room " << guests[i].roomNo << ")\n";
            any = true;
        }
    if (!any) { cout << "Nobody is checked in.\n"; return; }

    int gid; cout << "Enter Guest ID: "; cin >> gid;
    int gi = findGuestByIdPtr(gid);
    if (gi == -1 || !guests[gi].checkedIn) { cout << "Invalid!\n"; return; }

    Guest* g = guestPtr + gi;
    double total = g->roomCharge + g->serviceCharge;

    cout << "\n--- INVOICE ---\n";
    cout << "Guest      : " << g->name << "\n";
    cout << "Room       : " << g->roomNo << "\n";
    cout << "Room Charge: " << fixed << setprecision(2) << g->roomCharge << " Birr\n";
    cout << "Services   : " << g->serviceCharge << " Birr\n";
    cout << "TOTAL DUE  : " << total << " Birr\n";

    if (receiptCount < MAX_RECEIPTS) {
        Receipt* r = receiptPtr + receiptCount;
        r->receiptNo = receiptCount + 1;
        r->guestId = g->id;
        strcpy(r->guestName, g->name);
        r->roomNo = g->roomNo;
        r->nights = g->nights;
        r->roomTotal = g->roomCharge;
        r->serviceTotal = g->serviceCharge;
        r->grandTotal = total;
        strcpy(r->date, getCurrentDate().c_str());
        receiptCount++;
    }

    int ridx = findRoomIndexPtr(g->roomNo);
    if (ridx != -1) { roomOccupied[ridx] = false; roomGuestIndex[ridx] = -1; }
    g->checkedIn = false;
    cout << "Payment complete! Room is now free.\n";
    saveAllData();
}

// --- Guest List / Search / Update / Delete ---
void displayGuests() {
    if (guestCount == 0) { cout << "No guests found.\n"; return; }
    for (int i = 0; i < guestCount; i++) {
        Guest* g = guestPtr + i;
        cout << "ID " << g->id << " | " << g->name
             << " | " << g->phone
             << " | " << (g->checkedIn ? "Checked-in" : "Registered") << "\n";
    }
}

void searchGuest() {
    cin.ignore();
    string query; cout << "Search name... "; getline(cin, query);
    string q = toUpperStr(trimStr(query));
    bool found = false;
    for (int i = 0; i < guestCount; i++) {
        Guest* g = guestPtr + i;
        string nameUpper = toUpperStr(string(g->name));
        if (q.empty() || nameUpper.find(q) != string::npos) {
            cout << "ID " << g->id << " | " << g->name << "\n";
            found = true;
        }
    }
    if (!found) cout << "No guests found.\n";
}

void updateGuest() {
    int id; cout << "Enter Guest ID: "; cin >> id;
    int gi = findGuestByIdPtr(id);
    if (gi == -1) { cout << "Not found!\n"; return; }
    cin.ignore();
    Guest* g = guestPtr + gi; char buf[60];
    cout << "New name: "; cin.getline(buf, 60);
    if (strlen(buf) > 0) strcpy(g->name, buf);
    cout << "New phone: "; cin.getline(buf, 20);
    if (strlen(buf) > 0) strcpy(g->phone, buf);
    cout << "Updated!\n";
    saveAllData();
}

void deleteGuest() {
    int id; cout << "Enter Guest ID: "; cin >> id;
    int gi = findGuestByIdPtr(id);
    if (gi == -1) { cout << "Not found!\n"; return; }
    if (guests[gi].checkedIn) { cout << "Check out first!\n"; return; }
    for (int i = gi; i < guestCount - 1; i++) *(guestPtr + i) = *(guestPtr + i + 1);
    guestCount--;
    cout << "Deleted!\n";
    saveAllData();
}

// --- Stats & Reset ---
void showStatsTab() {
    int freeR = 0, occR = 0;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (roomOccupied[i]) occR++; else freeR++;
    }
    double income = 0.0;
    for (int i = 0; i < receiptCount; i++) income += receipts[i].grandTotal;

    cout << "\n--- STATS ---\n";
    cout << "Occupancy : " << fixed << setprecision(1) << (100.0 * occR / TOTAL_ROOMS) << "%\n";
    cout << "Free rooms: " << freeR << "\n";
    cout << "Guests    : " << guestCount << "\n";
    cout << "Income    : " << fixed << setprecision(2) << income << " Birr\n";
    for (int i = 0; i < receiptCount; i++) {
        Receipt* r = receiptPtr + i;
        cout << "  #" << r->receiptNo << " | " << r->guestName
             << " | " << r->grandTotal << " Birr\n";
    }
}

void resetAllData() {
    cout << "Confirm reset [1:Yes, 0:No]: ";
    int c; cin >> c;
    if (c != 1) return;
    guestCount = 0; serviceCount = 0; receiptCount = 0;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        roomOccupied[i] = false; roomGuestIndex[i] = -1;
    }
    saveAllData();
    cout << "Reset!\n";
}

// --- Chapter 5: File Handling ---
void saveAllData() {
    ofstream fg("guests_sys.dat", ios::binary);
    fg.write((char*)&guestCount, sizeof(guestCount));
    fg.write((char*)guestPtr, sizeof(Guest) * guestCount);
    fg.close();

    ofstream fr("rooms_sys.dat", ios::binary);
    fr.write((char*)roomOccPtr, sizeof(bool) * TOTAL_ROOMS);
    fr.write((char*)roomGuestIndex, sizeof(int) * TOTAL_ROOMS);
    fr.close();

    ofstream fs("services_sys.dat", ios::binary);
    fs.write((char*)&serviceCount, sizeof(serviceCount));
    fs.write((char*)servicePtr, sizeof(ServiceLog) * serviceCount);
    fs.close();

    ofstream fp("receipts_sys.dat", ios::binary);
    fp.write((char*)&receiptCount, sizeof(receiptCount));
    fp.write((char*)receiptPtr, sizeof(Receipt) * receiptCount);
    fp.close();
}

void loadAllData() {
    ifstream fg("guests_sys.dat", ios::binary);
    if (fg) {
        fg.read((char*)&guestCount, sizeof(guestCount));
        fg.read((char*)guestPtr, sizeof(Guest) * guestCount);
        fg.close();
    }
    ifstream fr("rooms_sys.dat", ios::binary);
    if (fr) {
        fr.read((char*)roomOccPtr, sizeof(bool) * TOTAL_ROOMS);
        fr.read((char*)roomGuestIndex, sizeof(int) * TOTAL_ROOMS);
        fr.close();
    }
    ifstream fs("services_sys.dat", ios::binary);
    if (fs) {
        fs.read((char*)&serviceCount, sizeof(serviceCount));
        fs.read((char*)servicePtr, sizeof(ServiceLog) * serviceCount);
        fs.close();
    }
    ifstream fp("receipts_sys.dat", ios::binary);
    if (fp) {
        fp.read((char*)&receiptCount, sizeof(receiptCount));
        fp.read((char*)receiptPtr, sizeof(Receipt) * receiptCount);
        fp.close();
    }
}

// --- Chapter 6: Strings ---
string toUpperStr(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        s[i] = toupper((unsigned char)s[i]);
    return s;
}

string trimStr(const string& s) {
    int start = 0, end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t')) start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t')) end--;
    if (start > end) return "";
    return s.substr(start, end - start + 1);
}