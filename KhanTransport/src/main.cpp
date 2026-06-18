// ============================================================
//  main.cpp
//  Khan Transport Receipt Management System
//
//  Entry point. Renders the main menu and dispatches user
//  choices to ReceiptManager.
//
//  Compile (Windows / VS Code Terminal):
//    g++ -std=c++17 -Wall -Wextra -o build/transport.exe
//        src/main.cpp src/Receipt.cpp src/ReceiptManager.cpp
//        src/PDFGenerator.cpp src/Utility.cpp
//        -Iinclude
//
//  Or simply run:  make
// ============================================================

#include "Receipt.h"
#include "ReceiptManager.h"
#include "PDFGenerator.h"
#include "Utility.h"

#include <iostream>
#include <limits>
#include <string>

// ============================================================
//  Forward declarations
// ============================================================
void showMenu();
int  getMenuChoice();
void handleChoice(int choice,
                  ReceiptManager& manager,
                  TransportPDFGenerator& pdfGen);

// ============================================================
//  main
// ============================================================
int main() {

    Util::clearScreen();
    Util::printBanner();

    // --------------------------------------------------------
    //  Initialise managers
    //  ReceiptManager auto-loads from CSV on construction.
    // --------------------------------------------------------
    ReceiptManager        manager("data/receipts.csv",
                                  "data/backup/receipts_backup.csv");
    TransportPDFGenerator pdfGen("pdf/", "KHAN TRANSPORT",
                                  "assets/logo/logo.png");

    std::cout << "\n  Welcome to Khan Transport Receipt Management System\n";
    std::cout << "  Today: " << Util::todayDate() << "\n";
    Util::pauseAndContinue();

    // --------------------------------------------------------
    //  Main application loop
    // --------------------------------------------------------
    int choice = 0;
    do {
        Util::clearScreen();
        Util::printBanner();
        showMenu();

        choice = getMenuChoice();
        handleChoice(choice, manager, pdfGen);

        if (choice != 9) {
            Util::pauseAndContinue();
        }

    } while (choice != 9);

    std::cout << "\n  Thank you for using Khan Transport System. Goodbye!\n\n";
    return 0;
}

// ============================================================
//  showMenu — prints the main navigation menu
// ============================================================
void showMenu() {
    std::cout << "  ┌─────────────────────────────────┐\n";
    std::cout << "  │        MAIN MENU                │\n";
    std::cout << "  ├─────────────────────────────────┤\n";
    std::cout << "  │  1. Add Receipt                 │\n";
    std::cout << "  │  2. Display All Receipts        │\n";
    std::cout << "  │  3. Search Receipt              │\n";
    std::cout << "  │  4. Edit Receipt                │\n";
    std::cout << "  │  5. Delete Receipt              │\n";
    std::cout << "  │  6. Save to CSV                 │\n";
    std::cout << "  │  7. Load from CSV               │\n";
    std::cout << "  │  8. Total Profit Report         │\n";
    std::cout << "  │  9. Exit                        │\n";
    std::cout << "  ├─────────────────────────────────┤\n";
    std::cout << "  │  10. Dashboard Report           │\n";
    std::cout << "  │  11. Transporter-wise Report    │\n";
    std::cout << "  │  12. Date-wise Report           │\n";
    std::cout << "  │  13. Compact Table View         │\n";
    std::cout << "  │  14. Generate PDF (Preview)     │\n";
    std::cout << "  │  15. Backup Data                │\n";
    std::cout << "  └─────────────────────────────────┘\n";
    std::cout << "  Receipts loaded: ";
    // (count shown after menu is built — passed via handleChoice)
    std::cout << "\n";
}

// ============================================================
//  getMenuChoice — reads and validates menu input
// ============================================================
int getMenuChoice() {
    int choice = 0;
    while (true) {
        std::cout << "  Enter choice (1-15): ";
        if (std::cin >> choice && choice >= 1 && choice <= 15) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Enter a number between 1 and 15.\n";
    }
}

// ============================================================
//  handleChoice — dispatches menu selection
// ============================================================
void handleChoice(int choice,
                  ReceiptManager& manager,
                  TransportPDFGenerator& pdfGen)
{
    Util::clearScreen();
    Util::printBanner();

    switch (choice) {

        case 1:
            Util::printTitle("ADD NEW RECEIPT");
            manager.addReceipt();
            break;

        case 2:
            Util::printTitle("ALL RECEIPTS");
            manager.displayAllReceipts();
            break;

        case 3:
            Util::printTitle("SEARCH RECEIPT");
            manager.searchReceipt();
            break;

        case 4:
            Util::printTitle("EDIT RECEIPT");
            manager.editReceipt();
            break;

        case 5:
            Util::printTitle("DELETE RECEIPT");
            manager.deleteReceipt();
            break;

        case 6:
            Util::printTitle("SAVE TO CSV");
            if (manager.saveToCSV()) {
                std::cout << "\n  ✔ All receipts saved successfully.\n";
            } else {
                std::cout << "\n  [!] Save failed. Check file permissions.\n";
            }
            break;

        case 7:
            Util::printTitle("LOAD FROM CSV");
            manager.loadFromCSV();
            break;

        case 8:
            Util::printTitle("TOTAL PROFIT REPORT");
            manager.totalProfitReport();
            break;

        case 9:
            // Exit is handled in the loop — just break
            break;

        case 10:
            Util::printTitle("DASHBOARD REPORT");
            manager.dashboardReport();
            break;

        case 11:
            Util::printTitle("TRANSPORTER-WISE REPORT");
            manager.transporterWiseReport();
            break;

        case 12:
            Util::printTitle("DATE-WISE REPORT");
            manager.dateWiseReport();
            break;

        case 13:
            Util::printTitle("COMPACT TABLE VIEW");
            manager.displayReceiptsTable();
            break;

        case 14: {
            Util::printTitle("GENERATE PDF (PREVIEW)");
            if (manager.isEmpty()) {
                std::cout << "\n  [i] No receipts available to generate PDF.\n";
                break;
            }
            std::cout << "\n  Enter Receipt Number for PDF: ";
            std::string no;
            std::getline(std::cin, no);
            // We search via the manager's search, then preview via pdfGen
            // For the preview we show what the PDF will look like
            std::cout << "\n  PDF generation is in stub mode.\n";
            std::cout << "  When libharu is integrated, a real PDF will be created.\n\n";
            // Show a preview using the public display function
            manager.searchReceipt();
            break;
        }

        case 15:
            Util::printTitle("BACKUP DATA");
            manager.backupCSV();
            break;

        default:
            std::cout << "  [!] Unknown option.\n";
            break;
    }
    (void)pdfGen; // used in case 14; suppress warning for other branches
}
