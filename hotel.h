#ifndef HOTEL_H
#define HOTEL_H

#include <stdio.h>
#include <string.h>

// Room and User Structure Definitions
typedef struct {
    int room_number;
    int is_occupied;
    int is_reserved;
    char guest_name[50];
    char reserved_by[50];
    char reservation_date[20];
    char check_in_date[20];
    char roomType[20];  // e.g., "Single", "Double", "Suite"
    float price;
    int isAvailable;    // 1 for available, 0 for booked
} Room;

typedef struct {
    char name[30];
    char email[100];
    char username[20];
    char password[20];
    char usertype[20];  // e.g., "Staff", "Customer", "Guest"
} User;

typedef struct {
    char username[50];   // The username of the customer giving the feedback
    char comment[200];   // The feedback text provided by the customer
} Feedback;

#define MAX_USERS 100
#define MAX_ROOMS 50
#define MAX_FEEDBACK 100
#define USERS_FILE "users.txt"
#define ROOMS_FILE "rooms.txt"

// Global Arrays and Counters
Room rooms[MAX_ROOMS];
int room_count = 0;
User users[MAX_USERS];
int user_count = 0;
Feedback feedbacks[MAX_FEEDBACK];
int feedback_count = 0;


// Function Prototypes for File Operations
void loadRoomsFromFile();
void saveRoomsToFile();
void loadUsersFromFile();
void saveUsersToFile();

// Function Definitions
//void loadRoomsFromFile() {
//    FILE *file = fopen(ROOMS_FILE, "r");
//    room_count = 0; // Reset room count before loading
//
//    if (file) {
//    	printf("hiiii file exsits");
//        while (fscanf(file, "%d %d %d %49s %49s %19s %19s %49s %f %d",
//                      &rooms[room_count].room_number,
//                      &rooms[room_count].is_occupied,
//                      &rooms[room_count].is_reserved,
//                      rooms[room_count].guest_name,
//                      rooms[room_count].reserved_by,
//                      rooms[room_count].reservation_date,
//                      rooms[room_count].check_in_date,
//                      rooms[room_count].roomType,
//                      &rooms[room_count].price,
//                      &rooms[room_count].isAvailable) == 10) {
//                      	
//            room_count++;
//            if (room_count >= MAX_ROOMS) break;
//        }
//        fclose(file);
//    } 
//}



void loadRoomsFromFile() {
    FILE *file = fopen(ROOMS_FILE, "r");
    room_count = 0; // Reset room count before loading

    // Check if file opened successfully
    if (!file) {
        perror("Failed to open file");
        return;
    }


    // Read file line by line and parse
    while (room_count < MAX_ROOMS) {
        int result = fscanf(file, "%d %d %d %49s %49s %19s %19s %49s %f %d",
                            &rooms[room_count].room_number,
                            &rooms[room_count].is_occupied,
                            &rooms[room_count].is_reserved,
                            rooms[room_count].guest_name,
                            rooms[room_count].reserved_by,
                            rooms[room_count].reservation_date,
                            rooms[room_count].check_in_date,
                            rooms[room_count].roomType,
                            &rooms[room_count].price,
                            &rooms[room_count].isAvailable);

        // Check if fscanf successfully read all 10 fields
        if (result == 10) {
            room_count++;
        } else if (result != EOF) { // Handle lines with incorrect format
            fprintf(stderr, "Error reading line %d: fscanf returned %d\n", room_count + 1, result);
            break;
        } else {
            // EOF reached
            break;
        }
    }

    fclose(file);
    printf("Finished loading rooms. Total rooms loaded: %d\n", room_count);
}
void saveRoomsToFile() {
    FILE *file = fopen(ROOMS_FILE, "w");
    if (file) {
        int i; for(i =0;i < room_count; i++) {
            fprintf(file, "%d %d %d %s %s %s %s %s %.2f %d\n",
                    rooms[i].room_number,
                    rooms[i].is_occupied,
                    rooms[i].is_reserved,
                    rooms[i].guest_name,
                    rooms[i].reserved_by,
                    rooms[i].reservation_date,
                    rooms[i].check_in_date,
                    rooms[i].roomType,
                    rooms[i].price,
                    rooms[i].isAvailable);
        }
        fclose(file);
    }
}

void loadUsersFromFile() {
    FILE *file = fopen(USERS_FILE, "r");
    user_count = 0;

    if (file) {
        char line[256]; // Buffer to read the entire line
        while (fgets(line, sizeof(line), file) && user_count < MAX_USERS) {
            // Parse each line using sscanf
            if (sscanf(line, "%19s %19s %99s %255s %19s", 
                        users[user_count].username, 
                        users[user_count].password, 
                        users[user_count].email, 
                        users[user_count].name, 
                        users[user_count].usertype) == 5) {
                user_count++;
            } 
        }
        fclose(file);
    } else {
        printf("Users file not found. Initializing with default admin.\n");
        strcpy(users[0].username, "admin");
        strcpy(users[0].password, "admin123");
        strcpy(users[0].email, "admin@example.com");
        strcpy(users[0].name, "Administrator");
        strcpy(users[0].usertype, "admin");
        user_count = 1;
    }
}

void saveUsersToFile() {
    FILE *file = fopen(USERS_FILE, "w");
    if (file) {
        int i; for(i =0;i < user_count; i++) {
            fprintf(file, "%s %s %s %s %s\n",
                    users[i].username,
                    users[i].password,
                    users[i].email,
                    users[i].name,
                    users[i].usertype);
        }
        fclose(file);
    }
}

void LoadFeedbackData() {
    FILE *file = fopen("feedback.txt", "r");
    feedback_count = 0;

    if (file) {
        while (feedback_count < MAX_FEEDBACK && fscanf(file, "%49s\n%199[^\n]\n",
                                                       feedbacks[feedback_count].username,
                                                       feedbacks[feedback_count].comment) == 2) {
            feedback_count++;
            printf("Feedback data loaded successfully. Total feedbacks: %d\n", feedback_count);
        }
        fclose(file);
        
    } else {
        printf("No feedback file found. Starting fresh.\n");
    }
}

void SaveFeedbackData() {
    FILE *file = fopen("feedback.txt", "w");
    if (file) {
    	int i;
        for (i = 0; i < feedback_count; i++) {
            fprintf(file, "%s\n%s\n", feedbacks[i].username, feedbacks[i].comment);
        }
        fclose(file);
        printf("Feedback data saved successfully.\n");
    } else {
        printf("Error: Could not save feedback data to file.\n");
    }
}

#endif // HOTEL_H

