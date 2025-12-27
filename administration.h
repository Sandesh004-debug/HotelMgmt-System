#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
// Maximum number of users and rooms
//#define MAX_USERS 100
//#define MAX_ROOMS 50


// User and Room structure definitions
//typedef struct {
//	char name[30];
//	char email[100];
//    char username[20];
//    char password[20];
//} User;
//
//typedef struct {
//    int room_number;
//    int is_occupied;
//    int is_reserved;
//    char guest_name[50];
//    char reserved_by[50];
//    char reservation_date[20];
//    char check_in_date[20];
//    char roomType[20];  // e.g., "Single", "Double", "Suite"
//    float price;
//    int isAvailable;    // 1 for available, 0 for booked
//} Room;

// Global arrays to store users and rooms
//User users[MAX_USERS];
//Room rooms[MAX_ROOMS];
//int user_count = 0;
//int room_count = 0;

// Function prototypes
int loginAdmin();
void viewUsers();
void adminMenu();
void registerUser();
void manageRooms();
void paymentMenu();
void saveDataToFile();
void loadDataFromFile();

// Main login function
int loginAdmin() {
    char username[20];
    char password[20];
    int attempts = 0;

    printf("*** LOGIN ***\n");
    while (attempts < 3) {
        printf("Enter your username: ");
        scanf("%s", username);
        printf("Enter your password: ");
        scanf("%s", password);

        if (strcmp(username, "Lbef") == 0 && strcmp(password, "lbef2480") == 0) {
            printf("\nWelcome! Login Successful.\n");
            return 1;  // Login successful
        } else {
            printf("Incorrect username or password! Attempts left: %d\n", 2 - attempts);
        }
        attempts++;
    }

    printf("Too many failed attempts. Returning to the main menu.\n");
    return 0;  // Login failed
}

void adminMenu() {
    // Require login before accessing the menu
    if (!loginAdmin()) {
        printf("Access denied. Returning to the main program.\n");
        return;
    }

    int choice;  // Load data from files at the start

    do {
        printf("\n--- Administrator Menu ---\n");
        printf("1. Register new user\n");
        printf("2. View all users\n");
        printf("3. Manage hotel rooms\n");
        printf("4. Logout\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                viewUsers();
                break;
            case 3:
                manageRooms();
                break;
            case 4:
                printf("Logging out from administrator menu...\n");
                
//                saveDataToFile();  // Save data to files before exiting
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}

// Function to register a new user
void registerUser() {
    if (user_count >= MAX_USERS) {
        printf("User limit reached. Cannot register more users.\n");
        return;
    }

    char username[20];
    char email[50];
    char name[50];
    char password[20];
    char usertype[20];  // Store user type
    int validName = 0;

    printf("\n--- Register New User ---\n");

    // Input user details
    printf("Enter username: ");
    scanf("%s", username);

    // Check if username is unique
    int i;
    for (i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("Username already exists. Please choose another username.\n");
            return;
        }
    }

    printf("Enter email: ");
    scanf("%s", email);

    // Check if email is unique
    for (i = 0; i < user_count; i++) {
        if (strcmp(users[i].email, email) == 0) {
            printf("Email already exists. Please choose another email.\n");
            return;
        }
    }

    // Input name and validate
    while (!validName) {
        printf("Enter name (no numbers allowed): ");
        scanf(" %[^\n]%*c", name);  // To allow spaces in name

        // Check if name contains any numbers
        validName = 1;
        for (i = 0; i < strlen(name); i++) {
            if (isdigit(name[i])) {
                validName = 0;
                printf("Name cannot contain numbers. Please enter a valid name.\n");
                break;
            }
        }
    }

    printf("Enter password: ");
    scanf("%s", password);

    // Ask for user type (Staff, Customer, or Guest)
    printf("Enter user type (Staff, Customer, or Guest): ");
    scanf("%s", usertype);

    // Validate usertype (ensure it's one of the allowed options)
    while (strcmp(usertype, "Staff") != 0 && strcmp(usertype, "Customer") != 0 && strcmp(usertype, "Guest") != 0) {
        printf("Invalid user type. Please enter either 'Staff', 'Customer', or 'Guest': ");
        scanf("%s", usertype);
    }

    // Add the new user
    strcpy(users[user_count].username, username);
    strcpy(users[user_count].email, email);
    strcpy(users[user_count].name, name);
    strcpy(users[user_count].password, password);
    strcpy(users[user_count].usertype, usertype);  // Store the user type
    user_count++;

    printf("User registered successfully!\n");
    //saveDataToFile();  // Save updated user data to the file
}

// Function to view all users
void viewUsers() {
    printf("\n--- View All Users ---\n");

    if (user_count == 0) {
        printf("No users registered.\n");
    } else {
        printf("\n%-20s %-30s %-30s %-15s\n", "Username", "Email", "Name", "UserType");
        printf("-------------------------------------------------------------\n");
int i;
        for (i = 0; i < user_count; i++) {
            printf("%-20s %-30s %-30s %-15s\n", users[i].username, users[i].email, users[i].name, users[i].usertype);
        }
    }
}
// Function to manage hotel rooms
void manageRooms() {
    int choice;
    do {
    	printf("%d",room_count);
        printf("\n--- Manage Hotel Rooms ---\n");
        printf("1. Add a new room\n");
        printf("2. View all rooms\n");
        printf("3. Edit room details\n");
        printf("4. Return to Administrator Menu\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {  // Add new room
                if (room_count >= MAX_ROOMS) {
                    printf("Room limit reached. Cannot add more rooms.\n");
                    break;
                }

                int room_number;
                char roomType[20];
                float price;

                printf("Enter room number: ");
                scanf("%d", &room_number);

                // Check if the room already exists
                int exists = 0;
                int i;
                for (i = 0; i < room_count; i++) {
                    if (rooms[i].room_number == room_number) {
                        exists = 1;
                        break;
                    }
                }
                if (exists) {
                    printf("Room with this number already exists.\n");
                    break;
                }

                printf("Enter room type (Single/Double/Suite): ");
                scanf("%s", roomType);
                printf("Enter price: ");
                scanf("%f", &price);

                // Add the new room and initialize defaults
                rooms[room_count].room_number = room_number;
                strcpy(rooms[room_count].roomType, roomType);
                rooms[room_count].price = price;

                // Set default values for other fields
                rooms[room_count].is_occupied = 0;  // Not occupied
                rooms[room_count].is_reserved = 0; // Not reserved
                strcpy(rooms[room_count].guest_name, "None");
                strcpy(rooms[room_count].reserved_by, "None");
                strcpy(rooms[room_count].reservation_date, "None");
                strcpy(rooms[room_count].check_in_date, "None");
                rooms[room_count].isAvailable = 1; // Available

                room_count++;
                printf("Room added successfully!\n");
                saveRoomsToFile();
                break;
            }
            case 2: {  // View all rooms
                if (room_count == 0) {
                    printf("No rooms available.\n");
                } else {
                    printf("\n--- Room List ---\n");
                    int i;
                    for ( i = 0; i < room_count; i++) {
                        printf("Room %d: Type: %s, Price: %.2f, %s\n",
                               rooms[i].room_number, rooms[i].roomType,
                               rooms[i].price, rooms[i].isAvailable ? "Available" : "Booked");
                    }
                }
                break;
            }
            case 3: {  // Edit room details
                int room_number, found = 0;
                printf("Enter room number to edit: ");
                scanf("%d", &room_number);
                int i;
                for ( i = 0; i < room_count; i++) {
                    if (rooms[i].room_number == room_number) {
                        found = 1;
                        printf("Editing Room %d\n", room_number);
                        printf("Current Type: %s, Enter new type: ", rooms[i].roomType);
                        scanf("%s", rooms[i].roomType);
                        printf("Current Price: %.2f, Enter new price: ", rooms[i].price);
                        scanf("%f", &rooms[i].price);
                        printf("Room details updated successfully!\n");
                        saveDataToFile();
                        break;
                    }
                }
                if (!found) {
                    printf("Room not found.\n");
                }
                break;
            }
            case 4:  // Return to Administrator Menu
                printf("Returning to Administrator Menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}


// Function to handle payments
void paymentMenu() {
    printf("\n--- Payment Menu ---\n");
    if (room_count == 0) {
        printf("No rooms available for payment processing.\n");
        return;
    }

    int room_number, found = 0;
    printf("Enter room number for payment: ");
    scanf("%d", &room_number);

    int i; for(i =0;i < room_count; i++) {
        if (rooms[i].room_number == room_number && !rooms[i].isAvailable) {
            found = 1;
            printf("Room %d: Type: %s, Price: %.2f\n", rooms[i].room_number, rooms[i].roomType, rooms[i].price);
            printf("Proceeding with payment...\n");
            rooms[i].isAvailable = 1;  // Mark the room as available after payment
            printf("Payment successful! Room is now available.\n");
            break;
        }
    }

    if (!found) {
        printf("Room not found or already available.\n");
    }
}

// Function to save data to files
void saveDataToFile() {
    FILE *file;

    // Save user data
    file = fopen(USERS_FILE, "w");
    if (file != NULL) {
        int i; for(i =0;i < user_count; i++) {
           fprintf(file, "%s %s %s %s %s\n", users[i].username, users[i].password,
                    users[i].email, users[i].name, users[i].usertype);
        }
        
        fclose(file);
    }

    // Save room data
    file = fopen(ROOMS_FILE, "w");
    if (file != NULL) {
        int i; for(i =0;i < room_count; i++) {
            fprintf(file, "%d %s %.2f %d\n", rooms[i].room_number, rooms[i].roomType,
                    rooms[i].price, rooms[i].isAvailable);
        }
        fclose(file);
    }
}



#endif  // ADMINISTRATOR_H

