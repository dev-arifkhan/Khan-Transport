# Khan Transport — Project Documentation

## Overview

Khan Transport Receipt Management System is a console-based C++ application designed for small transport businesses to manage trip receipts, track profits, and store records persistently using CSV files.

---

## Architecture

```
┌─────────────────────────────────────────────┐
│                main.cpp                     │
│    (Menu loop, user I/O, dispatcher)        │
└──────────────┬──────────────────────────────┘
               │ uses
     ┌─────────▼──────────┐     ┌──────────────────────┐
     │  ReceiptManager     │     │  TransportPDFGenerator│
     │  (CRUD + CSV + IO)  │     │  (PDF stub / libharu) │
     └─────────┬──────────┘     └──────────────────────┘
               │ owns vector of
     ┌─────────▼──────────┐
     │  Receipt            │
     │  (Data + logic)     │
     └────────────────────┘
               │ uses
     ┌─────────▼──────────┐
     │  Utility            │
     │  (Console helpers)  │
     └────────────────────┘
```

---

## Class Reference

### Receipt

**File:** `include/Receipt.h`, `src/Receipt.cpp`

**Purpose:** Stores and processes data for a single transport receipt.

**Private Members:**
| Member          | Type         | Description                   |
|-----------------|-------------|-------------------------------|
| receiptNo       | std::string | Unique ID (e.g. R001)         |
| date            | std::string | DD-MM-YYYY format             |
| transporterName | std::string | Name of transporter           |
| advance         | double      | Advance amount (Rs.)          |
| rent            | double      | Agreed rent amount (Rs.)      |
| dieselCost      | double      | Diesel expense (Rs.)          |
| driverCost      | double      | Driver charges (Rs.)          |

**Key Methods:**
| Method               | Returns | Description                         |
|----------------------|---------|-------------------------------------|
| calculateProfit()    | double  | Rent - Diesel - Driver              |
| calculateExpenses()  | double  | Diesel + Driver                     |
| calculateBalance()   | double  | Rent - Advance (client owes)        |
| display()            | void    | Formatted card output               |
| toCSV()              | string  | Serialise to CSV line               |
| fromCSV(line)        | bool    | Deserialise from CSV line           |

---

### ReceiptManager

**File:** `include/ReceiptManager.h`, `src/ReceiptManager.cpp`

**Purpose:** Manages a collection of Receipt objects. Handles CRUD, file I/O, and reports.

**Private Members:**
| Member       | Type                  | Description                |
|--------------|-----------------------|---------------------------|
| receipts     | std::vector<Receipt>  | In-memory receipt store   |
| csvPath      | std::string           | Main CSV file path        |
| backupPath   | std::string           | Backup CSV file path      |

**Key Methods:**
| Method                   | Description                              |
|--------------------------|------------------------------------------|
| addReceipt()             | Prompt user and create new receipt       |
| displayAllReceipts()     | Show all receipts as formatted cards     |
| displayReceiptsTable()   | Compact tabular view                     |
| searchReceipt()          | Find receipt by number                   |
| editReceipt()            | Modify existing receipt fields           |
| deleteReceipt()          | Remove receipt with confirmation         |
| saveToCSV()              | Write all receipts to CSV file           |
| loadFromCSV()            | Read receipts from CSV file              |
| backupCSV()              | Copy CSV to backup path                  |
| totalProfitReport()      | Aggregate profit/expense summary         |
| dashboardReport()        | Full business dashboard                  |
| transporterWiseReport()  | Grouped by transporter                   |
| dateWiseReport()         | Filtered by specific date                |

---

### PDFGenerator (Abstract)

**File:** `include/PDFGenerator.h`, `src/PDFGenerator.cpp`

**Purpose:** Abstract base class for PDF generation. Enables plug-in of different PDF engines.

**Virtual Methods:**
| Method                           | Description                     |
|----------------------------------|---------------------------------|
| generatePDF(receipt)             | Create PDF for one receipt      |
| generateReportPDF(receipts, title)| Create summary report PDF     |

---

### TransportPDFGenerator (Concrete)

**Purpose:** Khan Transport–specific PDF generator. Currently produces stub output.
Future: replace stub body with libharu calls.

---

### Utility (Namespace)

**File:** `include/Utility.h`, `src/Utility.cpp`

**Purpose:** Shared helper functions used throughout the app.

| Function           | Description                        |
|--------------------|------------------------------------|
| clearScreen()      | cls / clear terminal               |
| printBanner()      | Company banner with box art        |
| printTitle(s)      | Centred title with separators      |
| pauseAndContinue() | Wait for ENTER key                 |
| isValidDate(s)     | DD-MM-YYYY format check            |
| isValidReceiptNo(s)| Validates R + digits pattern       |
| todayDate()        | Returns today as DD-MM-YYYY        |
| toUpper(s)         | Uppercase string                   |

---

## Data Flow

```
User Input
    ↓
ReceiptManager::addReceipt()
    ↓
Receipt object constructed
    ↓
Pushed to receipts vector
    ↓
Receipt::toCSV() called
    ↓
Written to data/receipts.csv
    ↓
Receipt::display() shown on screen
    ↓
(Optional) TransportPDFGenerator::generatePDF()
    ↓
pdf/receipt_R001.pdf (future real PDF)
```

---

## CSV Persistence

- **Auto-create**: If `data/receipts.csv` doesn't exist, it is created with just a header row.
- **Auto-load**: ReceiptManager loads all receipts from CSV on startup.
- **Auto-save**: Every `addReceipt()`, `editReceipt()`, and `deleteReceipt()` calls `saveToCSV()` automatically.
- **Manual save**: Menu option 6 forces a save.
- **Backup**: Menu option 15 copies the CSV to `data/backup/receipts_backup.csv`.

---

## Error Handling

| Scenario                    | Handling                                   |
|-----------------------------|--------------------------------------------|
| Non-numeric input           | Input loop with error message              |
| Duplicate receipt number    | Rejected before insertion                  |
| Malformed CSV row           | Skipped with count reported                |
| File open failure           | Error message, returns false               |
| Delete non-existent receipt | Error message, no change                   |
| Edit non-existent receipt   | Error message, no change                   |

---

## Future Enhancements

1. **libharu PDF**: Uncomment PDF stub code in `PDFGenerator.cpp`
2. **MySQL / SQLite**: Replace CSV with database backend
3. **Network sync**: Upload receipts to a server
4. **GST / Tax fields**: Add tax calculations to Receipt class
5. **Multi-vehicle**: Extend to track vehicle numbers per trip
6. **Monthly reports**: Auto-generate reports by month/year
7. **GUI**: Port to Qt for a graphical interface

---

## Compilation Reference

```bash
# Full build
g++ -std=c++17 -Wall -Wextra \
    src/main.cpp src/Receipt.cpp src/ReceiptManager.cpp \
    src/PDFGenerator.cpp src/Utility.cpp \
    -Iinclude -o build/transport.exe

# With libharu (future)
g++ -std=c++17 -Wall -Wextra \
    src/main.cpp src/Receipt.cpp src/ReceiptManager.cpp \
    src/PDFGenerator.cpp src/Utility.cpp \
    -Iinclude \
    -Ilibraries/libharu/include \
    -Llibraries/libharu/lib \
    -lhpdf -lpng -lz \
    -o build/transport.exe
```
