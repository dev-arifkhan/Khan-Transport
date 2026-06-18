// ============================================================
//  PDFGenerator.cpp
//  Khan Transport Receipt Management System
//
//  Implementation of PDFGenerator (base) and
//  TransportPDFGenerator (concrete stub).
//
//  TO ENABLE REAL PDF GENERATION:
//  1. Install libharu:  https://github.com/libharu/libharu
//  2. Copy libharu headers to libraries/libharu/include/
//  3. Copy libharu .a/.dll to libraries/libharu/lib/
//  4. Uncomment the #include and hpdf_* code below.
//  5. In Makefile add: -Ilibraries/libharu/include
//                      -Llibraries/libharu/lib -lhpdf -lpng -lz
// ============================================================

#include "../include/PDFGenerator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

// Uncomment when libharu is available:
// #include "hpdf.h"

// ============================================================
//  PDFGenerator (Base Class)
// ============================================================

PDFGenerator::PDFGenerator(const std::string& outputDir)
    : outputDirectory(outputDir)
{}

std::string PDFGenerator::getPDFPath(const std::string& receiptNo) const {
    return outputDirectory + "receipt_" + receiptNo + ".pdf";
}

std::string PDFGenerator::getReportPath(const std::string& reportName) const {
    return outputDirectory + "reports/" + reportName + ".pdf";
}

void PDFGenerator::setOutputDirectory(const std::string& dir) {
    outputDirectory = dir;
}

std::string PDFGenerator::getOutputDirectory() const {
    return outputDirectory;
}

// ============================================================
//  TransportPDFGenerator (Concrete Class)
// ============================================================

TransportPDFGenerator::TransportPDFGenerator(const std::string& outputDir,
                                             const std::string& company,
                                             const std::string& logo)
    : PDFGenerator(outputDir),
      companyName(company),
      logoPath(logo)
{}

// ============================================================
//  generatePDF — stub implementation
//  When libharu is integrated, replace this body with
//  real HPDF_New / HPDF_AddPage / HPDF_Page_ShowText calls.
// ============================================================
std::string TransportPDFGenerator::generatePDF(const Receipt& receipt) {

    std::string pdfPath = getPDFPath(receipt.getReceiptNo());

    // --- STUB: write a .txt placeholder so the path exists ---
    // In production this would be a real binary PDF.
    std::string stubPath = pdfPath + ".stub.txt";
    std::ofstream out(stubPath);
    if (out.is_open()) {
        out << "PDF STUB — Khan Transport\n";
        out << "Receipt No : " << receipt.getReceiptNo()       << "\n";
        out << "Date       : " << receipt.getDate()            << "\n";
        out << "Transporter: " << receipt.getTransporterName() << "\n";
        out << "Rent       : " << receipt.getRent()            << "\n";
        out << "Diesel     : " << receipt.getDieselCost()      << "\n";
        out << "Driver     : " << receipt.getDriverCost()      << "\n";
        out << "Net Profit : " << receipt.calculateProfit()    << "\n";
        out << "\n[libharu PDF generation will produce a real PDF here]\n";
        out.close();
    }
    // --- END STUB ---

    /* ---- LIBHARU IMPLEMENTATION (uncomment when ready) --------

    HPDF_Doc pdf = HPDF_New(nullptr, nullptr);
    if (!pdf) return "";

    HPDF_Page page = HPDF_AddPage(pdf);
    HPDF_Page_SetSize(page, HPDF_PAGE_SIZE_A4, HPDF_PAGE_PORTRAIT);

    HPDF_Font font = HPDF_GetFont(pdf, "Helvetica-Bold", nullptr);
    HPDF_Page_SetFontAndSize(page, font, 16);

    float yPos = HPDF_Page_GetHeight(page) - 50;

    // Company header
    HPDF_Page_BeginText(page);
    HPDF_Page_MoveTextPos(page, 200, yPos);
    HPDF_Page_ShowText(page, companyName.c_str());
    HPDF_Page_EndText(page);

    // Receipt fields
    font = HPDF_GetFont(pdf, "Helvetica", nullptr);
    HPDF_Page_SetFontAndSize(page, font, 12);
    yPos -= 40;

    auto writeRow = [&](const char* label, const std::string& value) {
        HPDF_Page_BeginText(page);
        HPDF_Page_MoveTextPos(page, 50, yPos);
        HPDF_Page_ShowText(page, label);
        HPDF_Page_MoveTextPos(page, 150, 0);
        HPDF_Page_ShowText(page, value.c_str());
        HPDF_Page_EndText(page);
        yPos -= 25;
    };

    writeRow("Receipt No :", receipt.getReceiptNo());
    writeRow("Date       :", receipt.getDate());
    writeRow("Transporter:", receipt.getTransporterName());
    writeRow("Rent    Rs.:", std::to_string((int)receipt.getRent()));
    writeRow("Diesel  Rs.:", std::to_string((int)receipt.getDieselCost()));
    writeRow("Driver  Rs.:", std::to_string((int)receipt.getDriverCost()));
    writeRow("Profit  Rs.:", std::to_string((int)receipt.calculateProfit()));

    HPDF_SaveToFile(pdf, pdfPath.c_str());
    HPDF_Free(pdf);

    ---- END LIBHARU ------------------------------------------ */

    std::cout << "\n  [PDF] Stub written: " << stubPath << "\n";
    std::cout << "  [PDF] Real PDF path will be: " << pdfPath << "\n";
    std::cout << "  [PDF] Integrate libharu to enable actual PDF output.\n";

    return pdfPath;
}

// ============================================================
//  generateReportPDF — stub implementation
// ============================================================
std::string TransportPDFGenerator::generateReportPDF(
        const std::vector<Receipt>& receipts,
        const std::string& title)
{
    std::string reportPath = getReportPath(title);
    std::string stubPath   = reportPath + ".stub.txt";

    std::ofstream out(stubPath);
    if (out.is_open()) {
        out << "PDF REPORT STUB — " << companyName << "\n";
        out << "Report     : " << title << "\n";
        out << "Total Rows : " << receipts.size() << "\n\n";

        double totalProfit = 0;
        for (const auto& r : receipts) {
            out << r.getReceiptNo() << "  " << r.getTransporterName()
                << "  Rs." << r.calculateProfit() << "\n";
            totalProfit += r.calculateProfit();
        }
        out << "\nNet Profit: Rs." << totalProfit << "\n";
        out.close();
    }

    std::cout << "\n  [PDF] Report stub written: " << stubPath << "\n";
    return reportPath;
}

// ============================================================
//  previewReceiptContent — ASCII preview of the receipt
//  Shows what the PDF will contain without any library.
// ============================================================
void TransportPDFGenerator::previewReceiptContent(const Receipt& receipt) const {
    std::cout << "\n  ---- PDF Content Preview ----\n";
    std::cout << "  Company   : " << companyName              << "\n";
    std::cout << "  Logo      : " << logoPath                 << "\n";
    std::cout << "  Receipt   : " << receipt.getReceiptNo()   << "\n";
    std::cout << "  Date      : " << receipt.getDate()        << "\n";
    std::cout << "  Transporter: " << receipt.getTransporterName() << "\n";
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "  Advance   : Rs. " << receipt.getAdvance()    << "\n";
    std::cout << "  Rent      : Rs. " << receipt.getRent()       << "\n";
    std::cout << "  Diesel    : Rs. " << receipt.getDieselCost() << "\n";
    std::cout << "  Driver    : Rs. " << receipt.getDriverCost() << "\n";
    std::cout << "  Net Profit: Rs. " << receipt.calculateProfit() << "\n";
    std::cout << "  -----------------------------\n";
    std::cout << "  Output path: " << getPDFPath(receipt.getReceiptNo()) << "\n";
}
