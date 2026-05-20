===============================================================================
                     TRAIN TICKET RESERVATION SYSTEM
                           C Programming Project
===============================================================================

PROJECT OVERVIEW:
-----------------
This is a console-based Train Ticket Reservation System developed in C language.
The system simulates real-world ticket booking operations with features like
booking, cancellation, searching, and persistent data storage.

FEATURES:
---------
1. Ticket Booking:
   - View available trains with seat counts
   - Select train and enter passenger details
   - Automatic seat allocation
   - Fare calculation: Fare = 500 + (Distance × 2)
   - Unique ticket number generation

2. Ticket Cancellation:
   - Cancel by ticket number
   - Automatic seat restoration
   - Partial refund (75% of fare)
   - Status update in database

3. Search Functionality:
   - Search tickets by passenger name
   - View booking details
   - See ticket status (Booked/Cancelled)

4. Data Management:
   - File-based persistent storage
   - Data loaded on startup
   - Data saved on exit
   - Structured text format

5. Additional Features:
   - View all tickets
   - View available trains
   - User-friendly menu system
   - Input validation
   - Error handling

DATA STRUCTURES:
----------------
1. Train Structure:
   - trainNo (int)
   - trainName (char[40])
   - source (char[20])
   - destination (char[20])
   - distance (int)
   - availableSeats (int)

2. Ticket Structure:
   - ticketNo (int)
   - trainNo (int)
   - passengerName (char[30])
   - age (int)
   - gender (char)
   - seatNo (int)
   - fare (float)
   - status (int) - 1=Booked, 0=Cancelled

FILE FORMAT:
------------
Data is stored in "TicketInfo.txt" with the following format:

First line: TICKET_COUNT=<count> NEXT_TICKET=<next_ticket_number>
Subsequent lines: <ticketNo>|<trainNo>|<passengerName>|<age>|<gender>|<seatNo>|<fare>|<status>

Example:
TICKET_COUNT=2 NEXT_TICKET=1003
1001|101|John Doe|25|M|1|3300.00|1
1002|102|Jane Smith|30|F|2|1900.00|1

PRE-DEFINED TRAINS:
-------------------
1. 101 - Rajdhani Express (Delhi to Mumbai) - 1400 km - 50 seats
2. 102 - Shatabdi Express (Chennai to Bangalore) - 350 km - 40 seats
3. 103 - Duronto Express (Kolkata to Delhi) - 1500 km - 60 seats
4. 104 - Garib Rath (Mumbai to Chennai) - 1300 km - 70 seats
5. 105 - Tejas Express (Delhi to Lucknow) - 500 km - 45 seats

FARE CALCULATION FORMULA:
-------------------------
Fare = Base Fare + (Distance × Fare per km)
Where:
  Base Fare = Rs. 500
  Fare per km = Rs. 2

Example: Delhi to Mumbai (1400 km)
Fare = 500 + (1400 × 2) = Rs. 3300

REFUND POLICY:
--------------
Cancelled tickets receive 75% refund of the original fare.

SYSTEM REQUIREMENTS:
--------------------
- Hardware: Standard computer with minimum 512MB RAM, 10MB free disk space
- Software: Windows/Linux/MacOS with GCC or any C compiler

HOW TO USE:
-----------
1. Compile the program using GCC (see compile_instructions.txt)
2. Run the executable
3. Use the menu system to:
   a. Book tickets (Option 1)
   b. Cancel tickets (Option 2)
   c. Search tickets (Option 3)
   d. View all tickets (Option 4)
   e. View available trains (Option 5)
   f. Exit system (Option 6)

PROJECT STRUCTURE:
------------------
train_ticket_system.c - Main source code
TicketInfo.txt       - Data storage file (auto-generated)
README.txt          - This documentation file

FUNCTIONS IMPLEMENTED:
----------------------
- main()              - Program entry point
- initializeTrains()  - Initialize train data
- loadFromFile()      - Load data from file
- saveToFile()        - Save data to file
- displayMainMenu()   - Show main menu
- bookTicket()        - Handle ticket booking
- cancelTicket()      - Handle ticket cancellation
- searchTicketByName() - Search tickets by name
- displayAllTickets() - Display all tickets
- displayAvailableTrains() - Show available trains
- updateTrainSeats()  - Update seat count
- calculateFare()     - Calculate ticket fare

ERROR HANDLING:
---------------
- Invalid input validation
- File operation errors
- Seat availability checks
- Ticket existence verification

FUTURE ENHANCEMENTS:
--------------------
1. Online payment integration
2. Email/SMS notifications
3. Database integration (MySQL/SQLite)
4. Graphical User Interface (GUI)
5. Web interface
6. Mobile application
7. Multiple user accounts
8. Admin panel
9. Report generation
10. Advanced search filters

LEARNING OUTCOMES:
------------------
1. C programming proficiency
2. File handling techniques
3. Data structure implementation
4. Problem-solving skills
5. Project management
6. User interface design
7. Error handling
8. Modular programming

AUTHOR INFORMATION:
-------------------
This project was developed as an academic exercise for learning
C programming concepts in a practical, real-world application.

DATE: 2023
VERSION: 1.0

===============================================================================