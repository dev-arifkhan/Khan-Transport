# ============================================================
#  Makefile — Khan Transport Receipt Management System
#  Works with MinGW (Windows) and g++ (Linux/macOS).
#
#  Usage:
#    make            — build the main application
#    make tests      — build and run all unit tests
#    make clean      — remove compiled files
#    make run        — build and run the application
# ============================================================

# --- Compiler & flags ---
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude

# --- Directories ---
SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build
OBJ_DIR   := $(BUILD_DIR)/object_files
TEST_DIR  := tests
DATA_DIR  := data
PDF_DIR   := pdf

# --- Source files ---
SOURCES := $(SRC_DIR)/Receipt.cpp      \
           $(SRC_DIR)/ReceiptManager.cpp \
           $(SRC_DIR)/PDFGenerator.cpp  \
           $(SRC_DIR)/Utility.cpp

MAIN_SRC := $(SRC_DIR)/main.cpp

# --- Object files ---
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# --- Output executable ---
ifeq ($(OS), Windows_NT)
    TARGET := $(BUILD_DIR)/transport.exe
else
    TARGET := $(BUILD_DIR)/transport
endif

# ============================================================
#  Default target: build the main application
# ============================================================
all: directories $(TARGET)

$(TARGET): $(OBJECTS) $(OBJ_DIR)/main.o
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo ""
	@echo "  ✔ Build successful: $@"
	@echo "  Run with: $(TARGET)"

# Compile each .cpp into a .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ============================================================
#  Create required directories (including data/)
# ============================================================
directories:
ifeq ($(OS), Windows_NT)
	@if not exist "$(BUILD_DIR)"              mkdir "$(BUILD_DIR)"
	@if not exist "$(OBJ_DIR)"               mkdir "$(OBJ_DIR)"
	@if not exist "$(DATA_DIR)"              mkdir "$(DATA_DIR)"
	@if not exist "$(DATA_DIR)\backup"       mkdir "$(DATA_DIR)\backup"
	@if not exist "$(PDF_DIR)"               mkdir "$(PDF_DIR)"
	@if not exist "$(PDF_DIR)\reports"       mkdir "$(PDF_DIR)\reports"
	@if not exist "assets\logo"              mkdir "assets\logo"
else
	@mkdir -p $(BUILD_DIR) $(OBJ_DIR)
	@mkdir -p $(DATA_DIR)/backup
	@mkdir -p $(PDF_DIR)/reports
	@mkdir -p assets/logo
endif

# ============================================================
#  Run the application
# ============================================================
run: all
	$(TARGET)

# ============================================================
#  Unit Tests
# ============================================================

TEST_RECEIPT_BIN  := $(BUILD_DIR)/test_receipt
TEST_MANAGER_BIN  := $(BUILD_DIR)/test_manager
TEST_PDF_BIN      := $(BUILD_DIR)/test_pdf

ifeq ($(OS), Windows_NT)
    TEST_RECEIPT_BIN  := $(BUILD_DIR)/test_receipt.exe
    TEST_MANAGER_BIN  := $(BUILD_DIR)/test_manager.exe
    TEST_PDF_BIN      := $(BUILD_DIR)/test_pdf.exe
endif

tests: directories test_receipt test_manager test_pdf
	@echo ""
	@echo "  All tests compiled."
	$(TEST_RECEIPT_BIN)
	$(TEST_MANAGER_BIN)
	$(TEST_PDF_BIN)

test_receipt: $(OBJ_DIR)/Receipt.o
	$(CXX) $(CXXFLAGS) -o $(TEST_RECEIPT_BIN) \
	    $(TEST_DIR)/ReceiptTests.cpp $(OBJ_DIR)/Receipt.o

test_manager: $(OBJ_DIR)/Receipt.o $(OBJ_DIR)/ReceiptManager.o $(OBJ_DIR)/Utility.o
	$(CXX) $(CXXFLAGS) -o $(TEST_MANAGER_BIN) \
	    $(TEST_DIR)/ReceiptManagerTests.cpp \
	    $(OBJ_DIR)/Receipt.o $(OBJ_DIR)/ReceiptManager.o $(OBJ_DIR)/Utility.o

test_pdf: $(OBJ_DIR)/Receipt.o $(OBJ_DIR)/PDFGenerator.o
	$(CXX) $(CXXFLAGS) -o $(TEST_PDF_BIN) \
	    $(TEST_DIR)/PDFTests.cpp \
	    $(OBJ_DIR)/Receipt.o $(OBJ_DIR)/PDFGenerator.o

# ============================================================
#  Clean
# ============================================================
clean:
ifeq ($(OS), Windows_NT)
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
	@echo Cleaned.
else
	@rm -rf $(BUILD_DIR)
	@echo "  Cleaned build directory."
endif

.PHONY: all run tests test_receipt test_manager test_pdf clean directories
