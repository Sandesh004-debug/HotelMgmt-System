#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "hotel.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int AuthenticateCustomer();  
int customerMenu();
void findAvailableRooms();
void BookRoom();
void RevokeReservation();
void DisplayReservationHistory();
void GiveFeedback();
void ViewOffers();

// Function to login into the system for a customer
int AuthenticateCustomer() {
    char username[50], password[50];
    int attempts = 0, i;
    while (attempts < 3) {
        printf("------- LOGIN PAGE -------\n");
        printf("Enter your username: ");
        scanf("%s", username);
        printf("Enter your password: ");
        scanf("%s", password);
        for (i = 0; i < user_count; i++) {
            if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
                if (strcasecmp(users[i].usertype, "customer") == 0){
                printf("------- Login successful! -------\n\tWelcome, %s.\n", username);
                return 1;
            }
        }
        }
        attempts++;
        printf("Invalid username or password. %d attempt(s) left.\n", 3 - attempts);
    }
    printf("Too many failed attempts. Exiting the program.\n");
    return 0;
}

int customerMenu() {
	loadRoomsFromFile();
    loadUsersFromFile();
    LoadFeedbackData();

//    char Authentication[50] = "";
    if (AuthenticateCustomer() != 1) {
        printf("Failed to log in as customer. Exiting...\n");
        return 1;
    }
    int options;
    do {
        printf("\n***** Welcome to the Customer Management System *****\n");
        printf("1. Search Available Rooms\n");
        printf("2. Make a Reservation\n");
        printf("3. Cancel Reservation\n");
        printf("4. View Your Reservation History\n");
        printf("5. Provide Feedback\n");
        printf("6. View Special Offers\n");
        printf("7. Logout\n");
        printf("\n Please enter your choice: ");

        if (scanf("%d", &options) != 1) {
            printf("Invalid input. Please enter a number (1-7).\n");
            while (getchar() != '\n');
            continue;
        }

        switch (options) {
            case 1:
                findAvailableRooms();
                break;
            case 2:
                BookRoom();
                break;
            case 3:
                RevokeReservation();
                break;
            case 4:
                DisplayReservationHistory();
                break;
            case 5:
                GiveFeedback();
                break;
            case 6:
                ViewOffers();
                break;
            case 7:
                printf("!! Logged out successfully. Have a Great Day !!\n");
                break;
            default:
                printf("Invalid choice, Please try again.\n");
        }
    } while (options != 7);
    return 0;
}

// Function to search and display available rooms only
void findAvailableRooms() {
    int i, found = 0;
    printf("\nAvailable Rooms:\n");
    for (i = 0; i < room_count; i++) {
        if (!rooms[i].is_occupied && !rooms[i].is_reserved && rooms[i].isAvailable) {
            printf("Room %d - Type: %s, Price: %.2f\n",
                   rooms[i].room_number,
                   rooms[i].roomType,
                   rooms[i].price);
            found = 1;
        }
    }
    if (!found) {
        printf("No available rooms at the moment.\n");
    }
}


void BookRoom() {
    int roomNumber, i;
    char guest_name[50], reservation_date[20], check_in_date[20];
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    for (i = 0; i < room_count; i++) {
        if (rooms[i].room_number == roomNumber) {
            if (rooms[i].is_occupied || rooms[i].is_reserved) {
                printf("Room %d is already occupied or reserved.\n", roomNumber);
                return;
            } else {
                printf("Enter your name: ");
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
                    fprintf(history_file, "Room %d reserved by %s on %s for check-in on %s\n",
                            roomNumber, guest_name, reservation_date, check_in_date);
                    fclose(history_file);
                }
                printf("Room %d successfully reserved!\n", roomNumber);
                return;
            }
        }
    }
    printf("Room number %d not found.\n", roomNumber);
}


void RevokeReservation() {
    int roomNumber;
    printf("Enter room number to cancel reservation: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1) {
        printf("Invalid room number! Please enter a valid number.\n");
        return;
    }
    int i;
    for (i = 0; i < room_count; i++) {
        if (rooms[i].room_number == roomNumber) {
            if (!rooms[i].is_reserved) {
                printf("No reservation found for Room %d.\n", roomNumber);
                return;
            }
            rooms[i].is_reserved = 0;
            strcpy(rooms[i].reserved_by, "");
            strcpy(rooms[i].reservation_date, "");
            strcpy(rooms[i].check_in_date, "");
            FILE *history_file = fopen("reservations_history.txt", "a");
            if (history_file) {
                fprintf(history_file, "Reservation for Room %d has been canceled.\n", roomNumber);
                fclose(history_file);
            }

            printf("Reservation canceled successfully for Room %d.\n", roomNumber);
            return;
        }
    }
    printf("Room number %d not found.\n", roomNumber);
}

// Function to display reservation history from a file
void DisplayReservationHistory() {
    printf("\n--- Reservation History ---\n");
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

void GiveFeedback(const char* username) {
    char feedback_text[200];
    printf("Enter your feedback (max 200 characters): ");
    getchar();  // consume any leftover newline character
    fgets(feedback_text, sizeof(feedback_text), stdin);
    feedback_text[strcspn(feedback_text, "\n")] = 0; 
    if (strlen(feedback_text) == 0) {
        printf("Feedback cannot be empty. Please try again.\n");
        return;
    } else if (strlen(feedback_text) > 200) {
        printf("Feedback too long! Maximum allowed characters are 200.\n");
        return;
    }
    if (feedback_count < MAX_FEEDBACK) {
        strcpy(feedbacks[feedback_count].username, username);  
        strcpy(feedbacks[feedback_count].comment, feedback_text);
        feedback_count++; 
        SaveFeedbackData();  
        printf("Thank you, %s! Your feedback has been submitted successfully.\n", username);
    } else {
        printf("Sorry, the feedback limit of %d entries has been reached. Unable to submit more feedback.\n", MAX_FEEDBACK);
    }
}

void ViewOffers() {
    int numDays, bookingDay, bookingMonth, bookingYear;
    int checkinDay, checkinMonth, checkinYear;
    float discount = 0.0;
    printf("\n------ View Offers ------\n");
    char stayType[10];
    printf("Are you staying for weekend or weekdays? ");
    scanf("%s", stayType);
    while (strcmp(stayType, "weekend") != 0 && strcmp(stayType, "weekdays") != 0) {
        printf("Invalid input. Please enter 'weekend' or 'weekdays': ");
        scanf("%s", stayType);
    }
    if (strcmp(stayType, "weekend") == 0) {
        printf("No offers available for weekends.\n");
    } else {
        discount += 10.0;
        printf("--10%% discount applied for weekdays!\n");
    }
    printf("\nEnter the number of days you plan to stay: ");
    scanf("%d", &numDays);
    if (numDays >= 4) {
        discount += 5.0;
        printf("--5%% additional discount applied for staying 4 or more days!\n");
    } else {
        printf("No offer available for less than 4 days!\n");
    }
    printf("\nEnter the booking date (DD MM YYYY): ");
    scanf("%d %d %d", &bookingDay, &bookingMonth, &bookingYear);
    printf("Enter the check-in date (DD MM YYYY): ");
    scanf("%d %d %d", &checkinDay, &checkinMonth, &checkinYear);

    // Validate the dates entered
    if ((bookingDay < 1 || bookingDay > 31) || (bookingMonth < 1 || bookingMonth > 12) || (bookingYear < 2000)) {
        printf("Invalid booking date! Please enter a valid date.\n");
        return;
    }
    if ((checkinDay < 1 || checkinDay > 31) || (checkinMonth < 1 || checkinMonth > 12) || (checkinYear < 2000)) {
        printf("Invalid check-in date! Please enter a valid date.\n");
        return;
    }

    // Calculate the difference between the booking and check-in date
    int daysDifference = (checkinYear - bookingYear) * 365 + (checkinMonth - bookingMonth) * 30 + (checkinDay - bookingDay);

    if (daysDifference >= 15) {
        discount += 5.0;
        printf("--5%% additional discount applied for booking 15+ days in advance!\n");
    } else {
        printf("No offer available for advance booking!\n");
    }

    // Output the final discount
    if (discount > 0) {
        printf("\nCongratulations! You qualify for a total discount of %.1f%% on your stay!\n", discount);
    } else {
        printf("\nSorry, no discounts apply to your stay.\n");
    }
}

#endif

