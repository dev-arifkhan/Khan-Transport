# Khan Transport Receipt Management System

A complete C++ console application for managing transport receipts, built with modern C++ and Object-Oriented Programming principles.

---

## Features

- **Add** receipts with auto-generated receipt numbers
- **Display** all receipts in card format or compact table view
- **Search** receipts by receipt number
- **Edit** any field of an existing receipt
- **Delete** receipts with confirmation
- **Save / Load** receipts to/from CSV (auto-saves after every change)
- **Profit reporting** per receipt and overall
- **Dashboard** with total revenue, expenses, and best/worst trips
- **Transporter-wise report** grouped by transporter name
- **Date-wise report** filtered by date
- **Backup** data with one keystroke
- **PDF architecture** ready for libharu integration

---

## Project Structure

```
KhanTransport/
├── src/                    # Implementation files (.cpp)
│   ├── main.cpp            # Entry point & menu
│   ├── Receipt.cpp         # Receipt class
│   ├── ReceiptManager.cpp  # CRUD, CSV, reports
│   ├── PDFGenerator.cpp    # PDF stub (libharu-ready)
│   └── Utility.cpp         # Console helpers
│
├── include/                # Header files (.h)
│   ├── Receipt.h
│   ├── ReceiptManager.h
│   ├── PDFGenerator.h
│   └── Utility.h
│
├── data/                   # CSV data files
│   ├── receipts.csv        # Main data file (auto-created)
│   └── backup/             # Backup copies
│
├── pdf/                    # Generated PDF receipts
│   └── reports/            # Generated PDF reports
│
├── assets/                 # Images and templates
│   └── logo/
│
├── tests/                  # Unit tests
│   ├── ReceiptTests.cpp
│   ├── ReceiptManagerTests.cpp
│   └── PDFTests.cpp
│
├── build/                  # Compiled executables
├── libraries/libharu/      # (optional) libharu for PDF
├── docs/                   # Documentation
├── Makefile
├── README.md
└── .gitignore
```

---

## Prerequisites

| Tool    | Minimum Version | Notes                          |
|---------|----------------|-------------------------------|
| g++     | 7.0+           | C++17 support required        |
| make    | 3.81+          | Or use manual g++ commands    |
| VS Code | Any            | Recommended IDE               |

### Install on Windows (MinGW)

1. Download **MSYS2**: https://www.msys2.org/
2. Open MSYS2 terminal and run:
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make
   ```
3. Add `C:\msys64\mingw64\bin` to your system PATH.
4. Verify: `g++ --version` and `make --version`

### Install on Ubuntu / Debian

```bash
sudo apt update
sudo apt install g++ make
```

---

## Building the Project

### Option 1 — Using Make (Recommended)

```bash
# Clone or extract the project
cd KhanTransport

# Build the application
make

# Run the application
make run

# Run all unit tests
make tests

# Clean compiled files
make clean
```

### Option 2 — Manual g++ Command

```bash
cd KhanTransport

g++ -std=c++17 -Wall -Wextra \
    src/main.cpp \
    src/Receipt.cpp \
    src/ReceiptManager.cpp \
    src/PDFGenerator.cpp \
    src/Utility.cpp \
    -Iinclude \
    -o build/transport.exe
```

### Option 3 — VS Code Tasks

Add this to `.vscode/tasks.json`:

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "Build Khan Transport",
      "type": "shell",
      "command": "g++",
      "args": [
        "-std=c++17", "-Wall", "-Wextra",
        "src/main.cpp", "src/Receipt.cpp",
        "src/ReceiptManager.cpp", "src/PDFGenerator.cpp",
        "src/Utility.cpp",
        "-Iinclude",
        "-o", "build/transport.exe"
      ],
      "group": { "kind": "build", "isDefault": true }
    }
  ]
}
```

Press `Ctrl+Shift+B` to build.

---

## Running

```bash
# Windows
build\transport.exe

# Linux / macOS
./build/transport
```

---

## Menu Options

```
┌─────────────────────────────────┐
│        MAIN MENU                │
├─────────────────────────────────┤
│  1. Add Receipt                 │
│  2. Display All Receipts        │
│  3. Search Receipt              │
│  4. Edit Receipt                │
│  5. Delete Receipt              │
│  6. Save to CSV                 │
│  7. Load from CSV               │
│  8. Total Profit Report         │
│  9. Exit                        │
├─────────────────────────────────┤
│  10. Dashboard Report           │
│  11. Transporter-wise Report    │
│  12. Date-wise Report           │
│  13. Compact Table View         │
│  14. Generate PDF (Preview)     │
│  15. Backup Data                │
└─────────────────────────────────┘
```

---

## CSV Format

Data is stored in `data/receipts.csv`:

```
ReceiptNo,Date,Transporter,Advance,Rent,Diesel,Driver
R001,18-06-2026,ABC Logistics,5000.00,15000.00,3000.00,2000.00
R002,19-06-2026,Fast Movers,2000.00,10000.00,2500.00,1500.00
```

- File is **auto-created** if it does not exist
- **Auto-saved** after every add, edit, or delete
- Backup available via menu option 15

---

## Profit Formula

```
Net Profit = Rent - Diesel Cost - Driver Cost
```

Example:
- Rent: Rs. 15,000
- Diesel: Rs. 3,000
- Driver: Rs. 2,000
- **Net Profit = Rs. 10,000**

---

## OOP Concepts Demonstrated

| Concept         | Where                                   |
|-----------------|----------------------------------------|
| Classes         | Receipt, ReceiptManager, PDFGenerator  |
| Encapsulation   | Private members + public getters/setters |
| Constructors    | Default + parameterised in Receipt     |
| Composition     | ReceiptManager owns vector<Receipt>    |
| Inheritance     | TransportPDFGenerator extends PDFGenerator |
| Abstraction     | PDFGenerator abstract base class       |
| Virtual Funcs   | generatePDF(), generateReportPDF()     |
| STL Containers  | std::vector<Receipt>                   |
| File I/O        | fstream for CSV read/write             |
| Namespaces      | Util:: for helper functions            |

---

## Enabling Real PDF Generation (libharu)

1. Download libharu: https://github.com/libharu/libharu/releases
2. Build libharu or copy pre-built files into `libraries/libharu/`
3. In `src/PDFGenerator.cpp`:
   - Uncomment `#include "hpdf.h"`
   - Uncomment the libharu implementation block inside `generatePDF()`
4. Update Makefile to add:
   ```makefile
   CXXFLAGS += -Ilibraries/libharu/include
   LDFLAGS  += -Llibraries/libharu/lib -lhpdf -lpng -lz
   ```

---

## Running Unit Tests

```bash
make tests
```

Individual test targets:
```bash
make test_receipt    # Test Receipt class only
make test_manager    # Test ReceiptManager class
make test_pdf        # Test PDFGenerator class
```

---

## Technologies

- **Language**: C++17
- **Paradigm**: Object-Oriented Programming
- **Storage**: CSV (fstream)
- **PDF (future)**: libharu
- **Compiler**: g++ / MinGW
- **IDE**: VS Code
- **Build**: Make
- **Version Control**: Git

---

## Author

Khan Transport — Receipt Management System  
Built as a freelance business application project.

---

## License

MIT License — see `LICENSE` file.
