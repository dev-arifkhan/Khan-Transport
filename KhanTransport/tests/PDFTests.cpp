// ============================================================
//  PDFTests.cpp
//  Khan Transport Receipt Management System
//  Tests for PDFGenerator and TransportPDFGenerator.
//
//  Compile & run:
//    g++ -std=c++17 -Wall -o build/test_pdf \
//        tests/PDFTests.cpp \
//        src/Receipt.cpp src/PDFGenerator.cpp -Iinclude
//    ./build/test_pdf
// ============================================================

#include "../include/PDFGenerator.h"
#include "../include/Receipt.h"
#include <iostream>
#include <fstream>
#include <cstdio>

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

// ============================================================
//  Tests
// ============================================================

void test_GetPDFPath() {
    std::cout << "\n-- test_GetPDFPath --\n";
    TransportPDFGenerator gen("pdf/");
    std::string path = gen.getPDFPath("R001");
    CHECK(path == "pdf/receipt_R001.pdf", "PDF path is correct");
}

void test_GetReportPath() {
    std::cout << "\n-- test_GetReportPath --\n";
    TransportPDFGenerator gen("pdf/");
    std::string path = gen.getReportPath("monthly");
    CHECK(path == "pdf/reports/monthly.pdf", "Report path is correct");
}

void test_SetOutputDirectory() {
    std::cout << "\n-- test_SetOutputDirectory --\n";
    TransportPDFGenerator gen("pdf/");
    gen.setOutputDirectory("output/");
    CHECK(gen.getOutputDirectory() == "output/", "Output directory updated");
}

void test_GeneratePDFStub() {
    std::cout << "\n-- test_GeneratePDFStub --\n";
    // Use build/ as output so no real pdf/ dir is needed
    TransportPDFGenerator gen("build/");
    Receipt r("R001", "18-06-2026", "ABC Logistics", 5000, 15000, 3000, 2000);

    std::string path = gen.generatePDF(r);
    CHECK(!path.empty(), "generatePDF returns non-empty path");

    // Stub creates a .stub.txt file
    std::string stubPath = path + ".stub.txt";
    std::ifstream f(stubPath);
    CHECK(f.is_open(), "Stub file created by generatePDF");
    f.close();

    // Cleanup
    std::remove(stubPath.c_str());
}

void test_PreviewReceiptContent() {
    std::cout << "\n-- test_PreviewReceiptContent --\n";
    // Smoke test — just verifies no crash
    TransportPDFGenerator gen("pdf/");
    Receipt r("R001", "18-06-2026", "ABC Logistics", 5000, 15000, 3000, 2000);
    gen.previewReceiptContent(r);
    CHECK(true, "previewReceiptContent runs without crash");
}

// ============================================================
//  main
// ============================================================
int main() {
    std::cout << "\n====== PDF GENERATOR TESTS — KHAN TRANSPORT ======\n";

    test_GetPDFPath();
    test_GetReportPath();
    test_SetOutputDirectory();
    test_GeneratePDFStub();
    test_PreviewReceiptContent();

    std::cout << "\n==================================================\n";
    std::cout << "  Results: " << testsPassed << " passed, "
              << testsFailed << " failed.\n";

    return testsFailed > 0 ? 1 : 0;
}
