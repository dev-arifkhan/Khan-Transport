// ============================================================
//  ReceiptManager.cpp
//  Khan Transport Receipt Management System
//  Implementation of the ReceiptManager class.
// ============================================================

#include "../include/ReceiptManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <map>
#include <limits>
#include <ctime>

// ============================================================
//  Utility: trim whitespace from both ends of a string
// ============================================================
static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of(" \t\r\n");
    return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
}

// ============================================================
//  Utility: read a double with validation
// ============================================================
static double readDouble(const std::string& prompt, double minVal = 0.0) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Please enter a number >= " << minVal << "\n";
    }
}

// ============================================================
//  Utility: read a non-empty string
// ============================================================
static std::string readString(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        s = trim(s);
        if (!s.empty()) return s;
        std::cout << "  [!] Input cannot be empty. Try again.\n";
    }
}

// ============================================================
//  Utility: create directories in path if they don't exist
//  (portable approach using fstream touch trick)
// ============================================================

// ============================================================
//  Constructor
// ============================================================
ReceiptManager::ReceiptManager(const std::string& csv, const std::string& backup)
    : csvPath(csv), backupPath(backup)
{
    // Attempt to load existing receipts on startup
    loadFromCSV();
}

// ============================================================
//  Private: check existence
// ============================================================
bool ReceiptManager::receiptExists(const std::string& no) const {
    return findIndex(no) != -1;
}

int ReceiptManager::findIndex(const std::string& no) const {
    for (int i = 0; i < static_cast<int>(receipts.size()); ++i) {
        if (receipts[i].getReceiptNo() == no) return i;
    }
    return -1;
}

// ============================================================
//  Private: auto-generate next receipt number
// ============================================================
std::string ReceiptManager::generateReceiptNo() const {
    int next = static_cast<int>(receipts.size()) + 1;
    std::ostringstream oss;
    oss << "R" << std::setw(3) << std::setfill('0') << next;
    return oss.str();
}

// ============================================================
//  Private: table helpers
// ============================================================
void ReceiptManager::printTableHeader() const {
    std::cout << "\n";
    std::cout << std::left
              << std::setw(7)  << "#"
              << std::setw(8)  << "Rec No"
              << std::setw(13) << "Date"
              << std::setw(22) << "Transporter"
              << std::setw(10) << "Advance"
              << std::setw(10) << "Rent"
              << std::setw(10) << "Diesel"
              << std::setw(10) << "Driver"
              << std::setw(12) << "Net Profit"
              << "\n";
    std::cout << std::string(102, '-') << "\n";
}

void ReceiptManager::printTableRow(const Receipt& r, int index) const {
    std::cout << std::fixed << std::setprecision(0);
    std::cout << std::left
              << std::setw(7)  << index
              << std::setw(8)  << r.getReceiptNo()
              << std::setw(13) << r.getDate()
              << std::setw(22) << r.getTransporterName()
              << std::setw(10) << r.getAdvance()
              << std::setw(10) << r.getRent()
              << std::setw(10) << r.getDieselCost()
              << std::setw(10) << r.getDriverCost()
              << std::setw(12) << r.calculateProfit()
              << "\n";
}

// ============================================================
//  Add Receipt
// ============================================================
void ReceiptManager::addReceipt() {
    std::cout << "\n  ---- Add New Receipt ----\n";

    // Suggest next receipt number but allow override
    std::string suggestedNo = generateReceiptNo();
    std::cout << "  Suggested Receipt No: " << suggestedNo << "\n";
    std::cout << "  Press ENTER to accept or type a custom number: ";
    std::string no;
    std::getline(std::cin, no);
    no = trim(no);
    if (no.empty()) no = suggestedNo;

    if (receiptExists(no)) {
        std::cout << "  [!] Receipt " << no << " already exists.\n";
        return;
    }

    std::string date            = readString("  Date (DD-MM-YYYY)      : ");
    std::string transporterName = readString("  Transporter Name       : ");
    double      advance         = readDouble("  Advance Amount (Rs.)   : ");
    double      rent            = readDouble("  Rent Amount (Rs.)      : ");
    double      diesel          = readDouble("  Diesel Cost (Rs.)      : ");
    double      driver          = readDouble("  Driver Cost (Rs.)      : ");

    Receipt r(no, date, transporterName, advance, rent, diesel, driver);
    receipts.push_back(r);

    std::cout << "\n  ✔ Receipt " << no << " added successfully!\n";
    r.display();

    // Auto-save after every addition
    if (saveToCSV()) {
        std::cout << "  ✔ Saved to " << csvPath << "\n";
    }
}

// ============================================================
//  Display All Receipts (card format)
// ============================================================
void ReceiptManager::displayAllReceipts() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts found.\n";
        return;
    }

    std::cout << "\n  Showing " << receipts.size() << " receipt(s):\n";
    for (const auto& r : receipts) {
        r.display();
    }
}

// ============================================================
//  Display All Receipts (compact table format)
// ============================================================
void ReceiptManager::displayReceiptsTable() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts found.\n";
        return;
    }

    std::cout << "\n  ===== ALL RECEIPTS — KHAN TRANSPORT =====\n";
    printTableHeader();

    int idx = 1;
    for (const auto& r : receipts) {
        printTableRow(r, idx++);
    }

    std::cout << std::string(102, '=') << "\n";
    std::cout << "  Total Records: " << receipts.size() << "\n";
}

// ============================================================
//  Search Receipt
// ============================================================
void ReceiptManager::searchReceipt() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts to search.\n";
        return;
    }

    std::cout << "\n  Enter Receipt Number to search (e.g. R001): ";
    std::string no;
    std::getline(std::cin, no);
    no = trim(no);

    int idx = findIndex(no);
    if (idx == -1) {
        std::cout << "  [!] Receipt " << no << " not found.\n";
    } else {
        receipts[idx].display();
    }
}

// ============================================================
//  Edit Receipt
// ============================================================
void ReceiptManager::editReceipt() {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts to edit.\n";
        return;
    }

    std::cout << "\n  Enter Receipt Number to edit: ";
    std::string no;
    std::getline(std::cin, no);
    no = trim(no);

    int idx = findIndex(no);
    if (idx == -1) {
        std::cout << "  [!] Receipt " << no << " not found.\n";
        return;
    }

    Receipt& r = receipts[idx];
    std::cout << "\n  Current values for " << no << " — press ENTER to keep, or type new value:\n";

    // Helper lambda: if user presses Enter, return old value
    auto updateStr = [](const std::string& prompt, const std::string& oldVal) -> std::string {
        std::cout << prompt << " [" << oldVal << "]: ";
        std::string s;
        std::getline(std::cin, s);
        s = trim(s);
        return s.empty() ? oldVal : s;
    };

    auto updateDbl = [](const std::string& prompt, double oldVal) -> double {
        std::cout << prompt << " [" << std::fixed << std::setprecision(0) << oldVal << "]: ";
        std::string s;
        std::getline(std::cin, s);
        s = trim(s);
        if (s.empty()) return oldVal;
        try { return std::stod(s); } catch (...) { return oldVal; }
    };

    r.setDate(updateStr            ("  Date (DD-MM-YYYY)", r.getDate()));
    r.setTransporterName(updateStr ("  Transporter Name ", r.getTransporterName()));
    r.setAdvance(updateDbl         ("  Advance Amount   ", r.getAdvance()));
    r.setRent(updateDbl            ("  Rent Amount      ", r.getRent()));
    r.setDieselCost(updateDbl      ("  Diesel Cost      ", r.getDieselCost()));
    r.setDriverCost(updateDbl      ("  Driver Cost      ", r.getDriverCost()));

    std::cout << "\n  ✔ Receipt " << no << " updated.\n";
    r.display();

    if (saveToCSV()) {
        std::cout << "  ✔ Changes saved to " << csvPath << "\n";
    }
}

// ============================================================
//  Delete Receipt
// ============================================================
void ReceiptManager::deleteReceipt() {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts to delete.\n";
        return;
    }

    std::cout << "\n  Enter Receipt Number to delete: ";
    std::string no;
    std::getline(std::cin, no);
    no = trim(no);

    int idx = findIndex(no);
    if (idx == -1) {
        std::cout << "  [!] Receipt " << no << " not found.\n";
        return;
    }

    // Show the receipt and confirm
    receipts[idx].display();
    std::cout << "  Are you sure you want to delete " << no << "? (y/N): ";
    char confirm;
    std::cin >> confirm;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (confirm == 'y' || confirm == 'Y') {
        receipts.erase(receipts.begin() + idx);
        std::cout << "  ✔ Receipt " << no << " deleted.\n";

        if (saveToCSV()) {
            std::cout << "  ✔ File updated.\n";
        }
    } else {
        std::cout << "  [i] Delete cancelled.\n";
    }
}

// ============================================================
//  Save to CSV
// ============================================================
bool ReceiptManager::saveToCSV() const {
    std::ofstream file(csvPath);
    if (!file.is_open()) {
        std::cout << "  [!] Cannot open " << csvPath << " for writing.\n";
        return false;
    }

    // Header row
    file << "ReceiptNo,Date,Transporter,Advance,Rent,Diesel,Driver\n";

    for (const auto& r : receipts) {
        file << r.toCSV() << "\n";
    }

    file.close();
    return true;
}

// ============================================================
//  Load from CSV
// ============================================================
bool ReceiptManager::loadFromCSV() {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        // File doesn't exist yet — create it with just the header
        std::ofstream newFile(csvPath);
        if (newFile.is_open()) {
            newFile << "ReceiptNo,Date,Transporter,Advance,Rent,Diesel,Driver\n";
            newFile.close();
        }
        return false;
    }

    receipts.clear();
    std::string line;
    int loaded = 0, skipped = 0;

    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line.find("ReceiptNo") != std::string::npos)
            continue; // skip header / blank lines

        Receipt r;
        if (r.fromCSV(line)) {
            receipts.push_back(r);
            ++loaded;
        } else {
            ++skipped;
        }
    }

    file.close();

    if (loaded > 0) {
        std::cout << "  [i] Loaded " << loaded << " receipt(s) from " << csvPath << ".\n";
    }
    if (skipped > 0) {
        std::cout << "  [!] Skipped " << skipped << " malformed row(s).\n";
    }

    return true;
}

// ============================================================
//  Backup CSV
// ============================================================
bool ReceiptManager::backupCSV() const {
    std::ifstream src(csvPath, std::ios::binary);
    if (!src.is_open()) {
        std::cout << "  [!] Source file not found for backup.\n";
        return false;
    }

    std::ofstream dst(backupPath, std::ios::binary);
    if (!dst.is_open()) {
        std::cout << "  [!] Cannot open backup path: " << backupPath << "\n";
        return false;
    }

    dst << src.rdbuf();
    src.close();
    dst.close();

    std::cout << "  ✔ Backup saved to " << backupPath << "\n";
    return true;
}

// ============================================================
//  Total Profit Report
// ============================================================
void ReceiptManager::totalProfitReport() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts available.\n";
        return;
    }

    double totalRent    = 0, totalAdvance = 0;
    double totalDiesel  = 0, totalDriver  = 0;
    double totalProfit  = 0;

    for (const auto& r : receipts) {
        totalRent    += r.getRent();
        totalAdvance += r.getAdvance();
        totalDiesel  += r.getDieselCost();
        totalDriver  += r.getDriverCost();
        totalProfit  += r.calculateProfit();
    }

    double totalExpenses = totalDiesel + totalDriver;

    std::cout << "\n";
    std::cout << std::string(45, '=') << "\n";
    std::cout << "       TOTAL PROFIT REPORT — KHAN TRANSPORT\n";
    std::cout << std::string(45, '=') << "\n";
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "  Total Receipts   : " << receipts.size()    << "\n";
    std::cout << "  Total Advance    : Rs. " << totalAdvance   << "\n";
    std::cout << "  Total Rent       : Rs. " << totalRent      << "\n";
    std::cout << "  Total Diesel     : Rs. " << totalDiesel    << "\n";
    std::cout << "  Total Driver     : Rs. " << totalDriver    << "\n";
    std::cout << std::string(45, '-') << "\n";
    std::cout << "  Total Expenses   : Rs. " << totalExpenses  << "\n";
    std::cout << "  NET PROFIT       : Rs. " << totalProfit    << "\n";
    std::cout << std::string(45, '=') << "\n";
}

// ============================================================
//  Dashboard Report
// ============================================================
void ReceiptManager::dashboardReport() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No data available for dashboard.\n";
        return;
    }

    double maxProfit = receipts[0].calculateProfit();
    double minProfit = receipts[0].calculateProfit();
    std::string bestReceipt = receipts[0].getReceiptNo();
    std::string worstReceipt = receipts[0].getReceiptNo();

    double totalRent = 0, totalExpenses = 0, totalProfit = 0;

    for (const auto& r : receipts) {
        double p = r.calculateProfit();
        totalRent     += r.getRent();
        totalExpenses += r.calculateExpenses();
        totalProfit   += p;

        if (p > maxProfit) { maxProfit = p;  bestReceipt  = r.getReceiptNo(); }
        if (p < minProfit) { minProfit = p;  worstReceipt = r.getReceiptNo(); }
    }

    int count = static_cast<int>(receipts.size());
    double avgProfit = (count > 0) ? totalProfit / count : 0.0;

    std::cout << "\n";
    std::cout << std::string(50, '*') << "\n";
    std::cout << "         DASHBOARD — KHAN TRANSPORT\n";
    std::cout << std::string(50, '*') << "\n";
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "  Total Receipts    : " << count           << "\n";
    std::cout << "  Total Revenue     : Rs. " << totalRent      << "\n";
    std::cout << "  Total Expenses    : Rs. " << totalExpenses   << "\n";
    std::cout << "  Net Profit        : Rs. " << totalProfit     << "\n";
    std::cout << "  Avg Profit/Trip   : Rs. " << avgProfit       << "\n";
    std::cout << std::string(50, '-') << "\n";
    std::cout << "  Best Trip         : " << bestReceipt
              << "  (Rs. " << maxProfit << ")\n";
    std::cout << "  Worst Trip        : " << worstReceipt
              << "  (Rs. " << minProfit << ")\n";
    std::cout << std::string(50, '*') << "\n";
}

// ============================================================
//  Transporter-wise Report
// ============================================================
void ReceiptManager::transporterWiseReport() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts available.\n";
        return;
    }

    // Group by transporter name
    std::map<std::string, std::vector<const Receipt*>> groups;
    for (const auto& r : receipts) {
        groups[r.getTransporterName()].push_back(&r);
    }

    std::cout << "\n";
    std::cout << std::string(55, '=') << "\n";
    std::cout << "      TRANSPORTER-WISE REPORT — KHAN TRANSPORT\n";
    std::cout << std::string(55, '=') << "\n";

    for (const auto& kv : groups) {
        const std::string& name        = kv.first;
        const auto&        rlist       = kv.second;

        double grpRent = 0, grpProfit = 0, grpExpenses = 0;
        for (const auto* r : rlist) {
            grpRent     += r->getRent();
            grpProfit   += r->calculateProfit();
            grpExpenses += r->calculateExpenses();
        }

        std::cout << "\n  Transporter : " << name << "\n";
        std::cout << "  Trips       : " << rlist.size()   << "\n";
        std::cout << std::fixed << std::setprecision(0);
        std::cout << "  Total Rent  : Rs. " << grpRent    << "\n";
        std::cout << "  Expenses    : Rs. " << grpExpenses << "\n";
        std::cout << "  Net Profit  : Rs. " << grpProfit  << "\n";
        std::cout << std::string(55, '-') << "\n";
    }
}

// ============================================================
//  Date-wise Report
// ============================================================
void ReceiptManager::dateWiseReport() const {
    if (receipts.empty()) {
        std::cout << "\n  [i] No receipts available.\n";
        return;
    }

    std::cout << "\n  Enter date to filter (DD-MM-YYYY): ";
    std::string searchDate;
    std::getline(std::cin, searchDate);
    searchDate = trim(searchDate);

    std::cout << "\n  Receipts for date: " << searchDate << "\n";
    std::cout << std::string(50, '-') << "\n";

    int found = 0;
    for (const auto& r : receipts) {
        if (r.getDate() == searchDate) {
            r.display();
            ++found;
        }
    }

    if (found == 0) {
        std::cout << "  [i] No receipts found for " << searchDate << "\n";
    } else {
        std::cout << "  Found " << found << " receipt(s) on " << searchDate << "\n";
    }
}

// ============================================================
//  Utility
// ============================================================
int  ReceiptManager::getReceiptCount() const { return static_cast<int>(receipts.size()); }
bool ReceiptManager::isEmpty()         const { return receipts.empty(); }
