/*******************************************************************************
 * TRAIN TICKET RESERVATION SYSTEM
 * File: train_ticket_system.c
 * Description: Console-based train ticket booking system in C
 * Author: Student Project
 * Date: 2023
 * Version: 1.0
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============================
// CONSTANTS
// ============================
#define MAX_TRAINS 10
#define MAX_TICKETS 100
#define BASE_FARE 500
#define FARE_PER_KM 2
#define REFUND_PERCENTAGE 75
#define DATA_FILE "TicketInfo.txt"

// ============================
// DATA STRUCTURES
// ============================
typedef struct {
    int trainNo;
    char trainName[40];
    char source[20];
    char destination[20];
    int distance;
    int availableSeats;
} Train;

typedef struct {
    int ticketNo;
    int trainNo;
    char passengerName[30];
    int age;
    char gender;
    int seatNo;
    float fare;
    int status; // 1 = Booked, 0 = Cancelled
} Ticket;

// ============================
// GLOBAL VARIABLES
// ============================
Train trains[MAX_TRAINS];
Ticket tickets[MAX_TICKETS];
int trainCount = 0;
int ticketCount = 0;
int nextTicketNo = 1001;

// ============================
// FUNCTION PROTOTYPES
// ============================
void initializeTrains();
void loadFromFile();
void saveToFile();
void displayMainMenu();
void bookTicket();
void cancelTicket();
void searchTicketByName();
void displayAllTickets();
void displayAvailableTrains();
void updateTrainSeats(int trainNo, int change);
void clearInputBuffer();
int validateIntegerInput();
float calculateFare(int distance);
void printHeader();
void printFooter();

// ============================
// INITIALIZATION FUNCTIONS
// ============================
void initializeTrains() {
    // Predefined train data
    trains[0] = (Train){101, "Rajdhani Express", "Delhi", "Mumbai", 1400, 50};
    trains[1] = (Train){102, "Shatabdi Express", "Chennai", "Bangalore", 350, 40};
    trains[2] = (Train){103, "Duronto Express", "Kolkata", "Delhi", 1500, 60};
    trains[3] = (Train){104, "Garib Rath", "Mumbai", "Chennai", 1300, 70};
    trains[4] = (Train){105, "Tejas Express", "Delhi", "Lucknow", 500, 45};
    trainCount = 5;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int validateIntegerInput() {
    int value;
    while (scanf("%d", &value) != 1) {
        printf("Invalid input! Please enter a number: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    return value;
}

// ============================
// FILE MANAGEMENT FUNCTIONS
// ============================
void loadFromFile() {
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        printf("No existing data found. Starting fresh system.\n");
        return;
    }

    // Read header line
    if (fscanf(file, "TICKET_COUNT=%d NEXT_TICKET=%d\n", &ticketCount, &nextTicketNo) != 2) {
        printf("Error reading data file header.\n");
        fclose(file);
        return;
    }

    // Read ticket data
    for (int i = 0; i < ticketCount; i++) {
        if (fscanf(file, "%d|%d|%29[^|]|%d|%c|%d|%f|%d\n",
               &tickets[i].ticketNo,
               &tickets[i].trainNo,
               tickets[i].passengerName,
               &tickets[i].age,
               &tickets[i].gender,
               &tickets[i].seatNo,
               &tickets[i].fare,
               &tickets[i].status) != 8) {
            printf("Error reading ticket data at line %d.\n", i+1);
            break;
        }
    }
    
    fclose(file);
    printf("System data loaded successfully from %s.\n", DATA_FILE);
}

void saveToFile() {
    FILE *file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("Error: Cannot save data to file.\n");
        return;
    }

    // Write header line
    fprintf(file, "TICKET_COUNT=%d NEXT_TICKET=%d\n", ticketCount, nextTicketNo);
    
    // Write ticket data
    for (int i = 0; i < ticketCount; i++) {
        fprintf(file, "%d|%d|%s|%d|%c|%d|%.2f|%d\n",
                tickets[i].ticketNo,
                tickets[i].trainNo,
                tickets[i].passengerName,
                tickets[i].age,
                tickets[i].gender,
                tickets[i].seatNo,
                tickets[i].fare,
                tickets[i].status);
    }
    
    fclose(file);
    printf("System data saved successfully to %s.\n", DATA_FILE);
}

// ============================
// UTILITY FUNCTIONS
// ============================
float calculateFare(int distance) {
    return BASE_FARE + (distance * FARE_PER_KM);
}

void printHeader() {
    printf("\n================================================\n");
}

void printFooter() {
    printf("================================================\n");
}

void updateTrainSeats(int trainNo, int change) {
    for (int i = 0; i < trainCount; i++) {
        if (trains[i].trainNo == trainNo) {
            trains[i].availableSeats += change;
            if (trains[i].availableSeats < 0) trains[i].availableSeats = 0;
            break;
        }
    }
}

// ============================
// DISPLAY FUNCTIONS
// ============================
void displayAvailableTrains() {
    printHeader();
    printf("               AVAILABLE TRAINS\n");
    printHeader();
    printf("Train No  Train Name           Source    Destination  Distance  Seats\n");
    printf("--------  -------------------  --------  -----------  --------  -----\n");
    
    for (int i = 0; i < trainCount; i++) {
        printf("%-9d %-20s %-9s %-12s %-9d %-5d\n",
               trains[i].trainNo,
               trains[i].trainName,
               trains[i].source,
               trains[i].destination,
               trains[i].distance,
               trains[i].availableSeats);
    }
    printf("\n");
}

void displayMainMenu() {
    printHeader();
    printf("      TRAIN TICKET RESERVATION SYSTEM\n");
    printHeader();
    printf("1. Book a New Ticket\n");
    printf("2. Cancel an Existing Ticket\n");
    printf("3. Search Ticket by Passenger Name\n");
    printf("4. Display All Tickets\n");
    printf("5. View Available Trains\n");
    printf("6. Exit System\n");
    printHeader();
    printf("Enter your choice (1-6): ");
}

// ============================
// TICKET OPERATIONS
// ============================
void bookTicket() {
    printHeader();
    printf("              BOOK NEW TICKET\n");
    printHeader();
    
    displayAvailableTrains();
    
    printf("Enter Train Number: ");
    int trainChoice = validateIntegerInput();
    
    int trainIndex = -1;
    for (int i = 0; i < trainCount; i++) {
        if (trains[i].trainNo == trainChoice) {
            trainIndex = i;
            break;
        }
    }
    
    if (trainIndex == -1) {
        printf("Error: Invalid Train Number.\n");
        return;
    }
    
    if (trains[trainIndex].availableSeats <= 0) {
        printf("Error: No seats available on this train.\n");
        return;
    }
    
    // Create new ticket
    Ticket newTicket;
    newTicket.ticketNo = nextTicketNo++;
    newTicket.trainNo = trainChoice;
    newTicket.status = 1; // Booked
    
    // Get passenger details
    printf("Enter Passenger Name: ");
    fgets(newTicket.passengerName, 30, stdin);
    newTicket.passengerName[strcspn(newTicket.passengerName, "\n")] = 0;
    
    printf("Enter Age: ");
    newTicket.age = validateIntegerInput();
    
    printf("Enter Gender (M/F/O): ");
    scanf("%c", &newTicket.gender);
    newTicket.gender = toupper(newTicket.gender);
    clearInputBuffer();
    
    // Calculate seat and fare
    newTicket.seatNo = 50 - trains[trainIndex].availableSeats + 1;
    newTicket.fare = calculateFare(trains[trainIndex].distance);
    
    // Add to system
    tickets[ticketCount++] = newTicket;
    updateTrainSeats(trainChoice, -1);
    
    // Display confirmation
    printHeader();
    printf("         TICKET BOOKING CONFIRMED\n");
    printHeader();
    printf("Ticket Number : %d\n", newTicket.ticketNo);
    printf("Passenger     : %s\n", newTicket.passengerName);
    printf("Train         : %s (%d)\n", trains[trainIndex].trainName, trainChoice);
    printf("Route         : %s to %s\n", trains[trainIndex].source, trains[trainIndex].destination);
    printf("Seat Number   : %d\n", newTicket.seatNo);
    printf("Fare          : Rs. %.2f\n", newTicket.fare);
    printf("Status        : CONFIRMED\n");
    printHeader();
    
    printf("\nBooking successful! Press Enter to continue...");
    clearInputBuffer();
    getchar();
}

void cancelTicket() {
    printHeader();
    printf("              CANCEL TICKET\n");
    printHeader();
    
    if (ticketCount == 0) {
        printf("No tickets available for cancellation.\n");
        return;
    }
    
    printf("Enter Ticket Number to Cancel: ");
    int ticketNo = validateIntegerInput();
    
    int foundIndex = -1;
    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].ticketNo == ticketNo && tickets[i].status == 1) {
            foundIndex = i;
            break;
        }
    }
    
    if (foundIndex == -1) {
        printf("Error: Ticket not found or already cancelled.\n");
        return;
    }
    
    // Calculate refund (75% of fare)
    float refund = tickets[foundIndex].fare * REFUND_PERCENTAGE / 100;
    
    // Update ticket status
    tickets[foundIndex].status = 0;
    
    // Restore seat
    updateTrainSeats(tickets[foundIndex].trainNo, 1);
    
    // Display cancellation details
    printHeader();
    printf("         TICKET CANCELLATION SUCCESSFUL\n");
    printHeader();
    printf("Ticket Number : %d\n", tickets[foundIndex].ticketNo);
    printf("Passenger     : %s\n", tickets[foundIndex].passengerName);
    printf("Refund Amount : Rs. %.2f (75%% of fare)\n", refund);
    printf("Seat restored to train %d\n", tickets[foundIndex].trainNo);
    printf("Status        : CANCELLED\n");
    printHeader();
    
    printf("\nCancellation processed! Press Enter to continue...");
    getchar();
}

void searchTicketByName() {
    printHeader();
    printf("         SEARCH TICKET BY NAME\n");
    printHeader();
    
    if (ticketCount == 0) {
        printf("No tickets in the system.\n");
        return;
    }
    
    char searchName[30];
    printf("Enter Passenger Name (or part of name): ");
    fgets(searchName, 30, stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    
    int found = 0;
    printf("\nSearch Results for '%s':\n", searchName);
    printf("------------------------------------------------\n");
    printf("Ticket No | Passenger Name       | Train No | Status\n");
    printf("----------|----------------------|----------|--------\n");
    
    for (int i = 0; i < ticketCount; i++) {
        if (strstr(tickets[i].passengerName, searchName) != NULL) {
            printf("%-10d| %-20s | %-9d| %s\n",
                   tickets[i].ticketNo,
                   tickets[i].passengerName,
                   tickets[i].trainNo,
                   tickets[i].status == 1 ? "Booked" : "Cancelled");
            found = 1;
        }
    }
    
    if (!found) {
        printf("No tickets found for '%s'.\n", searchName);
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}

void displayAllTickets() {
    printHeader();
    printf("               ALL TICKETS\n");
    printHeader();
    
    if (ticketCount == 0) {
        printf("No tickets booked yet.\n");
        return;
    }
    
    printf("Ticket No | Passenger Name       | Train No | Seat | Fare      | Status\n");
    printf("----------|----------------------|----------|------|-----------|--------\n");
    
    for (int i = 0; i < ticketCount; i++) {
        printf("%-10d| %-20s | %-9d| %-4d | Rs.%-7.2f| %s\n",
               tickets[i].ticketNo,
               tickets[i].passengerName,
               tickets[i].trainNo,
               tickets[i].seatNo,
               tickets[i].fare,
               tickets[i].status == 1 ? "Booked" : "Cancelled");
    }
    
    printf("\nTotal Tickets: %d\n", ticketCount);
    printf("Press Enter to continue...");
    getchar();
}

// ============================
// MAIN FUNCTION
// ============================
int main() {
    // Initialize system
    initializeTrains();
    loadFromFile();
    
    int choice;
    do {
        displayMainMenu();
        choice = validateIntegerInput();
        
        switch (choice) {
            case 1:
                bookTicket();
                break;
            case 2:
                cancelTicket();
                break;
            case 3:
                searchTicketByName();
                break;
            case 4:
                displayAllTickets();
                break;
            case 5:
                displayAvailableTrains();
                printf("Press Enter to continue...");
                getchar();
                break;
            case 6:
                printf("\nSaving data and exiting system...\n");
                break;
            default:
                printf("Invalid choice! Please enter a number between 1-6.\n");
                printf("Press Enter to continue...");
                getchar();
        }
    } while (choice != 6);
    
    // Save data before exit
    saveToFile();
    
    printHeader();
    printf("  Thank you for using Train Ticket System!\n");
    printf("         Have a safe journey!\n");
    printHeader();
    
    return 0;
}