#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include "admin.h"
#include "customer.h"
#include "database.h"

#define MAX_PASS_LENGTH 20
#define ADMIN_FILE "admin.txt"
#define DEFAULT_USERNAME "admin"
#define DEFAULT_PASSWORD "Admin@1234"
#define MAX_BOOKINGS 100
#define MAX_BUSES 20
#define MAX_CUSTOMERS 100
#define MAX_SCHEDULES 100
#define MAX_ROUTES 50
#define MAX_SEATS 40

void clearInputBuffer();
void waitForEnter();
void convertSpacesToUnderscores(char *str);

void customer(char customer_id[]);
void adminLogin();

void generateScheduleID(char *scheduleID);
void generateBusID(char *busID);
void generateBookingID(char *bookingID);
void generateCustomerID(char *customerID);

int main()
{
    chooseRole();
    return 0;
}

int chooseRole(){
    char customer_id[20];
    int choice;
    do{
        printf("\n--- Bus Reservation System ---\n");
        printf("1. System Admin\n");
        printf("2. Customer\n");
        printf("3. Exit\n");
        printf("Choose user type: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1: adminLogin();
                break;
            case 2: customer(customer_id);
                break;
            case 3: printf("Exiting...\n");
                sleep(2);
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    } while (1);
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void waitForEnter() {
    printf("\nPress Enter to return.");
    while (getchar() != '\n'); 
    getchar(); 
}

void convertSpacesToUnderscores(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ') {
            str[i] = '_';
        }
    }
}

void convertUnderscoresToSpace(char* str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == '_') {
            str[i] = ' ';
        }
    }
}

int isValidPassword(const char *password) {
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSymbol = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (ispunct(password[i])) {
            hasSymbol = 1;
        }
    }

    return (hasUpper && hasLower && hasDigit && hasSymbol);
}

