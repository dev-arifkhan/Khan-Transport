// ============================================================
//  Receipt.cpp
//  Khan Transport Receipt Management System
//  Implementation of the Receipt class.
// ============================================================

#include "../include/Receipt.h"
#include <sstream>
#include <vector>

// ============================================================
//  Helper: split a string by a delimiter
// ============================================================
static std::vector<std::string> splitCSV(const std::string& line, char delim = ',') {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream stream(line);
    while (std::getline(stream, token, delim)) {
        tokens.push_back(token);
    }
    return tokens;
}

// ============================================================
//  Constructors
// ============================================================

Receipt::Receipt()
    : receiptNo(""), date(""), transporterName(""),
      advance(0.0), rent(0.0), dieselCost(0.0), driverCost(0.0)
{}

Receipt::Receipt(const std::string& receiptNo,
                 const std::string& date,
                 const std::string& transporterName,
                 double advance,
                 double rent,
                 double dieselCost,
                 double driverCost)
    : receiptNo(receiptNo),
      date(date),
      transporterName(transporterName),
      advance(advance),
      rent(rent),
      dieselCost(dieselCost),
      driverCost(driverCost)
{}

// ============================================================
//  Getters
// ============================================================
std::string Receipt::getReceiptNo()       const { return receiptNo; }
std::string Receipt::getDate()            const { return date; }
std::string Receipt::getTransporterName() const { return transporterName; }
double      Receipt::getAdvance()         const { return advance; }
double      Receipt::getRent()            const { return rent; }
double      Receipt::getDieselCost()      const { return dieselCost; }
double      Receipt::getDriverCost()      const { return driverCost; }

// ============================================================
//  Setters
// ============================================================
void Receipt::setReceiptNo(const std::string& no)   { receiptNo = no; }
void Receipt::setDate(const std::string& d)          { date = d; }
void Receipt::setTransporterName(const std::string& n) { transporterName = n; }
void Receipt::setAdvance(double a)                   { advance = a; }
void Receipt::setRent(double r)                      { rent = r; }
void Receipt::setDieselCost(double d)                { dieselCost = d; }
void Receipt::setDriverCost(double d)                { driverCost = d; }

// ============================================================
//  Business Logic
// ============================================================

double Receipt::calculateProfit() const {
    // Net Profit = Rent - Diesel Cost - Driver Cost
    return rent - dieselCost - driverCost;
}

double Receipt::calculateExpenses() const {
    return dieselCost + driverCost;
}

double Receipt::calculateBalance() const {
    // Balance still owed by client after advance
    return rent - advance;
}

// ============================================================
//  Display — formatted receipt card
// ============================================================
void Receipt::display() const {
    const int W = 45; // total line width

    std::string line(W, '=');
    std::string divider(W, '-');

    std::cout << "\n" << line << "\n";
    std::cout << std::setw((W + 20) / 2) << "KHAN TRANSPORT" << "\n";
    std::cout << divider << "\n";

    std::cout << std::left
              << "  Receipt No : " << std::setw(12) << receiptNo
              << "Date : " << date << "\n";

    std::cout << "  Transporter: " << transporterName << "\n";
    std::cout << divider << "\n";

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "  Advance    : Rs. " << std::setw(10) << advance
              << "Rent   : Rs. " << rent << "\n";
    std::cout << "  Diesel     : Rs. " << std::setw(10) << dieselCost
              << "Driver : Rs. " << driverCost << "\n";
    std::cout << divider << "\n";

    double profit = calculateProfit();
    std::cout << "  Balance Due: Rs. " << std::setw(10) << calculateBalance() << "\n";
    std::cout << "  Expenses   : Rs. " << std::setw(10) << calculateExpenses() << "\n";

    // Colour-code profit in terminal (green = profit, red = loss)
    if (profit >= 0) {
        std::cout << "  Net Profit : Rs. " << profit << " ✔\n";
    } else {
        std::cout << "  Net Loss   : Rs. " << -profit << " ✘\n";
    }

    std::cout << line << "\n";
}

// ============================================================
//  CSV Serialisation
// ============================================================

std::string Receipt::toCSV() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << receiptNo       << ","
        << date            << ","
        << transporterName << ","
        << advance         << ","
        << rent            << ","
        << dieselCost      << ","
        << driverCost;
    return oss.str();
}

bool Receipt::fromCSV(const std::string& csvLine) {
    // Skip blank lines and the header row
    if (csvLine.empty() || csvLine.find("ReceiptNo") != std::string::npos)
        return false;

    std::vector<std::string> fields = splitCSV(csvLine, ',');
    if (fields.size() < 7) return false; // malformed row

    try {
        receiptNo       = fields[0];
        date            = fields[1];
        transporterName = fields[2];
        advance         = std::stod(fields[3]);
        rent            = std::stod(fields[4]);
        dieselCost      = std::stod(fields[5]);
        driverCost      = std::stod(fields[6]);
    } catch (...) {
        return false; // conversion error — skip the row
    }

    return true;
}
