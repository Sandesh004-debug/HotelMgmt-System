#ifndef GUEST_H
#define GUEST_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// File paths for storage
#define USERS_FILE "users.txt"
#define ROOMS_FILE "rooms.txt"



void viewRoomsGuest();void searchRoomsGuest();

void guestMenu() {
    

    int choice; 

    do {
        printf("\n--- Guest Menu ---\n");
        printf("1. View Rooms\n");
        printf("2. Search Room\n");
        printf("3. Logout\n");
        printf("Enter your choice (1-2): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                viewRoomsGuest();
                break;
            case 2:
                searchRoomsGuest();
                break;
            case 3:
                printf("Logging out from guest menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
}


void viewRoomsGuest(){
	 if (room_count == 0) {
                    printf("No rooms available.\n");
                } else {
                    printf("\n--- Room List ---\n");
                    int i; for(i =0;i < room_count; i++) {
                        printf("Room %d: Type: %s, Price: %.2f, %s\n",
                               rooms[i].room_number, rooms[i].roomType,
                               rooms[i].price, rooms[i].isAvailable ? "Available" : "Booked");
                    }
                }
            
}


void searchRoomsGuest() {
    int room_number;
    
    // Prompt the user to enter the room number
    printf("Enter room number to search: ");
    scanf("%d", &room_number);
    
    // Check if the room number is valid
    if (room_number < 1 ) {
        printf("Invalid room number! Please enter a number between 1 and %d.\n", room_count);
        return;
    }

    // Loop through all rooms to find the one that matches the entered room number
    int found = 0;
    int i;
    for (i = 0; i < room_count; i++) {
        if (rooms[i].room_number == room_number) {
            found = 1;
            printf("\n--- Room Details ---\n");
            printf("Room Number: %d\n", rooms[i].room_number);
            printf("Room Type: %s\n", rooms[i].roomType);
            printf("Price: $%.2f\n", rooms[i].price);
            printf("Status: %s\n", (rooms[i].is_occupied ? "Occupied" : (rooms[i].is_reserved ? "Reserved" : "Available")));
            printf("Guest Name: %s\n", rooms[i].is_occupied ? rooms[i].guest_name : "N/A");
            printf("Reserved By: %s\n", rooms[i].is_reserved ? rooms[i].reserved_by : "N/A");
            printf("Reservation Date: %s\n", rooms[i].is_reserved ? rooms[i].reservation_date : "N/A");
            printf("Check-in Date: %s\n", rooms[i].is_occupied ? rooms[i].check_in_date : "N/A");
            return;  // Exit the function after displaying the room details
        }
    }

    // If the room is not found
    if (!found) {
        printf("Room number %d not found.\n", room_number);
    }
}

#endif  // GUEST_H

