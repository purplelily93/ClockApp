# ClockApp
ChadaClock App

# Chada Tech Clocks Project

## Overview
This project was developed as part of the **Chada Tech junior developer interview coding test**.  
The goal was to create a C++ program that displays **two clocks simultaneously**:
- A **24-hour (ISO 8601) clock**
- A **12-hour AM/PM clock**

The program allows the user to:
- View both clocks at the same time
- Set a custom time (with input validation)
- Reset the time to midnight (`00:00:00`)
- Exit the program gracefully

This is a simulation — the program does not need to tick in real time or use the system clock.

---

## Features
- **Object-Oriented Design (OOP)**:
  - `Time` class encapsulates time storage, validation, and formatting.
  - `ClockApp` class handles user interaction and program flow.
- **Input Safety**:
  - Users enter time as `HH:MM` or `HH:MM:SS` in 24-hour format.
  - Input is validated (hour 0–23, minute/second 0–59).
- **Clear, Modular Code**:
  - `main()` is minimal — just runs `ClockApp`.
  - Classes and functions are split into headers (`.h`) and implementations (`.cpp`).
- **Readable Output**:
  - Displays both clocks in a clean, easy-to-read format.

---

## File Structure
