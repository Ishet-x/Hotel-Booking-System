#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <ctime>

using namespace std;

// Room information
struct Room {
    int roomNumber;
    string type;
    double price;
};

// Booking information
struct Booking {
    int bookingID;
    string guestName;
    string phone;
    int roomNumber;
    string checkIn;
    string checkOut;
    double totalCost;
    string status;
};

class Hotel {
private:
    vector<Room> rooms;
    vector<Booking> bookings;
    int nextBookingID;

    // Load saved bookings from file
    void loadBookings() {
        ifstream file("hotel_bookings.txt");
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Booking b;
            string value;

            getline(ss, value, '|');
            b.bookingID = stoi(value);

            getline(ss, b.guestName, '|');
            getline(ss, b.phone, '|');

            getline(ss, value, '|');
            b.roomNumber = stoi(value);

            getline(ss, b.checkIn, '|');
            getline(ss, b.checkOut, '|');

            getline(ss, value, '|');
            b.totalCost = stod(value);

            getline(ss, b.status);

            bookings.push_back(b);

            if (b.bookingID >= nextBookingID) {
                nextBookingID = b.bookingID + 1;
            }
        }

        file.close();
    }

    // Save bookings to file
    void saveBookings() {
        ofstream file("hotel_bookings.txt");

        for (const Booking& b : bookings) {
            file << b.bookingID << "|"
                 << b.guestName << "|"
                 << b.phone << "|"
                 << b.roomNumber << "|"
                 << b.checkIn << "|"
                 << b.checkOut << "|"
                 << b.totalCost << "|"
                 << b.status << endl;
        }

        file.close();
    }

    // Find a room by its number
    Room* findRoom(int number) {
        for (Room& room : rooms) {
            if (room.roomNumber == number) {
                return &room;
            }
        }
        return nullptr;
    }

    // Check whether two booking periods overlap
    bool isRoomAvailable(int roomNumber,
                         string checkIn,
                         string checkOut) {
        for (const Booking& b : bookings) {
            if (b.roomNumber == roomNumber &&
                b.status == "Active") {

                if (b.checkIn < checkOut &&
                    checkIn < b.checkOut) {
                    return false;
                }
            }
        }
        return true;
    }

    // Calculate the number of nights
    int calculateNights(string start, string end) {
        int y1, m1, d1, y2, m2, d2;

        sscanf(start.c_str(), "%d-%d-%d", &y1, &m1, &d1);
        sscanf(end.c_str(), "%d-%d-%d", &y2, &m2, &d2);

        tm date1 = {};
        date1.tm_year = y1 - 1900;
        date1.tm_mon = m1 - 1;
        date1.tm_mday = d1;

        tm date2 = {};
        date2.tm_year = y2 - 1900;
        date2.tm_mon = m2 - 1;
        date2.tm_mday = d2;

        time_t time1 = mktime(&date1);
        time_t time2 = mktime(&date2);

        return static_cast<int>(
            difftime(time2, time1) / (60 * 60 * 24)
        );
    }

    // Validate date format and calendar date
    bool validDate(string date) {
        int y, m, d;
        char extra;

        if (sscanf(date.c_str(), "%d-%d-%d%c",
                   &y, &m, &d, &extra) != 3) {
            return false;
        }

        if (y < 2000 || m < 1 || m > 12) {
            return false;
        }

        int days[] = {31,28,31,30,31,30,
                      31,31,30,31,30,31};

        bool leap = (y % 400 == 0) ||
                    (y % 4 == 0 && y % 100 != 0);

        if (leap) {
            days[1] = 29;
        }

        return d >= 1 && d <= days[m - 1];
    }

    // Read a valid date
    string getDate(string message) {
        string date;

        while (true) {
            cout << message;
            cin >> date;

            if (validDate(date)) {
                return date;
            }

            cout << "Invalid date. Use YYYY-MM-DD.\n";
        }
    }

public:
    Hotel() {
        nextBookingID = 1001;

        // Initialize hotel rooms
        rooms.push_back({101, "Standard", 50});
        rooms.push_back({102, "Standard", 50});
        rooms.push_back({103, "Deluxe", 80});
        rooms.push_back({104, "Deluxe", 80});
        rooms.push_back({105, "Suite", 120});
        rooms.push_back({106, "Suite", 120});

        loadBookings();
    }

    // Display all rooms
    void displayRooms() {
        cout << "\n========== HOTEL ROOMS ==========\n";

        for (const Room& room : rooms) {
            cout << "Room: " << room.roomNumber
                 << " | Type: " << room.type
                 << " | Price per night: $" << room.price
                 << endl;
        }
    }

    // Book a room
    void bookRoom() {
        Booking b;

        cout << "\n========== ROOM BOOKING ==========\n";

        cout << "Enter guest name: ";
        getline(cin >> ws, b.guestName);

        cout << "Enter phone number: ";
        cin >> b.phone;

        if (b.guestName.find('|') != string::npos ||
            b.phone.find('|') != string::npos) {
            cout << "Invalid character in input.\n";
            return;
        }

        b.checkIn = getDate("Check-in date (YYYY-MM-DD): ");
        b.checkOut = getDate("Check-out date (YYYY-MM-DD): ");

        if (b.checkOut <= b.checkIn) {
            cout << "Check-out must be after check-in.\n";
            return;
        }

        displayRooms();

        cout << "\nEnter room number: ";
        int number;

        if (!(cin >> number)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid room number.\n";
            return;
        }

        Room* room = findRoom(number);

        if (room == nullptr) {
            cout << "Room does not exist.\n";
            return;
        }

        if (!isRoomAvailable(number, b.checkIn, b.checkOut)) {
            cout << "Sorry, this room is already booked "
                 << "for those dates.\n";
            return;
        }

        int nights = calculateNights(b.checkIn, b.checkOut);

        b.bookingID = nextBookingID++;
        b.roomNumber = number;
        b.totalCost = nights * room->price;
        b.status = "Active";

        bookings.push_back(b);
        saveBookings();

        cout << "\nBooking successful!\n";
        cout << "Booking ID: " << b.bookingID << endl;
        cout << "Guest: " << b.guestName << endl;
        cout << "Room: " << b.roomNumber << endl;
        cout << "Number of nights: " << nights << endl;
        cout << "Total cost: $" << b.totalCost << endl;
    }

    // Display all bookings
    void viewBookings() {
        cout << "\n========== ALL BOOKINGS ==========\n";

        if (bookings.empty()) {
            cout << "No bookings found.\n";
            return;
        }

        for (const Booking& b : bookings) {
            cout << "\nBooking ID: " << b.bookingID
                 << "\nGuest: " << b.guestName
                 << "\nPhone: " << b.phone
                 << "\nRoom: " << b.roomNumber
                 << "\nCheck-in: " << b.checkIn
                 << "\nCheck-out: " << b.checkOut
                 << "\nTotal: $" << b.totalCost
                 << "\nStatus: " << b.status << endl;
        }
    }

    // Search for a booking
    void searchBooking() {
        int id;

        cout << "\nEnter booking ID: ";

        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid booking ID.\n";
            return;
        }

        for (const Booking& b : bookings) {
            if (b.bookingID == id) {
                cout << "\nBooking found!\n";
                cout << "Guest: " << b.guestName << endl;
                cout << "Room: " << b.roomNumber << endl;
                cout << "Check-in: " << b.checkIn << endl;
                cout << "Check-out: " << b.checkOut << endl;
                cout << "Total: $" << b.totalCost << endl;
                cout << "Status: " << b.status << endl;
                return;
            }
        }

        cout << "Booking not found.\n";
    }

    // Cancel a booking
    void cancelBooking() {
        int id;

        cout << "\nEnter booking ID to cancel: ";

        if (!(cin >> id)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid booking ID.\n";
            return;
        }

        for (Booking& b : bookings) {
            if (b.bookingID == id && b.status == "Active") {
                b.status = "Cancelled";
                saveBookings();

                cout << "Booking cancelled successfully.\n";
                return;
            }
        }

        cout << "Active booking not found.\n";
    }

    // Main menu
    void menu() {
        int choice;

        do {
            cout << "\n================================\n";
            cout << "       HOTEL BOOKING SYSTEM\n";
            cout << "================================\n";
            cout << "1. Display Rooms\n";
            cout << "2. Book a Room\n";
            cout << "3. View All Bookings\n";
            cout << "4. Search Booking\n";
            cout << "5. Cancel Booking\n";
            cout << "0. Exit\n";
            cout << "Enter choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }

            switch (choice) {
                case 1:
                    displayRooms();
                    break;

                case 2:
                    bookRoom();
                    break;

                case 3:
                    viewBookings();
                    break;

                case 4:
                    searchBooking();
                    break;

                case 5:
                    cancelBooking();
                    break;

                case 0:
                    cout << "Thank you for using our hotel system!\n";
                    break;

                default:
                    cout << "Invalid choice. Try again.\n";
            }

        } while (choice != 0);
    }
};

int main() {
    Hotel hotel;
    hotel.menu();

    return 0;
}
