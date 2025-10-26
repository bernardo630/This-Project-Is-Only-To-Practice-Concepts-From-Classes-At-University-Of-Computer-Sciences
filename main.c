#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_ROOMS 50
#define MAX_GUESTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_ID_LENGTH 10

// Complex data structures
typedef enum {
    SINGLE,
    DOUBLE,
    SUITE,
    DELUXE
} RoomType;

typedef enum {
    AVAILABLE,
    OCCUPIED,
    MAINTENANCE,
    RESERVED
} RoomStatus;

typedef struct {
    int roomNumber;
    RoomType type;
    RoomStatus status;
    float pricePerNight;
    int floor;
    char amenities[100];
} Room;

typedef struct {
    char guestID[MAX_ID_LENGTH];
    char firstName[MAX_NAME_LENGTH];
    char lastName[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_NAME_LENGTH];
    int age;
    int loyaltyPoints;
} Guest;

typedef struct {
    int bookingID;
    char guestID[MAX_ID_LENGTH];
    int roomNumber;
    time_t checkInDate;
    time_t checkOutDate;
    float totalCost;
    int numberOfGuests;
    bool isPaid;
} Booking;

// Global arrays (vectors)
Room hotelRooms[MAX_ROOMS];
Guest hotelGuests[MAX_GUESTS];
Booking currentBookings[MAX_GUESTS];
int totalRooms = 0;
int totalGuests = 0;
int totalBookings = 0;

// Function prototypes
void initializeSystem();
void displayMainMenu();
int generateRandomID();
float calculateStayCost(int roomNumber, time_t checkIn, time_t checkOut);
RoomType convertIntToRoomType(int type);
const char* getRoomTypeName(RoomType type);
const char* getRoomStatusName(RoomStatus status);
void displayAllRooms();
void addNewRoom();
void searchRoomByType();
void bookRoomRecursive(int attempts);
void checkInGuest();
void checkOutGuest();
void generateHotelReport();
float calculateRevenueAnalysis();
void sortRoomsByPrice();
int binarySearchRoom(int roomNumber);
void manageGuestLoyaltyProgram();
int fibonacci(int n);
int factorial(int n);
void demonstrateMathOperations();
void stringManipulationDemo();
void fileOperationsDemo();
void optimizeRoomAllocation();

// Complex mathematical function using recursion
int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Another recursive function
int factorial(int n) {
    if (n == 0 || n == 1) return 1;
    return n * factorial(n - 1);
}

// Linear programming optimization for room allocation
void optimizeRoomAllocation() {
    printf("\n=== ROOM ALLOCATION OPTIMIZATION ===\n");

    int availableRooms = 0;
    float totalRevenuePotential = 0.0;

    // Count available rooms and calculate potential revenue
    for (int i = 0; i < totalRooms; i++) {
        if (hotelRooms[i].status == AVAILABLE) {
            availableRooms++;
            totalRevenuePotential += hotelRooms[i].pricePerNight * 30; // Monthly potential
        }
    }

    printf("Available Rooms: %d\n", availableRooms);
    printf("Monthly Revenue Potential: $%.2f\n", totalRevenuePotential);
    printf("Occupancy Rate: %.2f%%\n", ((float)(totalRooms - availableRooms) / totalRooms) * 100);

    // Suggest room pricing strategy
    for (int i = 0; i < totalRooms; i++) {
        if (hotelRooms[i].status != AVAILABLE) continue;

        float dynamicPrice = hotelRooms[i].pricePerNight;
        if (availableRooms > totalRooms * 0.3) { // More than 30% rooms available
            dynamicPrice *= 0.9; // 10% discount
        } else if (availableRooms < totalRooms * 0.1) { // Less than 10% available
            dynamicPrice *= 1.2; // 20% premium
        }

        printf("Room %d: Standard $%.2f -> Dynamic $%.2f\n",
               hotelRooms[i].roomNumber, hotelRooms[i].pricePerNight, dynamicPrice);
    }
}

// Complex room booking with multiple decision structures
void bookRoomRecursive(int attempts) {
    if (attempts >= 3) {
        printf("Too many failed attempts. Returning to main menu.\n");
        return;
    }

    int roomType, nights;
    char guestID[MAX_ID_LENGTH];
    time_t checkInDate;

    printf("\nEnter Guest ID: ");
    scanf("%s", guestID);

    // Validate guest exists
    bool guestFound = false;
    for (int i = 0; i < totalGuests; i++) {
        if (strcmp(hotelGuests[i].guestID, guestID) == 0) {
            guestFound = true;
            break;
        }
    }

    if (!guestFound) {
        printf("Guest not found! Please register guest first.\n");
        bookRoomRecursive(attempts + 1);
        return;
    }

    printf("Available Room Types:\n");
    printf("1. Single ($80/night)\n");
    printf("2. Double ($120/night)\n");
    printf("3. Suite ($200/night)\n");
    printf("4. Deluxe ($300/night)\n");
    printf("Select room type (1-4): ");
    scanf("%d", &roomType);

    // Find available room of selected type
    int availableRoom = -1;
    for (int i = 0; i < totalRooms; i++) {
        if (hotelRooms[i].type == convertIntToRoomType(roomType - 1) &&
            hotelRooms[i].status == AVAILABLE) {
            availableRoom = i;
            break;
        }
    }

    if (availableRoom == -1) {
        printf("No available rooms of selected type!\n");

        // Nested switch for alternative options
        switch(roomType) {
            case 1: // Single
                printf("Would you like to upgrade to Double? (y/n): ");
                char choice;
                scanf(" %c", &choice);
                if (choice == 'y' || choice == 'Y') {
                    roomType = 2;
                    for (int i = 0; i < totalRooms; i++) {
                        if (hotelRooms[i].type == DOUBLE && hotelRooms[i].status == AVAILABLE) {
                            availableRoom = i;
                            break;
                        }
                    }
                }
                break;
            case 2: // Double
                // Check for suite availability
                for (int i = 0; i < totalRooms; i++) {
                    if (hotelRooms[i].type == SUITE && hotelRooms[i].status == AVAILABLE) {
                        printf("Double rooms unavailable. Suite available for upgrade.\n");
                        availableRoom = i;
                        break;
                    }
                }
                break;
            default:
                printf("Please try another room type.\n");
        }

        if (availableRoom == -1) {
            bookRoomRecursive(attempts + 1);
            return;
        }
    }

    printf("Enter number of nights: ");
    scanf("%d", &nights);

    // Create booking
    checkInDate = time(NULL);
    Booking newBooking;
    newBooking.bookingID = generateRandomID();
    strcpy(newBooking.guestID, guestID);
    newBooking.roomNumber = hotelRooms[availableRoom].roomNumber;
    newBooking.checkInDate = checkInDate;
    newBooking.checkOutDate = checkInDate + (nights * 24 * 60 * 60);
    newBooking.totalCost = calculateStayCost(hotelRooms[availableRoom].roomNumber,
                                           checkInDate, newBooking.checkOutDate);
    newBooking.numberOfGuests = 1;
    newBooking.isPaid = false;

    currentBookings[totalBookings++] = newBooking;
    hotelRooms[availableRoom].status = RESERVED;

    printf("Booking successful! Booking ID: %d\n", newBooking.bookingID);
    printf("Room: %d, Total Cost: $%.2f\n", newBooking.roomNumber, newBooking.totalCost);
}

// Complex mathematical calculations
void demonstrateMathOperations() {
    printf("\n=== MATHEMATICAL OPERATIONS DEMONSTRATION ===\n");

    // Array of room prices for statistical analysis
    float prices[MAX_ROOMS];
    int validPrices = 0;

    for (int i = 0; i < totalRooms; i++) {
        if (hotelRooms[i].status != MAINTENANCE) {
            prices[validPrices++] = hotelRooms[i].pricePerNight;
        }
    }

    // Calculate statistics
    float sum = 0, mean, variance = 0, stdDev;
    float minPrice = prices[0], maxPrice = prices[0];

    for (int i = 0; i < validPrices; i++) {
        sum += prices[i];
        if (prices[i] < minPrice) minPrice = prices[i];
        if (prices[i] > maxPrice) maxPrice = prices[i];
    }

    mean = sum / validPrices;

    for (int i = 0; i < validPrices; i++) {
        variance += pow(prices[i] - mean, 2);
    }
    variance /= validPrices;
    stdDev = sqrt(variance);

    printf("Room Price Statistics:\n");
    printf("Average Price: $%.2f\n", mean);
    printf("Minimum Price: $%.2f\n", minPrice);
    printf("Maximum Price: $%.2f\n", maxPrice);
    printf("Standard Deviation: $%.2f\n", stdDev);

    // Demonstrate recursive functions
    printf("\nRecursive Function Examples:\n");
    printf("Fibonacci(10) = %d\n", fibonacci(10));
    printf("Factorial(8) = %d\n", factorial(8));
}

// Advanced string manipulation
void stringManipulationDemo() {
    printf("\n=== STRING MANIPULATION DEMONSTRATION ===\n");

    char demoString[200] = "Hotel Management System - Advanced Edition 2024";
    char tempString[200];

    printf("Original String: %s\n", demoString);

    // String length
    printf("String Length: %zu\n", strlen(demoString));

    // Convert to uppercase
    strcpy(tempString, demoString);
    for (int i = 0; tempString[i]; i++) {
        tempString[i] = toupper(tempString[i]);
    }
    printf("Uppercase: %s\n", tempString);

    // Convert to lowercase
    strcpy(tempString, demoString);
    for (int i = 0; tempString[i]; i++) {
        tempString[i] = tolower(tempString[i]);
    }
    printf("Lowercase: %s\n", tempString);

    // Tokenization
    printf("Tokens:\n");
    char *token = strtok(demoString, " -");
    int tokenCount = 0;
    while (token != NULL) {
        printf("  Token %d: %s\n", ++tokenCount, token);
        token = strtok(NULL, " -");
    }

    // String concatenation
    char part1[] = "Hotel ";
    char part2[] = "Management ";
    char part3[] = "System";
    char fullName[100] = "";

    strcat(fullName, part1);
    strcat(fullName, part2);
    strcat(fullName, part3);
    printf("Concatenated: %s\n", fullName);
}

// Binary search implementation for efficient room lookup
int binarySearchRoom(int roomNumber) {
    int left = 0, right = totalRooms - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (hotelRooms[mid].roomNumber == roomNumber)
            return mid;

        if (hotelRooms[mid].roomNumber < roomNumber)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1; // Not found
}

// Bubble sort for rooms by price
void sortRoomsByPrice() {
    for (int i = 0; i < totalRooms - 1; i++) {
        for (int j = 0; j < totalRooms - i - 1; j++) {
            if (hotelRooms[j].pricePerNight > hotelRooms[j + 1].pricePerNight) {
                // Swap rooms
                Room temp = hotelRooms[j];
                hotelRooms[j] = hotelRooms[j + 1];
                hotelRooms[j + 1] = temp;
            }
        }
    }
}

// Complex revenue calculation with multiple conditions
float calculateRevenueAnalysis() {
    float totalRevenue = 0;
    float potentialRevenue = 0;

    for (int i = 0; i < totalBookings; i++) {
        if (currentBookings[i].isPaid) {
            totalRevenue += currentBookings[i].totalCost;
        } else {
            potentialRevenue += currentBookings[i].totalCost;
        }
    }

    printf("Revenue Analysis:\n");
    printf("Actual Revenue: $%.2f\n", totalRevenue);
    printf("Potential Revenue: $%.2f\n", potentialRevenue);
    printf("Total: $%.2f\n", totalRevenue + potentialRevenue);

    return totalRevenue;
}

// Missing function implementations
void displayAllRooms() {
    printf("\n=== ALL ROOMS ===\n");
    for (int i = 0; i < totalRooms; i++) {
        printf("Room %d: %s - %s - $%.2f/night - Floor %d\n",
               hotelRooms[i].roomNumber,
               getRoomTypeName(hotelRooms[i].type),
               getRoomStatusName(hotelRooms[i].status),
               hotelRooms[i].pricePerNight,
               hotelRooms[i].floor);
    }
}

void addNewRoom() {
    if (totalRooms >= MAX_ROOMS) {
        printf("Maximum room capacity reached!\n");
        return;
    }

    Room newRoom;
    printf("\n=== ADD NEW ROOM ===\n");
    printf("Enter room number: ");
    scanf("%d", &newRoom.roomNumber);

    printf("Select room type (0-Single, 1-Double, 2-Suite, 3-Deluxe): ");
    int type;
    scanf("%d", &type);
    newRoom.type = convertIntToRoomType(type);

    printf("Enter price per night: ");
    scanf("%f", &newRoom.pricePerNight);

    printf("Enter floor: ");
    scanf("%d", &newRoom.floor);

    printf("Enter amenities: ");
    getchar(); // Clear buffer
    fgets(newRoom.amenities, sizeof(newRoom.amenities), stdin);
    newRoom.amenities[strcspn(newRoom.amenities, "\n")] = 0; // Remove newline

    newRoom.status = AVAILABLE;

    hotelRooms[totalRooms++] = newRoom;
    printf("Room added successfully!\n");
}

void searchRoomByType() {
    printf("\n=== SEARCH ROOMS BY TYPE ===\n");
    printf("Select room type (0-Single, 1-Double, 2-Suite, 3-Deluxe): ");
    int type;
    scanf("%d", &type);

    RoomType searchType = convertIntToRoomType(type);
    bool found = false;

    for (int i = 0; i < totalRooms; i++) {
        if (hotelRooms[i].type == searchType && hotelRooms[i].status == AVAILABLE) {
            printf("Room %d: $%.2f/night - %s\n",
                   hotelRooms[i].roomNumber,
                   hotelRooms[i].pricePerNight,
                   hotelRooms[i].amenities);
            found = true;
        }
    }

    if (!found) {
        printf("No available rooms of selected type.\n");
    }
}

void checkInGuest() {
    printf("\n=== CHECK-IN GUEST ===\n");
    // Implementation for check-in functionality
    printf("Check-in functionality would be implemented here.\n");
}

void checkOutGuest() {
    printf("\n=== CHECK-OUT GUEST ===\n");
    // Implementation for check-out functionality
    printf("Check-out functionality would be implemented here.\n");
}

void generateHotelReport() {
    printf("\n=== HOTEL REPORT ===\n");
    printf("Total Rooms: %d\n", totalRooms);
    printf("Total Guests: %d\n", totalGuests);
    printf("Total Bookings: %d\n", totalBookings);
    calculateRevenueAnalysis();
}

void manageGuestLoyaltyProgram() {
    printf("\n=== LOYALTY PROGRAM MANAGEMENT ===\n");
    for (int i = 0; i < totalGuests; i++) {
        printf("Guest %s: %d loyalty points\n",
               hotelGuests[i].guestID, hotelGuests[i].loyaltyPoints);
    }
}

// Utility functions
int generateRandomID() {
    return rand() % 9000 + 1000;
}

float calculateStayCost(int roomNumber, time_t checkIn, time_t checkOut) {
    int roomIndex = binarySearchRoom(roomNumber);
    if (roomIndex == -1) return 0.0;

    double seconds = difftime(checkOut, checkIn);
    int nights = (int)(seconds / (24 * 60 * 60));

    return hotelRooms[roomIndex].pricePerNight * nights;
}

RoomType convertIntToRoomType(int type) {
    switch(type) {
        case 0: return SINGLE;
        case 1: return DOUBLE;
        case 2: return SUITE;
        case 3: return DELUXE;
        default: return SINGLE;
    }
}

const char* getRoomTypeName(RoomType type) {
    switch(type) {
        case SINGLE: return "Single";
        case DOUBLE: return "Double";
        case SUITE: return "Suite";
        case DELUXE: return "Deluxe";
        default: return "Unknown";
    }
}

const char* getRoomStatusName(RoomStatus status) {
    switch(status) {
        case AVAILABLE: return "Available";
        case OCCUPIED: return "Occupied";
        case MAINTENANCE: return "Maintenance";
        case RESERVED: return "Reserved";
        default: return "Unknown";
    }
}

// Initialize system with sample data
void initializeSystem() {
    printf("Initializing Hotel Management System...\n");
    srand(time(NULL)); // Seed for random number generation

    // Initialize sample rooms
    Room room1 = {101, SINGLE, AVAILABLE, 80.0, 1, "WiFi, TV, AC"};
    Room room2 = {102, DOUBLE, AVAILABLE, 120.0, 1, "WiFi, TV, AC, MiniBar"};
    Room room3 = {201, SUITE, MAINTENANCE, 200.0, 2, "WiFi, TV, AC, Jacuzzi, Kitchen"};
    Room room4 = {202, DELUXE, AVAILABLE, 300.0, 2, "WiFi, SmartTV, AC, Bar, Balcony"};
    Room room5 = {301, SINGLE, OCCUPIED, 85.0, 3, "WiFi, TV, AC, SeaView"};

    hotelRooms[0] = room1;
    hotelRooms[1] = room2;
    hotelRooms[2] = room3;
    hotelRooms[3] = room4;
    hotelRooms[4] = room5;
    totalRooms = 5;

    // Initialize sample guests
    Guest guest1 = {"G001", "John", "Doe", "123-456-7890", "john.doe@email.com", 35, 150};
    Guest guest2 = {"G002", "Jane", "Smith", "098-765-4321", "jane.smith@email.com", 28, 75};

    hotelGuests[0] = guest1;
    hotelGuests[1] = guest2;
    totalGuests = 2;

    printf("System initialized with %d rooms and %d guests.\n", totalRooms, totalGuests);
}

void displayMainMenu() {
    printf("\n=== HOTEL MANAGEMENT SYSTEM ===\n");
    printf("1. Display All Rooms\n");
    printf("2. Add New Room\n");
    printf("3. Search Room by Type\n");
    printf("4. Book Room\n");
    printf("5. Check-In Guest\n");
    printf("6. Check-Out Guest\n");
    printf("7. Generate Hotel Report\n");
    printf("8. Room Allocation Optimization\n");
    printf("9. Mathematical Operations Demo\n");
    printf("10. String Manipulation Demo\n");
    printf("11. Loyalty Program Management\n");
    printf("12. Exit System\n");
}

// Main program with complex menu system
int main() {
    initializeSystem();

    int choice;
    bool systemRunning = true;

    // Main program loop
    while (systemRunning) {
        displayMainMenu();
        printf("Enter your choice (1-12): ");
        scanf("%d", &choice);

        // Complex switch-case with nested functionality
        switch (choice) {
            case 1:
                displayAllRooms();
                break;
            case 2:
                addNewRoom();
                break;
            case 3:
                searchRoomByType();
                break;
            case 4:
                bookRoomRecursive(0);
                break;
            case 5:
                checkInGuest();
                break;
            case 6:
                checkOutGuest();
                break;
            case 7:
                generateHotelReport();
                break;
            case 8:
                optimizeRoomAllocation();
                break;
            case 9:
                demonstrateMathOperations();
                break;
            case 10:
                stringManipulationDemo();
                break;
            case 11:
                manageGuestLoyaltyProgram();
                break;
            case 12:
                printf("Thank you for using Hotel Management System!\n");
                systemRunning = false;
                break;
            default:
                printf("Invalid choice! Please try again.\n");

                // Nested if-else for error handling
                if (choice < 1 || choice > 12) {
                    printf("Please enter a number between 1 and 12.\n");
                }
        }

        // Additional control flow with while and if
        if (systemRunning) {
            printf("\nPress Enter to continue...");
            getchar(); // Clear buffer
            getchar(); // Wait for Enter
        }
    }

    return 0;
}