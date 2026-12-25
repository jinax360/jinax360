#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <cstdlib>
using namespace std;

// Menu numbers start at 1, so position 0 is left empty.
const int VEHICLES = 11;
const int MAX_RENTALS = 100;

string vehicle[VEHICLES + 1] = {
    "", "Petrol Bike", "Petrol Three-Wheeler", "Petrol Car", "Petrol Van",
    "Diesel Car", "Diesel Van", "Diesel Bus", "Diesel Lorry",
    "EV Bike", "EV Three-Wheeler", "EV Car"
};

int rate[VEHICLES + 1] = {0, 40, 80, 100, 140, 110, 150, 250, 180, 35, 75, 120};
int stock[VEHICLES + 1];

const double SERVICE_RATE = 0.05;
const double TAX_RATE = 0.07;
const int LOAD_LIMIT = 1500;  // kg included in the base lorry rate
const int EXTRA_PER_KG = 10;

// One record keeps the details of one rental together.
struct Rental
{
    string customer;
    string status;
    int vehicleNumber;
    double kmRate;
    double extras;
    double advance;
    double startKm;
    double endKm;
};

Rental rentals[MAX_RENTALS + 1];
int rentalCount = 0;

// Print the same style of heading on every screen.
void title(string name)
{
    string border = "========================================";
    int spaces = (border.length() - name.length()) / 2;

    cout << "\n" << border << endl;
    cout << string(spaces, ' ') << name << endl;
    cout << border << endl;
}

// Repeat the question if the user enters an invalid number.
double readNumber(string question, double minimum, double maximum, bool whole)
{
    double value;
    string rest;

    while (true)
    {
        cout << question;
        if (cin >> value)
        {
            getline(cin, rest);
            bool valid = value >= minimum && value <= maximum;
            if (whole && value != floor(value))
                valid = false;

            if (valid && rest.find_first_not_of(" \t") == string::npos)
                return value;
        }
        else
        {
            if (cin.eof()) exit(0);
            cin.clear();
            getline(cin, rest);
        }
        cout << "Invalid input. Please try again.\n";
    }
}

int choice(string question, int maximum)
{
    return int(readNumber(question, 0, maximum, true));
}

void showVehicles()
{
    title("AVAILABLE VEHICLES");
    for (int i = 1; i <= VEHICLES; i++)
    {
        cout << i << ". " << vehicle[i] << " | Available: " << stock[i]
             << " | Rs. " << rate[i] << "/km\n";
    }
    cout << "Lorry surcharge above " << LOAD_LIMIT << " kg: Rs. "
         << EXTRA_PER_KG << " per extra kg per km.\n";
}

// The same price is used for the question and the calculation.
int addService(string name, int price, int maximum)
{
    cout << name << " (Rs. " << price << ") ";
    if (maximum == 1)
        return choice("1 for yes: ", 1) * price;
    return choice("Quantity: ", maximum) * price;
}

// Ask once for each suitable service. Zero means no.
double extraServices(int v)
{
    title("EXTRA SERVICES");
    double total = 0;
    bool bike = (v == 1 || v == 9);
    bool carOrVan = (v == 3 || v == 4 || v == 5 || v == 6 || v == 11);
    bool electric = (v >= 9);

    cout << "Enter 0 to skip a service.\n";
    if (bike)
    {
        total += addService("Helmets", 300, 100);
        total += addService("Raincoats", 250, 100);
    }
    if (carOrVan || v == 7 || v == 8)
    {
        total += addService("Driver", 3500, 1);
        total += addService("GPS", 500, 1);
    }
    if (carOrVan)
        total += addService("Baby seats", 1000, 100);

    if (electric)
    {
        total += addService("Charging pass", 1500, 1);
        total += addService("Charging adapter", 700, 1);
    }
    else
        total += addService("Fuel cans", 400, 100);

    return total;
}

// Round prices to two decimal places.
double roundToTwo(double amount)
{
    return floor(amount * 100 + 0.5) / 100;
}

void bookVehicle()
{
    if (rentalCount == MAX_RENTALS)
    {
        cout << "Rental list is full.\n";
        return;
    }

    showVehicles();
    int v = choice("Vehicle number (0 to go back): ", VEHICLES);
    if (v == 0) return;

    if (stock[v] == 0)
    {
        cout << "This vehicle is not available.\n";
        return;
    }

    title("NEW BOOKING");
    Rental booking;
    booking.startKm = 0;
    booking.endKm = 0;
    booking.vehicleNumber = v;
    booking.kmRate = rate[v];
    booking.status = "Booked";

    cout << "Customer name: ";
    if (!getline(cin >> ws, booking.customer)) return;

    if (v == 8)  // Diesel lorry
    {
        double weight = readNumber("Load in kg: ", 0, 100000, false);
        if (weight > LOAD_LIMIT)
            booking.kmRate += roundToTwo((weight - LOAD_LIMIT) * EXTRA_PER_KG);
    }

    booking.extras = extraServices(v);
    cout << "Rate per km: Rs. " << booking.kmRate << endl;
    cout << "Extra charges: Rs. " << booking.extras << endl;
    booking.advance = roundToTwo(readNumber("Advance paid (Rs.): ", 0, 100000000, false));

    if (choice("Confirm booking? (1 Yes / 0 No): ", 1) == 0) return;

    rentalCount++;
    rentals[rentalCount] = booking;
    stock[v]--;
    cout << "Booking confirmed. Rental ID: " << rentalCount << endl;
}

void showBill(Rental booking)
{
    title("RENTAL SUMMARY");
    double distance = roundToTwo(booking.endKm - booking.startKm);
    double base = roundToTwo(distance * booking.kmRate);
    double service = roundToTwo(base * SERVICE_RATE);
    double tax = roundToTwo(base * TAX_RATE);
    double discount = 0;

    if (distance > 200)
        discount = roundToTwo(base * 0.10);
    else if (distance > 100)
        discount = roundToTwo(base * 0.05);

    double total = base + service + tax + booking.extras - discount;
    double balance = roundToTwo(total - booking.advance);

    cout << "Customer        : " << booking.customer << endl;
    cout << "Vehicle         : " << vehicle[booking.vehicleNumber] << endl;
    cout << "Distance (km)   : " << distance << endl;
    cout << "Rate per km     : Rs. " << booking.kmRate << endl;
    cout << "Rental charge   : Rs. " << base << endl;
    cout << "Service charge  : Rs. " << service << endl;
    cout << "Tax             : Rs. " << tax << endl;
    cout << "Discount        : Rs. " << discount << endl;
    cout << "Extra services  : Rs. " << booking.extras << endl;
    cout << "Total bill      : Rs. " << total << endl;
    cout << "Advance paid    : Rs. " << booking.advance << endl;
    cout << "----------------------------------------\n";

    if (balance < 0)
        cout << "Refund          : Rs. " << -balance << endl;
    else
        cout << "Amount to pay   : Rs. " << balance << endl;
}

void manageRental(int option)
{
    title("RENTAL RECORDS");
    if (rentalCount == 0)
    {
        cout << "No rentals yet.\n";
        return;
    }

    for (int i = 1; i <= rentalCount; i++)
    {
        cout << i << ". " << rentals[i].customer << " | "
             << vehicle[rentals[i].vehicleNumber] << " | " << rentals[i].status << endl;
    }

    int id = choice("Rental ID (0 to go back): ", rentalCount);
    if (id == 0) return;

    int v = rentals[id].vehicleNumber;
    string status = rentals[id].status;

    if (option == 3 && status == "Booked")
    {
        title("VEHICLE HANDOVER");
        rentals[id].startKm = readNumber("Starting km: ", 0, 10000000, false);
        rentals[id].status = "Rented";
        cout << "Vehicle handed over.\n";
    }
    else if (option == 4 && status == "Rented")
    {
        title("VEHICLE RETURN");
        cout << "Starting km: " << rentals[id].startKm << endl;
        rentals[id].endKm = readNumber("Ending km: ", rentals[id].startKm, 10000000, false);
        rentals[id].status = "Returned";
        stock[v]++;
        showBill(rentals[id]);
    }
    else if (option == 5 && status == "Returned")
    {
        showBill(rentals[id]);
    }
    else if (option == 6 && status == "Booked")
    {
        title("CANCEL BOOKING");
        cout << "Refund advance: Rs. " << rentals[id].advance << endl;
        if (choice("Confirm cancellation? (1 Yes / 0 No): ", 1) == 1)
        {
            rentals[id].status = "Cancelled";
            stock[v]++;
            cout << "Booking cancelled.\n";
        }
    }
    else
        cout << "This action is not available for this rental.\n";
}

int main()
{
    cout << fixed << setprecision(2);
    title("VEHICLE RENTAL SYSTEM");
    cout << "Enter the starting number of each vehicle.\n";
    for (int i = 1; i <= VEHICLES; i++)
        stock[i] = choice(vehicle[i] + ": ", 100000);

    while (true)
    {
        title("VEHICLE RENTAL SYSTEM");
        cout << "1. View available vehicles\n";
        cout << "2. Book a vehicle\n";
        cout << "3. Hand over a vehicle\n";
        cout << "4. Return a vehicle and calculate bill\n";
        cout << "5. View a previous bill\n";
        cout << "6. Cancel a booking\n";
        cout << "0. Exit\n";

        int option = choice("Enter your choice: ", 6);
        if (option == 0) break;
        if (option == 1) showVehicles();
        else if (option == 2) bookVehicle();
        else manageRental(option);
    }

    cout << "Thank you for using the system!\n";
    return 0;
}
