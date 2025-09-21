#ifndef CLOCKAPP_H
#define CLOCKAPP_H

#include "Time.h"

// ClockApp encapsulates user interaction and program flow, keeping main() minimal.
class ClockApp {
private:
    Time currentTime;

    // Show header and both clocks
    void displayClocks() const;

    // Prompt user for a new time string and parse it safely.
    // Accepts formats: "HH:MM", "HH:MM:SS" where HH is 0-23.
    // Returns true if time was successfully set.
    bool promptAndSetTime();

    // Parse time string "HH:MM" or "HH:MM:SS" into integers.
    // Returns true on success.
    static bool parseTimeString(const std::string& input, int &h, int &m, int &s);

public:
    ClockApp();
    void run(); // interactive loop
};

#endif // CLOCKAPP_H
