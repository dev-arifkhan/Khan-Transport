// ============================================================
//  ReceiptManagerTests.cpp
//  Khan Transport Receipt Management System
//  Integration tests for the ReceiptManager class.
//
//  Compile & run:
//    g++ -std=c++17 -Wall -o build/test_manager \
//        tests/ReceiptManagerTests.cpp \
//        src/Receipt.cpp src/ReceiptManager.cpp src/Utility.cpp \
//        -Iinclude
//    ./build/test_manager
// ============================================================

#include "../include/ReceiptManager.h"
#include "../include/Utility.h"
#include <iostream>
#include <fstream>
#include <cstdio>   // remove()
#include <cassert>
#include <cmath>

// ============================================================
//  Minimal test harness
// ============================================================
static int testsPassed = 0;
static int testsFailed = 0;

#define CHECK(expr, msg) \
    if (expr) { \
        std::cout << "  [PASS] " << msg << "\n"; \
        ++testsPassed; \
    } else { \
        std::cout << "  [FAIL] " << msg << "\n"; \
        ++testsFailed; \
    }

// Paths for test data (won't touch real data/)
static const std::string TEST_CSV    = "build/test_receipts.csv";
static const std::string TEST_BACKUP = "build/test_backup.csv";

// Helper: inject a CSV file with known data
static void writeTestCSV() {
    std::ofstream f(TEST_CSV);
    f << "ReceiptNo,Date,Transporter,Advance,Rent,Diesel,Driver\n";
    f << "R001,18-06-2026,ABC Logistics,5000,15000,3000,2000\n";
    f << "R002,19-06-2026,Fast Movers,2000,10000,2500,1500\n";
    f.close();
}

// Helper: delete test CSV files
static void cleanupTestFiles() {
    std::remove(TEST_CSV.c_str());
    std::remove(TEST_BACKUP.c_str());
}

// ============================================================
//  Tests
// ============================================================

void test_LoadFromCSV() {
    std::cout << "\n-- test_LoadFromCSV --\n";
    writeTestCSV();

    ReceiptManager mgr(TEST_CSV, TEST_BACKUP);
    CHECK(mgr.getReceiptCount() == 2, "Loaded 2 receipts from CSV");
    CHECK(!mgr.isEmpty(),             "Manager is not empty after load");
}

void test_SaveAndReload() {
    std::cout << "\n-- test_SaveAndReload --\n";
    cleanupTestFiles();

    ReceiptManager mgr(TEST_CSV, TEST_BACKUP);
    CHECK(mgr.getReceiptCount() == 0, "Starts empty (no CSV)");

    bool saved = mgr.saveToCSV();
    CHECK(saved, "Save to new file succeeds");

    // Reload from the saved file
    ReceiptManager mgr2(TEST_CSV, TEST_BACKUP);
    CHECK(mgr2.getReceiptCount() == 0, "Reloaded empty manager is still empty");
}

void test_BackupCSV() {
    std::cout << "\n-- test_BackupCSV --\n";
    writeTestCSV();

    ReceiptManager mgr(TEST_CSV, TEST_BACKUP);
    bool ok = mgr.backupCSV();
    CHECK(ok, "Backup returns true");

    // Verify backup file exists
    std::ifstream f(TEST_BACKUP);
    CHECK(f.is_open(), "Backup file created");
    f.close();
}

void test_IsEmpty() {
    std::cout << "\n-- test_IsEmpty --\n";
    cleanupTestFiles();

    ReceiptManager mgr(TEST_CSV, TEST_BACKUP);
    CHECK(mgr.isEmpty(), "Newly created manager is empty");
}

void test_GetCount() {
    std::cout << "\n-- test_GetCount --\n";
    writeTestCSV();
    ReceiptManager mgr(TEST_CSV, TEST_BACKUP);
    CHECK(mgr.getReceiptCount() == 2, "Count matches rows in CSV");
}

// ============================================================
//  main
// ============================================================
int main() {
    std::cout << "\n====== RECEIPT MANAGER TESTS — KHAN TRANSPORT ======\n";

    test_LoadFromCSV();
    test_SaveAndReload();
    test_BackupCSV();
    test_IsEmpty();
    test_GetCount();

    // Cleanup
    cleanupTestFiles();

    std::cout << "\n====================================================\n";
    std::cout << "  Results: " << testsPassed << " passed, "
              << testsFailed << " failed.\n";

    return testsFailed > 0 ? 1 : 0;
}
