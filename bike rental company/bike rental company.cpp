/*
Name: [Upeksha Sathsarani]
Student ID: [3001127]
*/

#include <iostream>   // for input (cin) and output (cout)
#include <vector>     // for dynamic arrays (vector)
#include <limits>     // for input validation

using namespace std;  // to avoid writing std::

//  STRUCT 
// Structure to store booking details
struct Booking
{
    vector<string> bikes;        // list of selected bikes
    string duration;             // rental duration
    vector<string> accessories;  // list of accessories
    double total;                // total cost
};

//  FUNCTION PROTOTYPES 
int getInt(string msg, int min, int max);
double getDouble(string msg);
void forceInitialCredits(double& credits);
void addCredits(double& credits);
void newBooking(double& credits, vector<Booking>& history);
void selectBikes(vector<string>& bikes, double& total);
void selectDuration(string& duration, double& total);
void selectAccessories(vector<string>& accessories, double& total);
bool checkout(double& credits, double total);
void showBookings(const vector<Booking>& history);

//  MAIN FUNCTION 
int main()
{
    double credits = 0.0;            // stores user credits (money)
    vector<Booking> history;         // stores all bookings
    int choice;                      // menu choice

    cout << "====== PEDALPAL BIKE RENTAL ======" << endl; // cout prints output, endl = new line

    // Force user to enter credits at start
    forceInitialCredits(credits);

    // do-while loop → runs at least once
    do
    {
        cout << "\n====== MAIN MENU ======" << endl;
        cout << "1. Add Credits (Current: " << credits << ")" << endl;
        cout << "2. New Booking" << endl;
        cout << "3. View Recent Bookings" << endl;
        cout << "0. Exit" << endl;

        choice = getInt("Enter choice: ", 0, 3); // take validated input

        // switch used instead of multiple if-else
        switch (choice)
        {
        case 1:
            addCredits(credits);
            break;

        case 2:
            if (credits <= 0)
            {
                cout << " You must have credits before booking!" << endl;
            }
            else
            {
                newBooking(credits, history);
            }
            break;

        case 3:
            showBookings(history);
            break;

        case 0:
            cout << "Thank you for choosing us, Goodbye!" << endl;
            break;
        }

    } while (choice != 0); // loop until user exits

    return 0; // program ends successfully
}

// INPUT VALIDATION 

// function to get valid integer input
int getInt(string msg, int min, int max)
{
    int value;

    while (true)
    {
        cout << msg;   // display message
        cin >> value;  // take input

        // check if input is invalid
        if (cin.fail() || value < min || value > max)
        {
            cin.clear(); // clear error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove wrong input
            cout << "Invalid input. Try again." << endl;
        }
        else return value;
    }
}

// function to get valid double input
double getDouble(string msg)
{
    double value;

    while (true)
    {
        cout << msg;
        cin >> value;

        if (cin.fail() || value <= 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter a positive number." << endl;
        }
        else return value;
    }
}

//  CREDIT FUNCTIONS 

// forces user to enter starting credits
void forceInitialCredits(double& credits)
{
    while (credits <= 0)
    {
        cout << "\nYou must add credits to continue." << endl;
        credits += getDouble("Enter starting credits: ");
    }
}

// add more credits
void addCredits(double& credits)
{
    credits += getDouble("Enter credits to add: ");
    cout << "Current Balance: " << credits << endl;
}

//  BOOKING 

void newBooking(double& credits, vector<Booking>& history)
{
    Booking booking;        // create booking object
    booking.total = 0;      // initialize total

    selectBikes(booking.bikes, booking.total);
    selectDuration(booking.duration, booking.total);
    selectAccessories(booking.accessories, booking.total);

    // save only if payment successful
    if (checkout(credits, booking.total))
    {
        history.push_back(booking); // store booking in vector
    }
}

// select bikes
void selectBikes(vector<string>& bikes, double& total)
{
    char more = 'Y';

    while (more == 'Y' || more == 'y')
    {
        cout << "\n1. Standard (5)\n2. Mountain (8.5)\n3. Electric (12)" << endl;

        int c = getInt("Select bike: ", 1, 3);

        if (c == 1) { bikes.push_back("Standard"); total += 5; }
        if (c == 2) { bikes.push_back("Mountain"); total += 8.5; }
        if (c == 3) { bikes.push_back("Electric"); total += 12; }

        cout << "Add another bike? (Y/N): ";
        cin >> more;
    }
}

// select duration
void selectDuration(string& duration, double& total)
{
    cout << "\n1. 1 Hour (2)\n2. Half Day (6)\n3. Full Day (10)\n4. Weekend (18)" << endl;

    int c = getInt("Select duration: ", 1, 4);

    if (c == 1) { duration = "1 Hour"; total += 2; }
    if (c == 2) { duration = "Half Day"; total += 6; }
    if (c == 3) { duration = "Full Day"; total += 10; }
    if (c == 4) { duration = "Weekend"; total += 18; }
}

// select accessories
void selectAccessories(vector<string>& accessories, double& total)
{
    char more;

    cout << "Add accessories? (Y/N): ";
    cin >> more;

    while (more == 'Y' || more == 'y')
    {
        cout << "\n1. Helmet (1.5)\n2. Lock (1)\n3. Camera Mount (2)" << endl;
        cout << "4. Child Seat (3.5)\n5. Repair Kit (4)\n6. GoPro (10)" << endl;

        int c = getInt("Select accessory: ", 1, 6);

        switch (c)
        {
        case 1: accessories.push_back("Helmet"); total += 1.5; break;
        case 2: accessories.push_back("Lock"); total += 1; break;
        case 3: accessories.push_back("Camera Mount"); total += 2; break;
        case 4: accessories.push_back("Child Seat"); total += 3.5; break;
        case 5: accessories.push_back("Repair Kit"); total += 4; break;
        case 6: accessories.push_back("GoPro"); total += 10; break;
        }

        cout << "Add more? (Y/N): ";
        cin >> more;
    }
}

// checkout system
bool checkout(double& credits, double total)
{
    cout << "\nTotal Cost: " << total << endl;
    cout << "Available Credits: " << credits << endl;

    while (credits < total)
    {
        cout << "Not enough credits!" << endl;

        char c;
        cout << "Add more credits? (Y/N): ";
        cin >> c;

        if (c == 'Y' || c == 'y')
        {
            addCredits(credits);
        }
        else
        {
            cout << "Booking cancelled." << endl;
            return false;
        }
    }

    credits -= total; // deduct amount
    cout << "Booking successful!" << endl;
    cout << "Remaining Credits: " << credits << endl;

    return true;
}

// SHOW BOOKINGS 

void showBookings(const vector<Booking>& history)
{
    if (history.empty())
    {
        cout << "No bookings available." << endl;
        return;
    }

    cout << "\n====== RECENT BOOKINGS ======" << endl;

    for (size_t i = 0; i < history.size(); i++)
    {
        cout << "\nBooking " << i + 1 << endl;

        cout << "Bikes: ";
        for (auto b : history[i].bikes)
            cout << b << " ";

        cout << "\nDuration: " << history[i].duration;

        cout << "\nAccessories: ";
        for (auto a : history[i].accessories)
            cout << a << " ";

        cout << "\nTotal: " << history[i].total << endl;
    }
}