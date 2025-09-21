#include "ClockApp.h"
#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>

ClockApp::ClockApp() : currentTime() {
    // default 00:00:00
}

// Display both clocks simultaneously
void ClockApp::displayClocks() const {
    std::cout << "\n==== Chada Tech Clocks ====\n";
    std::cout << "24-hour clock : " << currentTime.to24HourString() << '\n';
    std::cout << "12-hour clock : " << currentTime.to12HourString() << '\n';
    std::cout << "===========================\n";
}

// Safely prompt the user to input time and set it if valid
bool ClockApp::promptAndSetTime() {
    std::cout << "Enter time in 24-hour format as HH:MM or HH:MM:SS (e.g., 14:30 or 09:05:07).\n";
    std::cout << "Or enter C to cancel: ";

    std::string input;
    std::getline(std::cin, input);

    // Trim leading/trailing spaces
    auto lpos = input.find_first_not_of(" \t\r\n");
    if (lpos == std::string::npos) return false;
    auto rpos = input.find_last_not_of(" \t\r\n");
    input = input.substr(lpos, rpos - lpos + 1);

    if (input.empty()) return false;

    // Allow cancel
    if (input.size() == 1 && (input[0] == 'C' || input[0] == 'c')) {
        std::cout << "Cancelled.\n";
        return false;
    }

    int h = 0, m = 0, s = 0;
    if (!parseTimeString(input, h, m, s)) {
        std::cout << "Invalid format or out-of-range values. Please try again.\n";
        return false;
    }

    if (!currentTime.setTime(h, m, s)) {
        std::cout << "Time values out of valid ranges (hour 0-23, minute/second 0-59).\n";
        return false;
    }

    std::cout << "Time updated successfully.\n";
    return true;
}

// Parse "HH:MM" or "HH:MM:SS". Return false on any format/parsing error.
bool ClockApp::parseTimeString(const std::string& input, int &h, int &m, int &s) {
    // simple split by ':'; do not accept empty tokens
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream ss(input);
    while (std::getline(ss, token, ':')) {
        if (token.empty()) return false;
        tokens.push_back(token);
    }

    if (tokens.size() < 2 || tokens.size() > 3) return false;

    try {
        // Disallow leading '+' or '-' and non-digit characters
        auto isDigits = [](const std::string &str) {
            for (char c : str) if (!std::isdigit(static_cast<unsigned char>(c))) return false;
            return true;
        };
        if (!isDigits(tokens[0]) || !isDigits(tokens[1])) return false;
        h = std::stoi(tokens[0]);
        m = std::stoi(tokens[1]);
        if (tokens.size() == 3) {
            if (!isDigits(tokens[2])) return false;
            s = std::stoi(tokens[2]);
        } else {
            s = 0;
        }
    } catch (...) {
        return false;
    }

    // Validate ranges explicitly (hour 0-23, minute/second 0-59)
    if (h < 0 || h > 23) return false;
    if (m < 0 || m > 59) return false;
    if (s < 0 || s > 59) return false;

    return true;
}

// Main interactive loop
void ClockApp::run() {
    bool exitRequested = false;
    while (!exitRequested) {
        displayClocks();
        std::cout << "Menu:\n";
        std::cout << "  1) Set time\n";
        std::cout << "  2) Reset to 00:00:00\n";
        std::cout << "  Q) Quit\n";
        std::cout << "Select option: ";

        std::string choice;
        std::getline(std::cin, choice);
        if (choice.empty()) continue;

        char c = choice[0];
        if (c == '1') {
            // set time
            promptAndSetTime();
        } else if (c == '2') {
            currentTime.setTime(0, 0, 0);
            std::cout << "Time reset to 00:00:00.\n";
        } else if (c == 'Q' || c == 'q') {
            exitRequested = true;
        } else {
            std::cout << "Unknown choice. Please try again.\n";
        }
    }

    std::cout << "Exiting Chada Tech Clocks. Goodbye.\n";
}
