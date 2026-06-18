// ============================================================
//  Utility.h
//  Khan Transport Receipt Management System
//  Shared helper functions used across the application.
// ============================================================

#ifndef UTILITY_H
#define UTILITY_H

#include <string>

// ============================================================
//  Namespace: Util
//  Groups all helper functions to avoid name collisions.
// ============================================================
namespace Util {

    // ----------------------------------------------------------
    //  Console / Display Helpers
    // ----------------------------------------------------------

    // Clear the terminal screen (Windows & Unix)
    void clearScreen();

    // Print a full-width banner with the company name
    void printBanner();

    // Print a section separator line
    void printSeparator(char ch = '=', int width = 50);

    // Print a centred title within a separator
    void printTitle(const std::string& title, int width = 50);

    // Pause and wait for the user to press ENTER
    void pauseAndContinue();

    // ----------------------------------------------------------
    //  Input Validation
    // ----------------------------------------------------------

    // Validate date format DD-MM-YYYY (basic check)
    bool isValidDate(const std::string& date);

    // Validate that a receipt number follows pattern R + digits
    bool isValidReceiptNo(const std::string& no);

    // ----------------------------------------------------------
    //  Date / Time
    // ----------------------------------------------------------

    // Returns today's date as a DD-MM-YYYY string
    std::string todayDate();

    // ----------------------------------------------------------
    //  String Utilities
    // ----------------------------------------------------------

    // Convert string to uppercase
    std::string toUpper(const std::string& s);

    // Left-pad a string to a minimum width
    std::string padLeft(const std::string& s, int width, char fill = ' ');

    // Right-pad a string to a minimum width
    std::string padRight(const std::string& s, int width, char fill = ' ');

} // namespace Util

#endif // UTILITY_H
