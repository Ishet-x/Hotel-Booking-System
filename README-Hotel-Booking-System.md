# Hotel Booking Management System

A beginner-friendly, console-based hotel booking application written in
C++. The program demonstrates object-oriented programming and file
handling by allowing hotel staff to manage room reservations.

## Features

-   Display the hotel's rooms, room types, and nightly prices.
-   Create a room reservation for a guest.
-   Check room availability for the requested dates.
-   Calculate the total booking cost based on the number of nights.
-   View all reservations.
-   Search for a reservation using its booking ID.
-   Cancel an active reservation.
-   Save reservation records to a text file so they remain available
    after the program closes.

## Technologies and C++ Concepts

-   C++
-   Classes, objects, constructors, and member functions
-   Structures
-   Vectors
-   File input and output (`ifstream` and `ofstream`)
-   Loops and conditional statements
-   Basic input validation
-   Date calculations using the C++ time library

## Files

-   `hotel.cpp` --- main C++ source code.
-   `hotel_bookings.txt` --- created by the program to store reservation
    records.

The data file is created automatically when the program saves its first
booking. Keep it in the same working directory as the executable so the
program can load saved reservations.

## How to Compile and Run

You need a C++ compiler that supports C++11 or later, such as GCC.

Compile:

``` bash
g++ -std=c++11 hotel.cpp -o hotel
```

Run on Windows:

``` bash
hotel.exe
```

Run on Linux or macOS:

``` bash
./hotel
```

## How to Use

1.  Run the program.
2.  Choose an option from the main menu.
3.  Display rooms to see the available room numbers and nightly prices.
4.  Enter guest details and valid check-in/check-out dates to make a
    reservation.
5.  Use the booking ID to search for or cancel a reservation.

Dates must be entered in `YYYY-MM-DD` format, for example `2026-12-20`.

## Notes and Limitations

-   The sample hotel has six predefined rooms.
-   Room prices are example values in US dollars.
-   The program uses a simple text file for local storage; it does not
    use a database.
-   It does not process real payments or verify guest identity.
-   Date handling is intended for a beginner project and is not a
    complete hotel booking or calendar system.
