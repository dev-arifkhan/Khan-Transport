// ============================================================
//  Receipt.h
//  Khan Transport Receipt Management System
//  Defines the Receipt class — core data object representing
//  a single transport receipt with full encapsulation.
// ============================================================

#ifndef RECEIPT_H
#define RECEIPT_H

#include <string>
#include <iostream>
#include <iomanip>

// ============================================================
//  CLASS: Receipt
//  Stores all fields for one transport receipt.
//  Uses private data members (Encapsulation) with public
//  getters and setters.
// ============================================================
class Receipt {
private:
    std::string receiptNo;      // Unique receipt identifier  (e.g. R001)
    std::string date;           // Date of transport          (DD-MM-YYYY)
    std::string transporterName;// Name of transporter / party
    double      advance;        // Advance amount paid        (Rs.)
    double      rent;           // Total agreed rent          (Rs.)
    double      dieselCost;     // Diesel expense             (Rs.)
    double      driverCost;     // Driver charges             (Rs.)

public:
    // ----------------------------------------------------------
    //  Constructors
    // ----------------------------------------------------------

    // Default constructor — initialises all numerics to zero
    Receipt();

    // Parameterised constructor — fully initialises a receipt
    Receipt(const std::string& receiptNo,
            const std::string& date,
            const std::string& transporterName,
            double advance,
            double rent,
            double dieselCost,
            double driverCost);

    // ----------------------------------------------------------
    //  Getters  (const — do not modify the object)
    // ----------------------------------------------------------
    std::string getReceiptNo()       const;
    std::string getDate()            const;
    std::string getTransporterName() const;
    double      getAdvance()         const;
    double      getRent()            const;
    double      getDieselCost()      const;
    double      getDriverCost()      const;

    // ----------------------------------------------------------
    //  Setters  (for edit functionality)
    // ----------------------------------------------------------
    void setReceiptNo(const std::string& receiptNo);
    void setDate(const std::string& date);
    void setTransporterName(const std::string& name);
    void setAdvance(double advance);
    void setRent(double rent);
    void setDieselCost(double dieselCost);
    void setDriverCost(double driverCost);

    // ----------------------------------------------------------
    //  Business Logic
    // ----------------------------------------------------------

    // Net Profit = Rent - Diesel - Driver
    double calculateProfit() const;

    // Total expenses = Diesel + Driver (excluding advance)
    double calculateExpenses() const;

    // Balance due = Rent - Advance (what client still owes)
    double calculateBalance() const;

    // ----------------------------------------------------------
    //  Display
    // ----------------------------------------------------------

    // Prints a formatted receipt card to the console
    void display() const;

    // Returns a single CSV line for this receipt
    // Format: ReceiptNo,Date,Transporter,Advance,Rent,Diesel,Driver
    std::string toCSV() const;

    // Populates receipt fields from a CSV line
    // Returns true on success, false if the line is malformed
    bool fromCSV(const std::string& csvLine);
};

#endif // RECEIPT_H
