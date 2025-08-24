#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
#include <limits>
#include <map>
#include <set>
#include <sstream>  // ✅ Needed for userExists()
using namespace std;

// --------------------- Forward Declarations ---------------------
void signUp();
void login();
void displayMenu();
void bookTicket();
void viewBooking();
void cancelBooking();

bool validateDate(const string &date);
bool validatePhone(const string &phone);
bool validateEmail(const string &email);
bool validateUPI(const string &upi);
bool validateCard(const string &card, const string &cvv);
bool processPayment(double amount);

string selectCountry();
string chooseFromList(const vector<string> &options, const string &prompt);
vector<string> mapKeys(const map<string, vector<string>> &m);
bool routeAvailable(const string &country, const string &src, const string &dst);

// --------------------- Simple “DB” In-Memory ---------------------
static map<string, map<string, vector<string>>> PICKUP_DB = {
    {"India", {
        {"Chennai",    {"Koyambedu", "Egmore", "Tambaram"}},
        {"Bengaluru",  {"Majestic", "Silk Board", "Electronic City"}},
        {"Hyderabad",  {"Miyapur", "Secunderabad", "LB Nagar"}},
        {"Mumbai",     {"Borivali", "Dadar", "Andheri"}}
    }},
    {"USA", {
        {"New York",       {"Penn Station", "Port Authority"}},
        {"Boston",         {"South Station", "Back Bay"}},
        {"Washington DC",  {"Union Station"}}
    }}
};

static map<string, vector<string>> BUSES_BY_COUNTRY = {
    {"India", {"Red Travels", "Blue Travels", "Green Travels"}},
    {"USA",   {"Greyhound", "Megabus", "BoltBus"}}
};

// Allowed routes per country (src->dst string key)
static map<string, set<string>> ROUTES_BY_COUNTRY = {
    {"India", {
        "Chennai->Bengaluru",
        "Bengaluru->Hyderabad",
        "Chennai->Hyderabad",
        "Mumbai->Bengaluru",
        "Hyderabad->Chennai"
    }},
    {"USA", {
        "New York->Boston",
        "Boston->New York",
        "New York->Washington DC"
    }}
};

// --------------------- Globals ---------------------
string currentUser = "";
string currentCountry = "India"; // default; user will choose at start

// --------------------- Utilities ---------------------
vector<string> mapKeys(const map<string, vector<string>> &m) {
    vector<string> keys;
    for (const auto &kv : m) keys.push_back(kv.first);
    return keys;
}

string chooseFromList(const vector<string> &options, const string &prompt) {
    if (options.empty()) return "";
    int choice = -1;
    while (true) {
        cout << "\n" << prompt << "\n";
        for (size_t i = 0; i < options.size(); ++i) {
            cout << i + 1 << ". " << options[i] << "\n";
        }
        cout << "Enter choice (1-" << options.size() << "): ";
        cin >> choice;
        if (cin.fail() || choice < 1 || (size_t)choice > options.size()) {
            cout << "Invalid choice! Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return options[choice - 1];
        }
    }
}

string routeKey(const string &src, const string &dst) {
    return src + "->" + dst;
}

bool routeAvailable(const string &country, const string &src, const string &dst) {
    auto it = ROUTES_BY_COUNTRY.find(country);
    if (it == ROUTES_BY_COUNTRY.end()) return false;
    const auto &routes = it->second;
    return routes.count(routeKey(src, dst)) > 0;
}

// --------------------- Validators ---------------------
bool validatePhone(const string &phone) {
    if (phone.length() != 10) return false;
    for (char c : phone) if (!isdigit(c)) return false;
    return true;
}

bool validateEmail(const string &email) {
    if (email.empty()) return true; // optional
    size_t atPos = email.find('@');
    size_t dotPos = email.rfind('.');
    return (atPos != string::npos && dotPos != string::npos && atPos < dotPos && atPos > 0 && dotPos < email.size() - 1);
}

bool validateDate(const string &date) {
    if (date.length() != 10 || date[2] != '-' || date[5] != '-') return false;
    string dd = date.substr(0, 2);
    string mm = date.substr(3, 2);
    string yyyy = date.substr(6, 4);
    for (char c : dd + mm + yyyy) if (!isdigit(c)) return false;
    int day = stoi(dd), month = stoi(mm), year = stoi(yyyy);
    if (year < 1900 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    int mdays = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11) mdays = 30;
    if (month == 2) {
        bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        mdays = leap ? 29 : 28;
    }
    return day >= 1 && day <= mdays;
}

bool validateUPI(const string &upi) {
    size_t at = upi.find('@');
    return at != string::npos && at > 0 && at < upi.size() - 1;
}

bool validateCard(const string &card, const string &cvv) {
    if (card.length() != 16 || cvv.length() != 3) return false;
    for (char c : card) if (!isdigit(c)) return false;
    for (char c : cvv) if (!isdigit(c)) return false;
    return true;
}

// --------------------- Payment ---------------------
bool processPayment(double amount) {
    int mode;
    cout << "\nSelect Payment Method:\n"
         << "1. UPI\n2. Credit Card\n3. Debit Card\n4. Net Banking\nChoice: ";
    cin >> mode;

    if (mode == 1) {
        string upi;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        do {
            cout << "Enter UPI ID: ";
            getline(cin, upi);
            if (!validateUPI(upi)) cout << "Invalid UPI ID! Try again.\n";
        } while (!validateUPI(upi));
    } else if (mode == 2 || mode == 3) {
        string card, cvv;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        do {
            cout << "Enter Card Number (16 digits): ";
            getline(cin, card);
            cout << "Enter CVV (3 digits): ";
            getline(cin, cvv);
            if (!validateCard(card, cvv)) cout << "Invalid card details! Try again.\n";
        } while (!validateCard(card, cvv));
    } else if (mode == 4) {
        cout << "Redirecting to Net Banking... (Simulated)\n";
    } else {
        cout << "Invalid payment option!\n";
        return false;
    }

    cout << "\nOTP Sent: 1234 (Simulated)\nEnter OTP: ";
    string otp;
    cin >> otp;
    if (otp == "1234") {
        cout << "Payment of Rs." << fixed << setprecision(2) << amount << " Successful!\n";
        return true;
    } else {
        cout << "Payment Failed! Invalid OTP.\n";
        return false;
    }
}

// --------------------- Auth ---------------------

// ✅ Check if user exists in CSV by phone number
bool userExists(const string &phone) {
    ifstream file("users.csv");
    if (!file) return false;
    string line;

    // Skip header if present
    if (getline(file, line)) {
        if (line.rfind("Name,DOB,Gender,State,Phone,Email", 0) != 0) {
            // first line wasn't a header; process it
            stringstream ss(line);
            string name, dob, gender, state, storedPhone, email;
            getline(ss, name, ',');
            getline(ss, dob, ',');
            getline(ss, gender, ',');
            getline(ss, state, ',');
            getline(ss, storedPhone, ',');
            getline(ss, email, ',');
            if (storedPhone == phone) { currentUser = name; return true; }
        }
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string name, dob, gender, state, storedPhone, email;
        getline(ss, name, ',');
        getline(ss, dob, ',');
        getline(ss, gender, ',');
        getline(ss, state, ',');
        getline(ss, storedPhone, ',');
        getline(ss, email, ',');
        if (storedPhone == phone) { currentUser = name; return true; }
    }
    return false;
}

void signUp() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string name, dob, gender, state, phone, email;

    cout << "\n--- New User Registration ---\n";
    cout << "Enter Name: ";
    getline(cin, name);

    do {
        cout << "Enter DOB (dd-mm-yyyy): ";
        cin >> dob;
        if (!validateDate(dob)) cout << "Invalid Date! Try again.\n";
    } while (!validateDate(dob));

    cout << "Enter Gender (Male/Female/Other): ";
    cin >> gender;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter State: ";
    getline(cin, state);

    do {
        cout << "Enter Phone Number (10 digits): ";
        cin >> phone;
        if (!validatePhone(phone)) cout << "Invalid phone number! Try again.\n";
    } while (!validatePhone(phone));

    // Check if phone already exists
    if (userExists(phone)) {
        cout << "User with this phone number already exists! Please login.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do {
        cout << "Enter Email (optional): ";
        getline(cin, email);
        if (!validateEmail(email)) cout << "Invalid email! Try again.\n";
    } while (!validateEmail(email));

    cout << "\nOTP Generated: 1234 (Simulated)\nOTP Verified!\n";
    cout << "Account Created Successfully!\n";

    // Append to users.csv (write header if file is empty)
    bool writeHeader = false;
    {
        ifstream check("users.csv", ios::binary | ios::ate);
        writeHeader = !check || check.tellg() == 0;
    }
    ofstream userFile("users.csv", ios::app);
    if (writeHeader) userFile << "Name,DOB,Gender,State,Phone,Email\n";
    userFile << name << "," << dob << "," << gender << "," << state << "," << phone << "," << email << "\n";
    userFile.close();

    currentUser = name;
}

void login() {
    string phone;
    cout << "\n--- Existing User Login ---\n";

    do {
        cout << "Enter Phone Number: ";
        cin >> phone;
        if (!validatePhone(phone)) cout << "Invalid phone number! Try again.\n";
    } while (!validatePhone(phone));

    if (userExists(phone)) {
        cout << "OTP Generated: 1234 (Simulated)\nOTP Verified!\n";
        cout << "Login Successful! Welcome back, " << currentUser << ".\n";
    } else {
        cout << "User not found! Redirecting to Sign Up...\n";
        signUp();  // ✅ Automatically sign up if user not found
        if (currentUser.empty()) {
            cout << "Sign Up failed. Please try again.\n";
        }
    }
}

// --------------------- Country Selection ---------------------
string selectCountry() {
    vector<string> countries;
    for (const auto &kv : PICKUP_DB) countries.push_back(kv.first);
    return chooseFromList(countries, "Select Country");
}

// --------------------- Menu & Booking ---------------------
void displayMenu() {
    int choice;
   do {
    cout << "\n===== Main Menu =====\n";
    cout << "1. Book Ticket\n";
    cout << "2. View Booking\n";
    cout << "3. Cancel Booking\n"; // ✅ Added
    cout << "4. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1: bookTicket(); break;
        case 2: viewBooking(); break;
        case 3: cancelBooking(); break; // ✅ Added
        case 4: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice! Try again.\n";
    }
} while (choice != 4);
}
void bookTicket() {
    // Grab available cities for the chosen country
    auto countryIt = PICKUP_DB.find(currentCountry);
    if (countryIt == PICKUP_DB.end() || countryIt->second.empty()) {
        cout << "Sorry, service not available in " << currentCountry << ".\n";
        return;
    }
    const auto &cityMap = countryIt->second;
    vector<string> cities = mapKeys(cityMap);

    // Select source & destination from allowed list
    string source = chooseFromList(cities, "--- Select Source City ---");
    string destination;
    do {
        destination = chooseFromList(cities, "--- Select Destination City (different from Source) ---");
        if (destination == source) cout << "Source and destination cannot be the same. Pick again.\n";
    } while (destination == source);

    // Check route availability for the country
    if (!routeAvailable(currentCountry, source, destination)) {
        cout << "No buses available on this route in " << currentCountry << ".\n";
        return;
    }

    // Pickup point for source city
    const auto &pickupList = cityMap.at(source);
    if (pickupList.empty()) {
        cout << "No pickup points available for " << source << ".\n";
        return;
    }
    string pickupPoint = chooseFromList(pickupList, "--- Select Pickup Point ---");

    // Dates
    string date, returnDate;
    do {
        cout << "Enter Date of Journey (dd-mm-yyyy): ";
        cin >> date;
        if (!validateDate(date)) cout << "Invalid date! Try again.\n";
    } while (!validateDate(date));

    string returnChoice;
    cout << "Do you want Return Journey? (yes/no): ";
    cin >> returnChoice;
    if (returnChoice == "yes") {
        do {
            cout << "Enter Return Date (dd-mm-yyyy): ";
            cin >> returnDate;
            if (!validateDate(returnDate)) cout << "Invalid date! Try again.\n";
        } while (!validateDate(returnDate));
    }

    // Bus Operators
    cout << "\n--- Select Bus Operator ---\n";
    cout << "1. Red Travels\n2. Blue Travels\n3. Green Travels\nEnter choice (1-3): ";
    int operatorChoice;
    cin >> operatorChoice;
    if (operatorChoice < 1 || operatorChoice > 3) {
        cout << "Invalid operator!\n";
        return;
    }

    // ✅ Show timings based on operator
    cout << "\n--- Select Bus Timing ---\n";
    vector<string> timings;
    if (operatorChoice == 1)      timings = {"06:00 AM", "09:00 AM", "11:30 PM"};
    else if (operatorChoice == 2) timings = {"07:00 AM", "01:00 PM", "10:00 PM"};
    else                          timings = {"08:30 AM", "03:00 PM", "09:00 PM"};

    for (size_t i = 0; i < timings.size(); ++i) {
        cout << i + 1 << ". " << timings[i] << "\n";
    }
    int timingChoice;
    cout << "Enter choice (1-3): ";
    cin >> timingChoice;
    if (timingChoice < 1 || timingChoice > 3) {
        cout << "Invalid timing choice!\n";
        return;
    }
    string timing = timings[timingChoice - 1];

    // 💰 Dynamic fare based on operator + timing
    double fare = 0.0;
    if (operatorChoice == 1) { // Red Travels
        if (timingChoice == 1) fare = 600.00;
        else if (timingChoice == 2) fare = 700.00;
        else fare = 750.00;
    } else if (operatorChoice == 2) { // Blue Travels
        if (timingChoice == 1) fare = 650.00;
        else if (timingChoice == 2) fare = 720.00;
        else fare = 780.00;
    } else if (operatorChoice == 3) { // Green Travels
        if (timingChoice == 1) fare = 500.00;
        else if (timingChoice == 2) fare = 550.00;
        else fare = 600.00;
    }

    cout << "\nSelected Operator: "
         << ((operatorChoice == 1) ? "Red Travels" : (operatorChoice == 2) ? "Blue Travels" : "Green Travels");
    cout << "\nSelected Timing: " << timing;
    cout << "\nFare: Rs." << fixed << setprecision(2) << fare;

    char confirm;
    cout << "\nConfirm booking? (Y/N): ";
    cin >> confirm;
    if (confirm != 'Y' && confirm != 'y') {
        cout << "Booking Cancelled. Returning to Main Menu.\n";
        return;
    }

    // Passenger & Seat
    vector<string> seats = {"1", "2", "3", "4", "5"};
    string seat = chooseFromList(seats, "--- Select Seat ---");

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string passengerName;
    cout << "Enter Passenger Name: ";
    getline(cin, passengerName);

    if (processPayment(fare)) {
        cout << "\nBooking Confirmed!\n"
             << "User: " << (currentUser.empty() ? passengerName : currentUser)
             << " | Country: " << currentCountry
             << " | Route: " << source << " -> " << destination
             << " | Pickup: " << pickupPoint
             << " | Bus: " << ((operatorChoice == 1) ? "Red Travels" : (operatorChoice == 2) ? "Blue Travels" : "Green Travels")
             << " | Timing: " << timing
             << " | Seat: " << seat
             << " | DOJ: " << date;
        if (returnChoice == "yes") cout << " | Return: " << returnDate;
        cout << "\n";

        // Append to bookings.csv (write header if empty)
        bool writeHeader = false;
        {
            ifstream check("bookings.csv", ios::binary | ios::ate);
            writeHeader = !check || check.tellg() == 0;
        }
        ofstream bookingFile("bookings.csv", ios::app);
        if (writeHeader) bookingFile << "User,Country,Source,Destination,PickupPoint,Bus,Timing,Seat,Fare,DOJ,ReturnDate\n";

        string busOperator = (operatorChoice == 1) ? "Red Travels" : (operatorChoice == 2) ? "Blue Travels" : "Green Travels";
        bookingFile << (currentUser.empty() ? passengerName : currentUser) << ","
                    << currentCountry << "," << source << "," << destination << ","
                    << pickupPoint << "," << busOperator << "," << timing << ","
                    << seat << "," << fixed << setprecision(2) << fare << ","
                    << date << ",";
        if (returnChoice == "yes") bookingFile << returnDate;
        bookingFile << "\n";
        bookingFile.close();
    } else {
        cout << "Booking Failed due to Payment Error!\n";
    }
}

void viewBooking() {
    ifstream file("bookings.csv");
    if (!file) {
        cout << "No bookings found!\n";
        return;
    }
    string line;
    cout << "\n--- Your Bookings ---\n";

    // Read header
    if (!getline(file, line)) { cout << "No data.\n"; return; }

    bool found = false;
    while (getline(file, line)) {
        // Simple filter: show lines containing currentUser at start of line
        if (!currentUser.empty() && line.rfind(currentUser + ",", 0) == 0) {
            cout << line << "\n";
            found = true;
        }
    }
    if (!found) cout << "No bookings found for " << currentUser << ".\n";
    file.close();
}

void cancelBooking() {
    cout << "\n--- Cancel Booking ---\n";

    ifstream bookingFile("bookings.csv");
    if (!bookingFile.is_open()) {
        cout << "No bookings found.\n";
        return;
    }

    vector<string> lines;
    string line;
    bool found = false;
    int displayIndex = 1; // For user-friendly numbering
    vector<int> userBookingIndices;

    // Read all lines into vector
    while (getline(bookingFile, line)) {
        lines.push_back(line);
    }
    bookingFile.close();

    if (lines.size() <= 1) {
        cout << "No bookings found.\n";
        return;
    }

    // Show current user's bookings
    cout << "\nYour Bookings:\n";
    for (int i = 1; i < lines.size(); i++) { // Start from 1 to skip header
        if (lines[i].find(currentUser) != string::npos) {
            cout << displayIndex << ". " << lines[i] << "\n";
            userBookingIndices.push_back(i);
            found = true;
            displayIndex++;
        }
    }

    if (!found) {
        cout << "No bookings available for cancellation.\n";
        return;
    }

    int cancelChoice;
    cout << "\nEnter booking number to cancel: ";
    cin >> cancelChoice;

    if (cancelChoice <= 0 || cancelChoice > userBookingIndices.size()) {
        cout << "Invalid choice!\n";
        return;
    }

    int actualIndex = userBookingIndices[cancelChoice - 1];
    string bookingDetails = lines[actualIndex];

    // Extract fare (last value after last comma)
    size_t lastComma = bookingDetails.find_last_of(',');
    double fare = 0.0;
    if (lastComma != string::npos) {
        try {
            fare = stod(bookingDetails.substr(lastComma + 1));
        } catch (...) {
            fare = 0.0; // If no fare stored
        }
    }

    char confirm;
    cout << "\nYou selected: " << bookingDetails << "\n";
    cout << "Refund Policy: 80% refund if cancelled now.\n";
    if (fare > 0)
        cout << "Refund Amount: Rs." << (fare * 0.8) << "\n";
    else
        cout << "Refund Amount: Unable to calculate (fare missing)\n";
    cout << "Confirm cancellation? (Y/N): ";
    cin >> confirm;

    if (confirm == 'Y' || confirm == 'y') {
        ofstream bookingFileOut("bookings.csv");
        for (int i = 0; i < lines.size(); i++) {
            if (i != actualIndex) {
                bookingFileOut << lines[i] << "\n";
            }
        }
        bookingFileOut.close();

        cout << "Booking cancelled successfully!\n";
        if (fare > 0)
            cout << "Refund of Rs." << (fare * 0.8) << " will be processed to your account.\n";
    } else {
        cout << "Cancellation aborted.\n";
    }
}

// --------------------- Main ---------------------
int main() {
    cout << "======================================\n";
    cout << "      Welcome to RedBus Simulation    \n";
    cout << "======================================\n";

    // Country & language step
    currentCountry = selectCountry();
    cout << "Language: English (Default)\n";
    cout << "Get Started...\n";

    int userChoice;
    do {
        cout << "\nAre you a:\n1. New User\n2. Existing User\nChoice: ";
        cin >> userChoice;

        if (userChoice == 1) {
            signUp();
        } else if (userChoice == 2) {
            login();
        } else {
            cout << "Invalid choice! Try again.\n";
        }

        if (currentUser.empty()) {
            cout << "\nLogin not successful. Please try again.\n";
        }
    } while (currentUser.empty());

    // ✅ Only run main menu after successful login/sign-up
    displayMenu();
    return 0;
}
