#ifndef TIME_H
#define TIME_H

#include <string>

class Time {
private:
    int hour;   // 0-23
    int minute; // 0-59
    int second; // 0-59

    // Helper to clamp/validate values internally (used by setTime)
    static bool isValidHour(int h)   { return h >= 0 && h <= 23; }
    static bool isValidMinute(int m) { return m >= 0 && m <= 59; }
    static bool isValidSecond(int s) { return s >= 0 && s <= 59; }

public:
    // Constructors
    Time();                                // default 00:00:00
    Time(int h, int m, int s);             // validated values

    // Set and get
    bool setTime(int h, int m, int s);     // returns true if accepted
    void setToMidnight();                  // helper to reset

    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }

    // String representations
    std::string to24HourString() const;    // e.g., "14:05:09"
    std::string to12HourString() const;    // e.g., " 2:05:09 PM"
};

#endif // TIME_H
