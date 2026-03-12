/*
 * ============================================================
 *          HOTEL MANAGEMENT SYSTEM - C++ Program
 * ============================================================
 * Features:
 *   - View all rooms with availability
 *   - Book a room (prevents double-booking)
 *   - Check-out and calculate final bill
 *   - Supports Single, Double, and Deluxe room types
 * ============================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ─────────────────────────────────────────
//  Constants: Room rates per day (in INR)
// ─────────────────────────────────────────
const int SINGLE_RATE  = 1000;
const int DOUBLE_RATE  = 2000;
const int DELUXE_RATE  = 3500;
const int TOTAL_ROOMS  = 6;   // Total number of rooms in the hotel

// ─────────────────────────────────────────
//  Structure: Room
// ─────────────────────────────────────────
struct Room {
    int    roomNumber;          // Unique room identifier
    string roomType;            // "Single", "Double", or "Deluxe"
    bool   isBooked;            // true = Booked, false = Available
    string customerName;        // Name of the guest (empty if not booked)
    int    daysStayed;          // Number of days the customer will stay
};

// ─────────────────────────────────────────
//  Global array of rooms
// ─────────────────────────────────────────
Room rooms[TOTAL_ROOMS];

// ─────────────────────────────────────────
//  Function Prototypes
// ─────────────────────────────────────────
void initializeRooms();
void displayHeader(const string& title);
void viewRooms();
void bookRoom();
void checkOut();
int  calculateBill(const string& roomType, int days);

// ============================================================
//  initializeRooms()
//  Pre-fills hotel rooms with room numbers, types & availability
// ============================================================
void initializeRooms() {
    // Room Numbers 101-102: Single Rooms
    rooms[0] = {101, "Single",  false, "", 0};
    rooms[1] = {102, "Single",  false, "", 0};

    // Room Numbers 201-202: Double Rooms
    rooms[2] = {201, "Double",  false, "", 0};
    rooms[3] = {202, "Double",  false, "", 0};

    // Room Numbers 301-302: Deluxe Rooms
    rooms[4] = {301, "Deluxe",  false, "", 0};
    rooms[5] = {302, "Deluxe",  false, "", 0};
}

// ============================================================
//  displayHeader()
//  Prints a formatted section header for cleaner output
// ============================================================
void displayHeader(const string& title) {
    cout << "\n";
    cout << "============================================\n";
    cout << "  " << title << "\n";
    cout << "============================================\n";
}

// ============================================================
//  viewRooms()
//  Displays all rooms along with their current status
// ============================================================
void viewRooms() {
    displayHeader("ALL ROOMS - AVAILABILITY STATUS");

    cout << left
         << setw(12) << "Room No."
         << setw(12) << "Type"
         << setw(14) << "Status"
         << setw(20) << "Guest Name"
         << "\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < TOTAL_ROOMS; i++) {
        string status     = rooms[i].isBooked ? "Booked"    : "Available";
        string guestName  = rooms[i].isBooked ? rooms[i].customerName : "---";

        cout << left
             << setw(12) << rooms[i].roomNumber
             << setw(12) << rooms[i].roomType
             << setw(14) << status
             << setw(20) << guestName
             << "\n";
    }
    cout << "------------------------------------------------------------\n";
}

// ============================================================
//  bookRoom()
//  Allows a customer to book an available room
// ============================================================
void bookRoom() {
    displayHeader("BOOK A ROOM");

    int roomNum;
    cout << "Enter Room Number to Book: ";
    cin  >> roomNum;

    // Search for the room in the array
    int index = -1;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (rooms[i].roomNumber == roomNum) {
            index = i;
            break;
        }
    }

    // Invalid room number check
    if (index == -1) {
        cout << "\n  [ERROR] Room number " << roomNum << " does not exist!\n";
        return;
    }

    // Check if already booked
    if (rooms[index].isBooked) {
        cout << "\n  [ERROR] Room " << roomNum << " is already BOOKED!\n";
        cout << "  Please choose a different room.\n";
        return;
    }

    // Collect customer details
    string name;
    int    days;

    cin.ignore(); // Clear leftover newline from buffer
    cout << "Enter Customer Name   : ";
    getline(cin, name);

    cout << "Enter Number of Days  : ";
    cin  >> days;

    // Validate days input
    if (days <= 0) {
        cout << "\n  [ERROR] Number of days must be at least 1.\n";
        return;
    }

    // Update room record
    rooms[index].isBooked      = true;
    rooms[index].customerName  = name;
    rooms[index].daysStayed    = days;

    // Confirmation output
    cout << "\n--------------------------------------------\n";
    cout << "  Room Booked Successfully!\n";
    cout << "--------------------------------------------\n";
    cout << "  Room Number  : " << rooms[index].roomNumber  << "\n";
    cout << "  Room Type    : " << rooms[index].roomType    << "\n";
    cout << "  Guest Name   : " << rooms[index].customerName << "\n";
    cout << "  Days Booked  : " << rooms[index].daysStayed  << "\n";
    cout << "  Bill Amount  : Rs." << calculateBill(rooms[index].roomType, days) << "\n";
    cout << "--------------------------------------------\n";
}

// ============================================================
//  calculateBill()
//  Returns total bill based on room type and number of days
// ============================================================
int calculateBill(const string& roomType, int days) {
    int ratePerDay = 0;

    if (roomType == "Single") {
        ratePerDay = SINGLE_RATE;
    } else if (roomType == "Double") {
        ratePerDay = DOUBLE_RATE;
    } else if (roomType == "Deluxe") {
        ratePerDay = DELUXE_RATE;
    }

    return ratePerDay * days;
}

// ============================================================
//  checkOut()
//  Processes customer check-out and displays final bill
// ============================================================
void checkOut() {
    displayHeader("CUSTOMER CHECK-OUT");

    int roomNum;
    cout << "Enter Room Number for Check-Out: ";
    cin  >> roomNum;

    // Search for the room
    int index = -1;
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        if (rooms[i].roomNumber == roomNum) {
            index = i;
            break;
        }
    }

    // Invalid room number check
    if (index == -1) {
        cout << "\n  [ERROR] Room number " << roomNum << " does not exist!\n";
        return;
    }

    // Room not booked check
    if (!rooms[index].isBooked) {
        cout << "\n  [ERROR] Room " << roomNum << " is not currently booked.\n";
        return;
    }

    // Calculate and display final bill
    int totalBill = calculateBill(rooms[index].roomType, rooms[index].daysStayed);

    cout << "\n============================================\n";
    cout << "           FINAL BILL RECEIPT\n";
    cout << "============================================\n";
    cout << "  Room Number  : " << rooms[index].roomNumber   << "\n";
    cout << "  Room Type    : " << rooms[index].roomType     << "\n";
    cout << "  Guest Name   : " << rooms[index].customerName << "\n";
    cout << "  Days Stayed  : " << rooms[index].daysStayed   << "\n";
    cout << "  Rate/Day     : Rs." << calculateBill(rooms[index].roomType, 1) << "\n";
    cout << "--------------------------------------------\n";
    cout << "  TOTAL BILL   : Rs." << totalBill              << "\n";
    cout << "============================================\n";
    cout << "  Thank you for staying with us!\n";
    cout << "  Have a safe journey!\n";
    cout << "============================================\n";

    // Free up the room (reset to default)
    rooms[index].isBooked     = false;
    rooms[index].customerName = "";
    rooms[index].daysStayed   = 0;

    cout << "\n  Room " << roomNum << " is now marked as Available.\n";
}

// ============================================================
//  main()
//  Entry point — drives the menu-based console application
// ============================================================
int main() {
    // Set up rooms when program starts
    initializeRooms();

    int choice;

    cout << "\n============================================\n";
    cout << "    WELCOME TO THE GRAND HOTEL SYSTEM\n";
    cout << "============================================\n";

    // Main program loop — runs until user exits
    do {
        cout << "\n------------- MAIN MENU ----------------\n";
        cout << "  1. View All Rooms\n";
        cout << "  2. Book a Room\n";
        cout << "  3. Check-Out\n";
        cout << "  4. Exit\n";
        cout << "----------------------------------------\n";
        cout << "  Enter your choice (1-4): ";
        cin  >> choice;

        // Handle menu selection
        switch (choice) {
            case 1:
                viewRooms();
                break;

            case 2:
                bookRoom();
                break;

            case 3:
                checkOut();
                break;

            case 4:
                cout << "\n  Thank you for using Grand Hotel System.\n";
                cout << "  Goodbye!\n\n";
                break;

            default:
                // Handle any invalid input
                cout << "\n  [ERROR] Invalid choice! Please enter 1, 2, 3, or 4.\n";
                break;
        }

    } while (choice != 4);  // Keep looping until Exit (4) is chosen

    return 0;
}
