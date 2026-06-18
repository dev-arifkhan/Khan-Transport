// ============================================================
//  ReceiptTests.cpp
//  Khan Transport Receipt Management System
//  Unit tests for the Receipt class.
//
//  Compile & run:
//    g++ -std=c++17 -Wall -o build/test_receipt \
//        tests/ReceiptTests.cpp src/Receipt.cpp -Iinclude
//    ./build/test_receipt
// ============================================================

#include "../include/Receipt.h"
#include <iostream>
#include <cassert>
#include <cmath>

// ============================================================
//  Simple test harness macros
// ============================================================
static int testsPassed = 0;
static int testsFailed = 0;

#define ASSERT_EQ(a, b, msg) \
    if ((a) == (b)) { \
        std::cout << "  [PASS] " << msg << "\n"; \
        ++testsPassed; \
    } else { \
        std::cout << "  [FAIL] " << msg \
                  << " | expected: " << (b) \
                  << " got: " << (a) << "\n"; \
        ++testsFailed; \
    }

#define ASSERT_NEAR(a, b, eps, msg) \
    if (std::fabs((a) - (b)) < (eps)) { \
        std::cout << "  [PASS] " << msg << "\n"; \
        ++testsPassed; \
    } else { \
        std::cout << "  [FAIL] " << msg \
                  << " | expected ~" << (b) \
                  << " got: " << (a) << "\n"; \
        ++testsFailed; \
    }

#define ASSERT_TRUE(expr, msg) ASSERT_EQ((expr), true, msg)
#define ASSERT_FALSE(expr, msg) ASSERT_EQ((expr), false, msg)

// ============================================================
//  Test cases
// ============================================================

void test_DefaultConstructor() {
    std::cout << "\n-- test_DefaultConstructor --\n";
    Receipt r;
    ASSERT_EQ(r.getReceiptNo(), std::string(""), "Default receiptNo is empty");
    ASSERT_EQ(r.getAdvance(),   0.0,              "Default advance is 0");
    ASSERT_EQ(r.getRent(),      0.0,              "Default rent is 0");
}

void test_ParamConstructor() {
    std::cout << "\n-- test_ParamConstructor --\n";
    Receipt r("R001", "18-06-2026", "ABC Logistics", 5000, 15000, 3000, 2000);
    ASSERT_EQ(r.getReceiptNo(),       std::string("R001"),          "Receipt number");
    ASSERT_EQ(r.getDate(),            std::string("18-06-2026"),    "Date");
    ASSERT_EQ(r.getTransporterName(), std::string("ABC Logistics"), "Transporter");
    ASSERT_NEAR(r.getAdvance(),   5000.0, 0.01, "Advance");
    ASSERT_NEAR(r.getRent(),     15000.0, 0.01, "Rent");
    ASSERT_NEAR(r.getDieselCost(), 3000.0, 0.01, "Diesel");
    ASSERT_NEAR(r.getDriverCost(), 2000.0, 0.01, "Driver");
}

void test_ProfitCalculation() {
    std::cout << "\n-- test_ProfitCalculation --\n";
    Receipt r("R001", "18-06-2026", "ABC Logistics", 5000, 15000, 3000, 2000);
    // Profit = Rent - Diesel - Driver = 15000 - 3000 - 2000 = 10000
    ASSERT_NEAR(r.calculateProfit(), 10000.0, 0.01, "Profit = Rent - Diesel - Driver");
}

void test_NegativeProfit() {
    std::cout << "\n-- test_NegativeProfit --\n";
    // Expenses exceed rent
    Receipt r("R002", "19-06-2026", "XYZ Transport", 0, 5000, 4000, 3000);
    ASSERT_NEAR(r.calculateProfit(), -2000.0, 0.01, "Loss scenario: profit < 0");
}

void test_ExpensesCalculation() {
    std::cout << "\n-- test_ExpensesCalculation --\n";
    Receipt r("R001", "18-06-2026", "Test", 0, 15000, 3000, 2000);
    ASSERT_NEAR(r.calculateExpenses(), 5000.0, 0.01, "Expenses = Diesel + Driver");
}

void test_BalanceCalculation() {
    std::cout << "\n-- test_BalanceCalculation --\n";
    Receipt r("R001", "18-06-2026", "Test", 5000, 15000, 3000, 2000);
    // Balance = Rent - Advance = 15000 - 5000 = 10000
    ASSERT_NEAR(r.calculateBalance(), 10000.0, 0.01, "Balance = Rent - Advance");
}

void test_Setters() {
    std::cout << "\n-- test_Setters --\n";
    Receipt r;
    r.setReceiptNo("R010");
    r.setDate("01-01-2026");
    r.setTransporterName("Fast Movers");
    r.setAdvance(1000);
    r.setRent(20000);
    r.setDieselCost(4000);
    r.setDriverCost(3000);

    ASSERT_EQ(r.getReceiptNo(),       std::string("R010"),       "Setter receiptNo");
    ASSERT_EQ(r.getTransporterName(), std::string("Fast Movers"), "Setter transporter");
    ASSERT_NEAR(r.calculateProfit(), 13000.0, 0.01, "Profit after setters");
}

void test_CSVRoundtrip() {
    std::cout << "\n-- test_CSVRoundtrip --\n";
    Receipt original("R001", "18-06-2026", "ABC Logistics", 5000, 15000, 3000, 2000);
    std::string csv = original.toCSV();

    Receipt loaded;
    bool ok = loaded.fromCSV(csv);

    ASSERT_TRUE(ok,                                             "fromCSV returns true");
    ASSERT_EQ(loaded.getReceiptNo(),       original.getReceiptNo(),       "CSV: receiptNo");
    ASSERT_EQ(loaded.getDate(),            original.getDate(),            "CSV: date");
    ASSERT_EQ(loaded.getTransporterName(), original.getTransporterName(), "CSV: transporter");
    ASSERT_NEAR(loaded.getAdvance(),   original.getAdvance(),   0.01, "CSV: advance");
    ASSERT_NEAR(loaded.getRent(),      original.getRent(),      0.01, "CSV: rent");
    ASSERT_NEAR(loaded.getDieselCost(),original.getDieselCost(),0.01, "CSV: diesel");
    ASSERT_NEAR(loaded.getDriverCost(),original.getDriverCost(),0.01, "CSV: driver");
}

void test_MalformedCSV() {
    std::cout << "\n-- test_MalformedCSV --\n";
    Receipt r;
    ASSERT_FALSE(r.fromCSV(""),                     "Empty line rejected");
    ASSERT_FALSE(r.fromCSV("ReceiptNo,Date"),        "Header line rejected");
    ASSERT_FALSE(r.fromCSV("R001,only,two"),         "Too few fields rejected");
    ASSERT_FALSE(r.fromCSV("R001,date,name,abc,xyz,q,w"), "Non-numeric amounts rejected");
}

// ============================================================
//  main
// ============================================================
int main() {
    std::cout << "\n====== RECEIPT UNIT TESTS — KHAN TRANSPORT ======\n";

    test_DefaultConstructor();
    test_ParamConstructor();
    test_ProfitCalculation();
    test_NegativeProfit();
    test_ExpensesCalculation();
    test_BalanceCalculation();
    test_Setters();
    test_CSVRoundtrip();
    test_MalformedCSV();

    std::cout << "\n================================================\n";
    std::cout << "  Results: " << testsPassed << " passed, "
              << testsFailed << " failed.\n";

    return testsFailed > 0 ? 1 : 0;
}
