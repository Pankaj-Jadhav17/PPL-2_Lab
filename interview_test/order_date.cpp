#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// Convert date string into date structure
tm convertDate(string date) {
    tm result = {};

    int day, month, year;
    char separator;

    stringstream ss(date);
    ss >> day >> separator >> month >> separator >> year;

    result.tm_mday = day;
    result.tm_mon = month - 1;
    result.tm_year = year - 1900;
    result.tm_hour = 12;

    mktime(&result);

    return result;
}

// Convert date structure into string
string dateToString(tm date) {
    stringstream ss;

    ss << setfill('0')
       << setw(2) << date.tm_mday << "-"
       << setw(2) << date.tm_mon + 1 << "-"
       << date.tm_year + 1900;

    return ss.str();
}

// Check whether the date is Saturday or Sunday
bool isWeekend(tm date) {
    return date.tm_wday == 0 || date.tm_wday == 6;
}

// Check whether the date is a national holiday
bool isNationalHoliday(tm date, vector<string> holidays) {
    string currentDate = dateToString(date);

    return find(holidays.begin(), holidays.end(),
                currentDate) != holidays.end();
}

// Calculate expected delivery date
void calculateDeliveryDate(
    string orderDate,
    int workingDays,
    vector<string> holidays
) {
    tm currentDate = convertDate(orderDate);

    int count = 0;

    cout << "\nOrder Date: " << orderDate << endl;
    cout << "Delivery Duration: "
         << workingDays << " Working Days\n";

    cout << "\nDelivery Calculation:\n";

    // Start counting from the next day
    while (count < workingDays) {

        // Move to the next calendar day
        currentDate.tm_mday++;

        mktime(&currentDate);

        string date = dateToString(currentDate);

        // Check weekend
        if (isWeekend(currentDate)) {
            cout << date << " - Weekend (Skipped)\n";
        }

        // Check national holiday
        else if (isNationalHoliday(currentDate, holidays)) {
            cout << date << " - National Holiday (Skipped)\n";
        }

        // Valid working day
        else {
            count++;

            cout << date << " - Working Day "
                 << count << endl;
        }
    }

    cout << "\n================================\n";
    cout << "Expected Delivery Date: "
         << dateToString(currentDate) << endl;
    cout << "================================\n";
}

int main() {

    string orderDate;
    int workingDays;
    int totalHolidays;

    vector<string> holidays;

    cout << "====================================\n";
    cout << " E-COMMERCE DELIVERY DATE CALCULATOR\n";
    cout << "====================================\n";

    cout << "\nEnter Order Date (DD-MM-YYYY): ";
    cin >> orderDate;

    cout << "Enter Delivery Working Days: ";
    cin >> workingDays;

    cout << "Enter Number of National Holidays: ";
    cin >> totalHolidays;

    cout << "\nEnter National Holiday Dates:\n";

    for (int i = 0; i < totalHolidays; i++) {
        string holiday;

        cout << "Holiday " << i + 1 << ": ";
        cin >> holiday;

        holidays.push_back(holiday);
    }

    calculateDeliveryDate(
        orderDate,
        workingDays,
        holidays
    );

    return 0;
}