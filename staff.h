#ifndef STAFF_H
#define STAFF_H

#include "hotel.h"  // To access the hotel data structures and functions

// Function Prototypes for Staff Operations
int login();
void staffMenu();
void viewRoomAvailability();
void makeReservation();
void cancelReservation();
void checkInGuest();
void checkOutGuest();
void viewReservationHistory();

// Login Function for Staff
int login() {
    char username[50], password[50];
    int i = 0, attempts = 0;
    while (attempts < 3) {  // Fix the condition here
        printf("Enter username: ");
        scanf("%49s", username);
        printf("Enter password: ");
        scanf("%49s", password);
        for (i = 0; i < user_count; i++) {
            if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
                if (strcasecmp(users[i].usertype, "staff") == 0) {
                    printf("Login successful as staff!\n");
                    return 1;
                } else {
                    printf("Login successful, but you are not a staff member.\n");
                    return 0;
                }
            }
        }
        attempts++;
        printf("Invalid username or password. %d attempt(s) left.\n", 3 - attempts);
    }
    printf("Too many failed attempts. Exiting the program.\n");
    return -1;
}


// Staff Menu
void staffMenu() {
    loadRoomsFromFile();
    loadUsersFromFile();

    if (login() != 1) {
        printf("Failed to log in as staff. Exiting...\n");
        return;
    }

    int choice;
    do {
        printf("\n--- Hotel Management Menu ---\n");
        printf("1. View Room Availability\n");
        printf("2. Make Reservation\n");
        printf("3. Cancel Reservation\n");
        printf("4. View Reservation History\n");
        printf("5. Check-in Guest\n");
        printf("6. Check-out Guest\n");
        printf("7. Logout\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear invalid input
            continue;
        }

        switch (choice) {
            case 1:
                viewRoomAvailability();
                break;
            case 2:
                makeReservation();
                break;
            case 3:
                cancelReservation();
                break;
            case 4:
                viewReservationHistory();
                break;
            case 5:
                checkInGuest();
                break;
            case 6:
                checkOutGuest();
                break;
            case 7:
                printf("Logging out...\n");
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (1);
}

// Function to view room availability
void viewRoomAvailability() {
    printf("\nRoom Availability:\n");
    int i; for(i =0;i < room_count; i++) {
        printf("Room %d - Type: %s, Status: %s\n",
               rooms[i].room_number,
               rooms[i].roomType,
               rooms[i].is_occupied ? "Occupied" : (rooms[i].is_reserved ? "Reserved" : "Available"));
    }
    if(room_count == 0){
    	printf("No rooms created.");
	}
}

// Function to make a reservation
void makeReservation() {
    int room_number;
    char guest_name[50], reservation_date[20], check_in_date[20];
    printf("Enter room number to reserve: ");
    scanf("%d", &room_number);
    
    if (room_number < 1 ) {
        printf("Invalid room number!\n");
        return;
    }
    int i;
    for(i = 0; i < room_count; i++){
    	if(rooms[i].room_number == room_number){
    		if (rooms[i].is_occupied || rooms[i].is_reserved) {
        printf("Room is already occupied or reserved.\n");
    } else {
        printf("Enter guest name: ");
        scanf("%s", guest_name);
        printf("Enter reservation date (YYYY-MM-DD): ");
        scanf("%s", reservation_date);
        printf("Enter check-in date (YYYY-MM-DD): ");
        scanf("%s", check_in_date);

        rooms[i].is_reserved = 1;
        strcpy(rooms[i].reserved_by, guest_name);
        strcpy(rooms[i].reservation_date, reservation_date);
        strcpy(rooms[i].check_in_date, check_in_date);

        FILE *history_file = fopen("reservations_history.txt", "a");
        if (history_file) {
            fprintf(history_file, "Room %d reserved by %s on %s for check-in on %s\n", room_number, guest_name, reservation_date, check_in_date);
            fclose(history_file);
        }

        printf("Room reserved successfully.\n");
    }
		}
	}
    
}

// Function to cancel a reservation
void cancelReservation() {
    int room_number;
    printf("Enter room number to cancel reservation: ");
    scanf("%d", &room_number);

    // Check if the room number is valid
    if (room_number < 1 ) {
        printf("Invalid room number! Please enter a valid number\n");
        return;
    }

    int i;
    for (i = 0; i < room_count; i++) {

        if (rooms[i].room_number == room_number) {
            if (!rooms[i].is_reserved) {
                printf("No reservation found for this room.\n");
                return;
            } else {
                rooms[i].is_reserved = 0;
                strcpy(rooms[i].reserved_by, "");
                strcpy(rooms[i].reservation_date, "");
                strcpy(rooms[i].check_in_date, "");

                FILE *history_file = fopen("reservations_history.txt", "a");
                if (history_file) {
                    fprintf(history_file, "Reservation for Room %d has been canceled.\n", room_number);
                    fclose(history_file);
                }

                printf("Reservation canceled successfully for Room %d.\n", room_number);
                return;
            }
        }
    }
    printf("Room number %d not found.\n", room_number);
}


// Function to view reservation history
void viewReservationHistory() {
    printf("\nReservation History:\n");
    FILE *file = fopen("reservations_history.txt", "r");
    if (file) {
        char line[200];
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    } else {
        printf("No reservation history found.\n");
    }
}

// Function to check-in a guest
// Function to check-in a guest
void checkInGuest() {
    int room_number;
    char guest_name[50];

    printf("Enter room number for check-in: ");
    scanf("%d", &room_number);

    // Check if the room number is valid
    if (room_number < 1 ) {
        printf("Invalid room number! Please enter a number between 1 and %d.\n", room_count);
        return;
    }

    // Search for the room with the given room number
    int i;
    for (i = 0; i < room_count; i++) {
        if (rooms[i].room_number == room_number) {
            if (rooms[i].is_occupied) {
                printf("Room is already occupied.\n");
                return;
            } else if (!rooms[i].is_reserved) {
               
                printf("No reservation found for this room.\n");
                return;
            } else {
               
                printf("Enter guest name for check-in: ");
                scanf("%s", guest_name);
                strcpy(rooms[i].guest_name, guest_name);
                rooms[i].is_occupied = 1;
                FILE *history_file = fopen("checkin_history.txt", "a");
                if (history_file) {
                    fprintf(history_file, "Room %d checked in by %s.\n", room_number, guest_name);
                    fclose(history_file);
                }

                printf("Guest checked in successfully.\n");
                return;
            }
        }
    }

    printf("Room number %d not found.\n", room_number);
}

void checkOutGuest() {
    int room_number;

    printf("Enter room number for check-out: ");
    scanf("%d", &room_number);

    if (room_number < 1 ) {
        printf("Invalid room number! ");
        return;
    }

    int i;
    for (i = 0; i < room_count; i++) {
        if (rooms[i].room_number == room_number) {
            if (!rooms[i].is_occupied) {
                printf("Room is already vacant.\n");
                return;
            } else {
                rooms[i].is_occupied = 0;
                strcpy(rooms[i].guest_name, "");
                
                FILE *history_file = fopen("checkout_history.txt", "a");
                if (history_file) {
                    fprintf(history_file, "Room %d checked out.\n", room_number);
                    fclose(history_file);
                }

                printf("Guest checked out successfully.\n");
                return;
            }
        }
    }
    
    printf("Room number %d not found.\n", room_number);
}

#endif // 

