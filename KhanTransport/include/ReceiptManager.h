// ============================================================
//  ReceiptManager.h
//  Khan Transport Receipt Management System
//  Manages a collection of Receipt objects.
//  Demonstrates: Composition, STL containers, file I/O.
// ============================================================

#ifndef RECEIPTMANAGER_H
#define RECEIPTMANAGER_H

#include "Receipt.h"
#include <vector>
#include <string>

// ============================================================
//  CLASS: ReceiptManager
//  Owns a std::vector<Receipt> and provides all CRUD
//  operations, CSV persistence, and reporting.
// ============================================================
class ReceiptManager {
private:
    std::vector<Receipt> receipts;  // In-memory store of all receipts
    std::string          csvPath;   // Path to the main CSV file
    std::string          backupPath;// Path to the backup CSV file

    // ----------------------------------------------------------
    //  Private helpers
    // ----------------------------------------------------------

    // Returns true if a receipt with the given number already exists
    bool receiptExists(const std::string& receiptNo) const;

    // Returns the index of a receipt in the vector, or -1 if not found
    int  findIndex(const std::string& receiptNo) const;

    // Generates the next auto-incrementing receipt number (R001, R002 …)
    std::string generateReceiptNo() const;

    // Prints a compact table header row
    void printTableHeader() const;

    // Prints one receipt as a compact table row
    void printTableRow(const Receipt& r, int index) const;

public:
    // ----------------------------------------------------------
    //  Constructor
    // ----------------------------------------------------------
    explicit ReceiptManager(const std::string& csvPath    = "data/receipts.csv",
                            const std::string& backupPath = "data/backup/receipts_backup.csv");

    // ----------------------------------------------------------
    //  CRUD Operations
    // ----------------------------------------------------------

    // Prompt user for input and add a new receipt
    void addReceipt();

    // Display all receipts as formatted cards
    void displayAllReceipts() const;

    // Display all receipts as a compact table
    void displayReceiptsTable() const;

    // Search and display a receipt by its number
    void searchReceipt() const;

    // Edit an existing receipt (prompts user)
    void editReceipt();

    // Delete a receipt by its number
    void deleteReceipt();

    // ----------------------------------------------------------
    //  CSV Persistence
    // ----------------------------------------------------------

    // Save all receipts to the CSV file (overwrites)
    bool saveToCSV() const;

    // Load all receipts from the CSV file into memory
    bool loadFromCSV();

    // Create a timestamped backup of the CSV file
    bool backupCSV() const;

    // ----------------------------------------------------------
    //  Reports & Analytics
    // ----------------------------------------------------------

    // Print total profit across all receipts
    void totalProfitReport() const;

    // Print a summary dashboard (counts, revenue, expenses, profit)
    void dashboardReport() const;

    // Print receipts grouped by transporter name
    void transporterWiseReport() const;

    // Print receipts filtered by a specific date
    void dateWiseReport() const;

    // ----------------------------------------------------------
    //  Utility
    // ----------------------------------------------------------
    int  getReceiptCount() const;
    bool isEmpty()         const;
};

#endif // RECEIPTMANAGER_H
