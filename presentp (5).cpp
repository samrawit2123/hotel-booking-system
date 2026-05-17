#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Define a structure for room
struct Room {
    int number;
    string type;
    bool isAvailable;
};

// Define a structure for guest
struct Guest {
    string name;
    int age;
    string sex;
    string idNumber;
    bool isMarried;

    void inputGuestDetails() {
        cout << "please enter your full name: ";
        getline(cin, name);
        cout << "Enter your age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter your sex (M/F): ";
        getline(cin, sex);
        cout << "Enter your ID number: ";
        getline(cin, idNumber);
        cout << "Are you married? (1 for Yes, 0 for No): ";
        cin >> isMarried;
        cin.ignore();
    }
};

class Hotel {
private:
    static const int MAX_ROOMS = 20;
    Room rooms[MAX_ROOMS];
   // Example hotel account number

    void loadRoomsFromFile() {
        ifstream inFile("hottell.txt");
        if (inFile.is_open()) {
            int i = 0;
            while (inFile >> rooms[i].number >> rooms[i].type >> rooms[i].isAvailable) {
                i++;
            }
            inFile.close();
        } else {
            cout << "Room file not found. Initializing default rooms.\n";
            initializeDefaultRooms();
        }
    }

    void saveRoomsToFile() {
        ofstream outFile("hottell.txt");
        if (outFile.is_open()) {
            for (int i = 0; i < MAX_ROOMS; i++) {
                outFile << rooms[i].number << " " << rooms[i].type << " " << rooms[i].isAvailable << "\n";
            }
            outFile.close();
        } else {
            cout << "Error: Could not save room details to file.\n";
        }
    }

    void initializeDefaultRooms() {
        for (int i = 0; i < 10; ++i) {
            rooms[i].number = i + 1;
            rooms[i].type = "Single";
            rooms[i].isAvailable = true;
        }
        for (int i = 10; i < 20; ++i) {
            rooms[i].number = i + 1;
            rooms[i].type = "Double";
            rooms[i].isAvailable = true;
        }
        saveRoomsToFile();
    }

    void logBookingDetails(const Guest& guest, int roomNumber) {
        ofstream logFile("hottell.txt", ios::app);
        if (logFile.is_open()) {
            logFile << "Guest Name: " << guest.name << "\n";
            logFile << "Guest idnumber: " << guest.idNumber << "\n";
            logFile << "Guest age: " << guest.age << "\n";
            logFile << "Guest sex: " << guest.sex << "\n";
            logFile << "Guest maried status: " << guest.isMarried << "\n";
            logFile << "Room Number: " << roomNumber << "\n";
            logFile << "-------------------------\n";
            logFile.close();
        } else {
            cout << "Error: Could not log booking details.\n";
        }
    }

public:
    Hotel() {
        loadRoomsFromFile();
    }

    ~Hotel() {
        saveRoomsToFile();
    }

    void displayAvailableRooms() {
        int availableSingle = 0, availableDouble = 0;
        cout << "\nAvailable rooms:" << endl;
        cout << "Single rooms: ";
        for (int i = 0; i < 10; ++i) {
            if (rooms[i].isAvailable) {
                cout << rooms[i].number << " ";
                availableSingle++;
            }
        }
        cout << "\nTotal available Single rooms: " << availableSingle << endl;

        cout << "Double rooms: ";
        for (int i = 10; i < 20; ++i) {
            if (rooms[i].isAvailable) {
                cout << rooms[i].number << " ";
                availableDouble++;
            }
        }
        cout << "\nTotal available Double rooms: " << availableDouble << endl;
    }

    bool bookRoom(int roomNumber) {
        for (int i = 0; i < MAX_ROOMS; i++) {
            if (rooms[i].number == roomNumber) {
                if (rooms[i].isAvailable) {
                    rooms[i].isAvailable = false;
                    return true;
                } else {
                    cout << "Room " << roomNumber << " is already booked.\n";
                    return false;
                }
            }
        }
        cout << "Invalid room number.\n";
        return false;
    }

    void processBooking() {
        Guest guest;
        guest.inputGuestDetails();

        string roomTypeChoice;
        cout << "Which room type would you like to book? (Single/Double): ";
        cin >> roomTypeChoice;
        cin.ignore();

        bool roomFound = false;
        int roomNumber;

        if (roomTypeChoice == "Single") {
            cout << "Available Single rooms: ";
            for (int i = 0; i < 10; ++i) {
                if (rooms[i].isAvailable) {
                    cout << rooms[i].number << " ";
                }
            }
            cout << "\nPlease select a room number from above: ";
            cin >> roomNumber;
            cin.ignore();
            roomFound = bookRoom(roomNumber);
        } else if (roomTypeChoice == "Double") {
            cout << "Available Double rooms: ";
            for (int i = 10; i < 20; ++i) {
                if (rooms[i].isAvailable) {
                    cout << rooms[i].number << " ";
                }
            }
            cout << "\nPlease select a room number from above: ";
            cin >> roomNumber;
            cin.ignore();
            roomFound = bookRoom(roomNumber);
        } else {
            cout << "Invalid room type!" << endl;
            return;
        }

        if (roomFound) {
        	cout<<"ATTENTION : PLEASE DO NOT FORGET HAVING RECEIPT AFTER THE PAYMENT!!\n";
            cout << "The cost of the room is $100. Please transfer the money to account number: 10065432"  << endl;
            cout << "Have you made the payment? (yes/no): ";
            string paymentStatus;
            cin >> paymentStatus;
            cin.ignore();

            if (paymentStatus == "yes") {
                logBookingDetails(guest, roomNumber);
                cout << "Booking successful. YOU CAN GET YPUR ROOM KEY FROM HOTELKEEPER." << endl;
                cout << "You have booked room number " << roomNumber << "." << endl;
            } else {
                cout << "Payment not completed. Booking failed." << endl;
                rooms[roomNumber - 1].isAvailable = true; // Revert availability
            }
        }
    }
};

int main() {
    Hotel hotel;
    int choice;

    while (true) {
        cout << "\n.......WELCOME TO YADOT HOTEL...\n";
        cout << "1. Show available rooms\n";
        cout << "2. Book a room\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                hotel.displayAvailableRooms();
                break;
            case 2:
                hotel.processBooking();
                break;
            case 3:
                cout << "Exiting the system. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    }

    return 0;
}
