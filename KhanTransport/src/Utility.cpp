// ============================================================
//  Utility.cpp
//  Khan Transport Receipt Management System
//  Implementation of shared helper functions.
// ============================================================

#include "../include/Utility.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <limits>

namespace Util {

// ============================================================
//  Console Helpers
// ============================================================

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printBanner() {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════╗\n";
    std::cout << "  ║          K H A N   T R A N S P O R T        ║\n";
    std::cout << "  ║        Receipt Management System v1.0        ║\n";
    std::cout << "  ╚══════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void printSeparator(char ch, int width) {
    std::cout << "  " << std::string(width, ch) << "\n";
}

void printTitle(const std::string& title, int width) {
    printSeparator('=', width);

    int padding = (width - static_cast<int>(title.length())) / 2;
    if (padding < 0) padding = 0;

    std::cout << "  " << std::string(padding, ' ') << title << "\n";
    printSeparator('=', width);
}

void pauseAndContinue() {
    std::cout << "\n  Press ENTER to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ============================================================
//  Input Validation
// ============================================================

bool isValidDate(const std::string& date) {
    // Expects DD-MM-YYYY format
    if (date.length() != 10) return false;
    if (date[2] != '-' || date[5] != '-') return false;

    try {
        int day   = std::stoi(date.substr(0, 2));
        int month = std::stoi(date.substr(3, 2));
        int year  = std::stoi(date.substr(6, 4));

        if (day   < 1 || day   > 31)   return false;
        if (month < 1 || month > 12)   return false;
        if (year  < 2000 || year > 2100) return false;
    } catch (...) {
        return false;
    }

    return true;
}

bool isValidReceiptNo(const std::string& no) {
    if (no.empty() || no[0] != 'R') return false;
    if (no.length() < 2) return false;

    for (size_t i = 1; i < no.length(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(no[i]))) return false;
    }
    return true;
}

// ============================================================
//  Date / Time
// ============================================================

std::string todayDate() {
    std::time_t now = std::time(nullptr);
    std::tm* tm_info = std::localtime(&now);

    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << tm_info->tm_mday << "-"
        << std::setw(2) << std::setfill('0') << (tm_info->tm_mon + 1) << "-"
        << (tm_info->tm_year + 1900);
    return oss.str();
}

// ============================================================
//  String Utilities
// ============================================================

std::string toUpper(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
}

std::string padLeft(const std::string& s, int width, char fill) {
    if (static_cast<int>(s.length()) >= width) return s;
    return std::string(width - s.length(), fill) + s;
}

std::string padRight(const std::string& s, int width, char fill) {
    if (static_cast<int>(s.length()) >= width) return s;
    return s + std::string(width - s.length(), fill);
}

} // namespace Util
