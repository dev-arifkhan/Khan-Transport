// ============================================================
//  PDFGenerator.h
//  Khan Transport Receipt Management System
//
//  Abstract base class for PDF generation.
//  Demonstrates: Abstraction, Inheritance, Virtual Functions.
//
//  Architecture Note:
//  The concrete class TransportPDFGenerator is a placeholder
//  today. When libharu (http://libharu.org) is linked, replace
//  the stub body in PDFGenerator.cpp with real hpdf_* calls.
// ============================================================

#ifndef PDFGENERATOR_H
#define PDFGENERATOR_H

#include "Receipt.h"
#include <string>
#include <vector>

// ============================================================
//  ABSTRACT BASE CLASS: PDFGenerator
//  Any class that wants to generate PDFs must inherit this
//  and implement generatePDF().
// ============================================================
class PDFGenerator {
protected:
    std::string outputDirectory; // e.g. "pdf/"

public:
    // Constructor
    explicit PDFGenerator(const std::string& outputDir = "pdf/");

    // Virtual destructor — essential for polymorphic base classes
    virtual ~PDFGenerator() = default;

    // ----------------------------------------------------------
    //  Pure Virtual Interface
    //  Subclasses MUST override these.
    // ----------------------------------------------------------

    // Generate a PDF for a single receipt
    // Returns the path to the generated file, or "" on failure
    virtual std::string generatePDF(const Receipt& receipt) = 0;

    // Generate a summary report PDF for multiple receipts
    virtual std::string generateReportPDF(const std::vector<Receipt>& receipts,
                                          const std::string& title) = 0;

    // ----------------------------------------------------------
    //  Non-virtual helpers (shared by all subclasses)
    // ----------------------------------------------------------

    // Returns the expected filename for a receipt PDF
    std::string getPDFPath(const std::string& receiptNo) const;

    // Returns the expected filename for a report PDF
    std::string getReportPath(const std::string& reportName) const;

    // Sets a new output directory
    void setOutputDirectory(const std::string& dir);
    std::string getOutputDirectory() const;
};

// ============================================================
//  CONCRETE CLASS: TransportPDFGenerator
//  Khan Transport–specific PDF generator.
//
//  Current state : stub — prints a placeholder message.
//  Future state  : integrate libharu to produce real PDFs.
// ============================================================
class TransportPDFGenerator : public PDFGenerator {
private:
    std::string companyName; // printed as header in the PDF
    std::string logoPath;    // path to logo image (for libharu later)

public:
    // Constructor
    explicit TransportPDFGenerator(const std::string& outputDir   = "pdf/",
                                   const std::string& companyName = "KHAN TRANSPORT",
                                   const std::string& logoPath    = "assets/logo/logo.png");

    // ----------------------------------------------------------
    //  Overrides
    // ----------------------------------------------------------
    std::string generatePDF(const Receipt& receipt) override;

    std::string generateReportPDF(const std::vector<Receipt>& receipts,
                                  const std::string& title)    override;

    // ----------------------------------------------------------
    //  Extra Transport-specific helpers
    // ----------------------------------------------------------

    // Simulate what a real PDF would contain (ASCII preview)
    void previewReceiptContent(const Receipt& receipt) const;
};

#endif // PDFGENERATOR_H
