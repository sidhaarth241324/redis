#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
#include <limits>
#include <map>
#include <set>
using namespace std;

// --------------------- Forward Declarations ---------------------
void signUp();
void login();
void displayMenu();
void bookTicket();
void viewBooking();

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
    // Country -> City -> Pickup points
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
        "Hyderabad->Chennai"  // a few samples—add more as needed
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
    // quick numeric checks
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
    return upi.find('@') != string::npos && upi.find('@') > 0 && upi.find('@') < upi.size() - 1;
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
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name, dob, gender, state, storedPhone, email;
        getline(ss, name, ',');
        getline(ss, dob, ',');
        getline(ss, gender, ',');
        getline(ss, state, ',');
        getline(ss, storedPhone, ',');
        getline(ss, email, ',');

        if (storedPhone == phone) {
            currentUser = name; // Store current user name
            return true;
        }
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

    ofstream userFile("users.csv", ios::app);
    if (userFile.tellp() == 0) userFile << "Name,DOB,Gender,State,Phone,Email\n";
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
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bookTicket(); break;
            case 2: viewBooking(); break;
            case 3: cout << "Thank you for using RedBus!\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 3);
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

    // Select source & destination from allowed list (prevents invalid city names)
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

    // ✅ Show timings based on operator
    cout << "\n--- Select Bus Timing ---\n";
    if (operatorChoice == 1) {
        cout << "1. 06:00 AM\n2. 09:00 AM\n3. 11:30 PM\n";
    } else if (operatorChoice == 2) {
        cout << "1. 07:00 AM\n2. 01:00 PM\n3. 10:00 PM\n";
    } else if (operatorChoice == 3) {
        cout << "1. 08:30 AM\n2. 03:00 PM\n3. 09:00 PM\n";
    } else {
        cout << "Invalid operator!\n";
        return;
    }

    int timingChoice;
    cout << "Enter choice (1-3): ";
    cin >> timingChoice;

    string timing;
    if (operatorChoice == 1) {
        if (timingChoice == 1) timing = "06:00 AM";
        else if (timingChoice == 2) timing = "09:00 AM";
        else if (timingChoice == 3) timing = "11:30 PM";
    } else if (operatorChoice == 2) {
        if (timingChoice == 1) timing = "07:00 AM";
        else if (timingChoice == 2) timing = "01:00 PM";
        else if (timingChoice == 3) timing = "10:00 PM";
    } else if (operatorChoice == 3) {
        if (timingChoice == 1) timing = "08:30 AM";
        else if (timingChoice == 2) timing = "03:00 PM";
        else if (timingChoice == 3) timing = "09:00 PM";
    }

    cout << "\nSelected Operator: ";
    if (operatorChoice == 1) cout << "Red Travels";
    else if (operatorChoice == 2) cout << "Blue Travels";
    else cout << "Green Travels";

    cout << "\nSelected Timing: " << timing;


    // Seats (simple list)
    vector<string> seats = {"1", "2", "3", "4", "5"};
    string seat = chooseFromList(seats, "--- Select Seat ---");

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string passengerName;
    cout << "Enter Passenger Name: ";
    getline(cin, passengerName);

    double fare = 500.00; // demo fare
    cout << "\nFare: Rs." << fixed << setprecision(2) << fare << "\n";

    if (processPayment(fare)) {
        cout << "\nBooking Confirmed!\n"
             << "Country: " << currentCountry
             << " | Route: " << source << " -> " << destination
             << " | Pickup: " << pickupPoint
             << " | Bus: " << ((operatorChoice == 1) ? "Red Travels" : (operatorChoice == 2) ? "Blue Travels" : "Green Travels")
             << " | Timing: " << timing
             << " | Seat: " << seat
             << " | DOJ: " << date;
        if (returnChoice == "yes") cout << " | Return: " << returnDate;
        cout << "\n";

        ofstream bookingFile("bookings.csv", ios::app);
        if (bookingFile.tellp() == 0)
            bookingFile << "Country,Source,Destination,PickupPoint,Bus,Seat,Fare,DOJ,ReturnDate\n";
        string busOperator = (operatorChoice == 1) ? "Red Travels" : (operatorChoice == 2) ? "Blue Travels" : "Green Travels";
        bookingFile << currentCountry << "," << source << "," << destination << ","
                    << pickupPoint << "," << busOperator << "," << seat << ","
                    << fare << "," << date << ",";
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
    while (getline(file, line)) {
        cout << line << "\n";
    }
    file.close();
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
    cout << "\n===== Main Menu =====\n";
    int choice;
    do {
        cout << "1. Book Ticket\n2. View Booking\n3. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Booking ticket...\n";
                bookTicket();
                break;
            case 2:
                cout << "Viewing booking...\n";
                viewBooking();
                break;
            case 3:
                cout << "Exiting...\n";
                
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;


    displayMenu();
    return 0;
}
