#include <stdio.h>
#include <stdlib.h>
#include "hotel.h"
#include "administration.h"
#include "staff.h"
#include "customer.h"
#include "guest.h"

void mainMenu();

int main() {
    mainMenu();
    return 0;
}

void mainMenu() {
	
	loadUsersFromFile();
	loadRoomsFromFile();
	int choice;
    do {
    	printf("\n**************************************************\n");
		printf("      Welcome to Our Hotel Management System\n");
		printf("**************************************************\n\n");
		printf("Please select your role:\n");
        printf("1. Administrator\n");
        printf("2. Hotel Staff\n");
        printf("3. Customer\n");
        printf("4. Guest\n");
        printf("5. Exit\n");
        printf("\nEnter your choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                adminMenu();
                break;
            case 2:
                staffMenu();  // Assuming this function is implemented in "hotel_staff.h"
                break;
            case 3:
			customerMenu();  // Assuming this function is implemented in "customer.h"
                break;
            case 4:
              guestMenu();  // Assuming this function is implemented in "guest.h"
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
}

