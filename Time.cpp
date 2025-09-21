#include "Time.h"
#include <iomanip>
#include <sstream>

// Default constructor -> midnight
Time::Time() : hour(0), minute(0), second(0) {}

// Constructor with validation
Time::Time(int h, int m, int s) {
    if (!setTime(h, m, s)) {
        // If invalid, default to midnight (safe fallback)
        setToMidnight();
    }
}

bool Time::setTime(int h, int m, int s) {
    if (!isValidHour(h) || !isValidMinute(m) || !isValidSecond(s)) {
        return false;
    }
    hour = h;
    minute = m;
    second = s;
    return true;
}

void Time::setToMidnight() {
    hour = 0;
    minute = 0;
    second = 0;
}

std::string Time::to24HourString() const {
    std::ostringstream oss;
    // Always print two digits for hour/minute/second
    oss << std::setw(2) << std::setfill('0') << hour << ':'
        << std::setw(2) << std::setfill('0') << minute << ':'
        << std::setw(2) << std::setfill('0') << second;
    return oss.str();
}

std::string Time::to12HourString() const {
    std::ostringstream oss;
    int displayHour = hour % 12;
    if (displayHour == 0) displayHour = 12; // midnight/noon -> 12
    // Format like " 2:05:09 PM" or "12:00:00 AM"
    oss << std::setw(2) << std::setfill(' ') << displayHour << ':'
        << std::setw(2) << std::setfill('0') << minute << ':'
        << std::setw(2) << std::setfill('0') << second << ' '
        << (hour < 12 ? "AM" : "PM");
    return oss.str();
}
