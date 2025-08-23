#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
#include <limits>
using namespace std;

// Function declarations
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

// Global variable
string currentUser = "";

// Main function
int main() {
    cout << "======================================" << endl;
    cout << "      Welcome to RedBus Simulation    " << endl;
    cout << "======================================" << endl;

    cout << "\nSelect Country: India (Default)\n";
    cout << "Select Language: English (Default)\n";
    cout << "\nGet Started...\n";

    int userChoice;
    cout << "\nAre you a:\n1. New User\n2. Existing User\nChoice: ";
    cin >> userChoice;

    if(userChoice == 1) {
        signUp();
    } else if(userChoice == 2) {
        login();
    } else {
        cout << "Invalid choice! Exiting...\n";
        return 0;
    }

    displayMenu();
    return 0;
}

// Validate phone number (10 digits)
bool validatePhone(const string &phone) {
    if(phone.length() != 10) return false;
    for(char c : phone) {
        if(!isdigit(c)) return false;
    }
    return true;
}

// Validate email (basic check for '@' and '.')
bool validateEmail(const string &email) {
    if(email.empty()) return true; // Optional email
    size_t atPos = email.find('@');
    size_t dotPos = email.find('.');
    return (atPos != string::npos && dotPos != string::npos && atPos < dotPos);
}

// Validate date (basic dd-mm-yyyy check)
bool validateDate(const string &date) {
    if(date.length() != 10 || date[2] != '-' || date[5] != '-') return false;
    string dd = date.substr(0, 2);
    string mm = date.substr(3, 2);
    string yyyy = date.substr(6, 4);
    int day = stoi(dd);
    int month = stoi(mm);
    int year = stoi(yyyy);
    if(month < 1 || month > 12) return false;
    if(day < 1 || day > 31) return false;
    if(year < 1900 || year > 2100) return false;
    return true;
}

// Validate UPI ID
bool validateUPI(const string &upi) {
    return upi.find('@') != string::npos;
}

// Validate Card Number and CVV
bool validateCard(const string &card, const string &cvv) {
    if(card.length() != 16 || cvv.length() != 3) return false;
    for(char c : card) if(!isdigit(c)) return false;
    for(char c : cvv) if(!isdigit(c)) return false;
    return true;
}

// Simulate Payment
bool processPayment(double amount) {
    int mode;
    cout << "\nSelect Payment Method:\n";
    cout << "1. UPI\n2. Credit Card\n3. Debit Card\n4. Net Banking\nChoice: ";
    cin >> mode;

    if(mode == 1) {
        string upi;
        cin.ignore();
        do {
            cout << "Enter UPI ID: ";
            getline(cin, upi);
            if(!validateUPI(upi)) cout << "Invalid UPI ID! Try again.\n";
        } while(!validateUPI(upi));
    }
    else if(mode == 2 || mode == 3) {
        string card, cvv;
        cin.ignore();
        do {
            cout << "Enter Card Number (16 digits): ";
            getline(cin, card);
            cout << "Enter CVV (3 digits): ";
            getline(cin, cvv);
            if(!validateCard(card, cvv)) cout << "Invalid card details! Try again.\n";
        } while(!validateCard(card, cvv));
    }
    else if(mode == 4) {
        cout << "Redirecting to Net Banking... (Simulated)\n";
    }
    else {
        cout << "Invalid payment option!\n";
        return false;
    }

    cout << "\nOTP Sent: 1234 (Simulated)\nEnter OTP: ";
    string otp;
    cin >> otp;
    if(otp == "1234") {
        cout << "Payment of Rs." << amount << " Successful!\n";
        return true;
    } else {
        cout << "Payment Failed! Invalid OTP.\n";
        return false;
    }
}

// Sign Up
void signUp() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string name, dob, gender, state, phone, email;

    cout << "\n--- New User Registration ---\n";
    cout << "Enter Name: ";
    getline(cin, name);

    do {
        cout << "Enter DOB (dd-mm-yyyy): ";
        cin >> dob;
        if(!validateDate(dob)) cout << "Invalid Date! Try again.\n";
    } while(!validateDate(dob));

    cout << "Enter Gender (Male/Female/Other): ";
    cin >> gender;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter State: ";
    getline(cin, state);

    do {
        cout << "Enter Phone Number (10 digits): ";
        cin >> phone;
        if(!validatePhone(phone)) cout << "Invalid phone number! Try again.\n";
    } while(!validatePhone(phone));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    do {
        cout << "Enter Email (optional): ";
        getline(cin, email);
        if(!validateEmail(email)) cout << "Invalid email! Try again.\n";
    } while(!validateEmail(email));

    cout << "\nOTP Generated: 1234 (Simulated)\nOTP Verified!\n";
    cout << "Account Created Successfully!\n";

    ofstream userFile("users.csv", ios::app);
    userFile << name << "," << dob << "," << gender << "," << state << "," << phone << "," << email << "\n";
    userFile.close();

    currentUser = name;
}

// Login
void login() {
    string phone;
    cout << "\n--- Existing User Login ---\n";
    do {
        cout << "Enter Phone Number: ";
        cin >> phone;
        if(!validatePhone(phone)) cout << "Invalid phone number! Try again.\n";
    } while(!validatePhone(phone));

    cout << "OTP Generated: 1234 (Simulated)\nOTP Verified!\n";
    currentUser = "User";
    cout << "Login Successful!\n";
}

// Menu
void displayMenu() {
    int choice;
    do {
        cout << "\n===== Main Menu =====\n";
        cout << "1. Book Ticket\n";
        cout << "2. View Booking\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: bookTicket(); break;
            case 2: viewBooking(); break;
            case 3: cout << "Thank you for using RedBus!\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 3);
}

// Book Ticket
void bookTicket() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string source, destination, date, returnDate, bus, seat, passengerName;
    double fare = 500.00;

    cout << "\n--- Book Ticket ---\n";
    cout << "Enter Source: ";
    getline(cin, source);
    cout << "Enter Destination: ";
    getline(cin, destination);

    if(source == destination) {
        cout << "Source and destination cannot be the same!\n";
        return;
    }

    do {
        cout << "Enter Date of Journey (dd-mm-yyyy): ";
        cin >> date;
        if(!validateDate(date)) cout << "Invalid date! Try again.\n";
    } while(!validateDate(date));

    string returnChoice;
    cout << "Do you want Return Journey? (yes/no): ";
    cin >> returnChoice;
    if(returnChoice == "yes") {
        do {
            cout << "Enter Return Date (dd-mm-yyyy): ";
            cin >> returnDate;
            if(!validateDate(returnDate)) cout << "Invalid date! Try again.\n";
        } while(!validateDate(returnDate));
    }

    cout << "\nAvailable Buses:\n1. Red Travels\n2. Blue Travels\n3. Green Travels\nChoose: ";
    int busChoice;
    cin >> busChoice;

    if(busChoice == 1) bus = "Red Travels";
    else if(busChoice == 2) bus = "Blue Travels";
    else if(busChoice == 3) bus = "Green Travels";
    else {
        cout << "Invalid bus choice!\n";
        return;
    }

    cout << "Available Seats: 1, 2, 3, 4, 5\nSelect Seat: ";
    cin >> seat;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Passenger Name: ";
    getline(cin, passengerName);

    cout << "\nFare: Rs." << fixed << setprecision(2) << fare << "\n";

    if(processPayment(fare)) {
        cout << "\nBooking Confirmed! Seat: " << seat << ", Bus: " << bus << "\n";

        ofstream bookingFile("bookings.csv", ios::app);
        bookingFile << source << "," << destination << "," << bus << "," << seat << "," << fare << "," << date;
        if(returnChoice == "yes") bookingFile << "," << returnDate;
        bookingFile << "\n";
        bookingFile.close();
    } else {
        cout << "Booking Failed due to Payment Error!\n";
    }
}

// View Booking
void viewBooking() {
    ifstream file("bookings.csv");
    if(!file) {
        cout << "No bookings found!\n";
        return;
    }

    string line;
    cout << "\n--- Your Bookings ---\n";
    while(getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}
