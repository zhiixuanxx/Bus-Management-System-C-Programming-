#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include "admin.h"
#include "database.h"

#define MAX_PASS_LENGTH 20
#define ADMIN_FILE "admin.txt"
#define DEFAULT_USERNAME "Admin1234"
#define DEFAULT_PASSWORD "Admin@1234"
#define MAX_SCHEDULES 100
#define MAX_BUSES 20


void adminLogin(){
    char storedAdminUsn[MAX_PASS_LENGTH], storedAdminPass[MAX_PASS_LENGTH], enteredAdminUsn[MAX_PASS_LENGTH];

    //Open admin.txt in read mode
    FILE *file = fopen(ADMIN_FILE, "r");
    //If admin file is missing, create the file
    if (file == NULL) {
        printf("Admin file missing. Creating with default credentials...\n");
        file = fopen(ADMIN_FILE, "w");
        if (file == NULL) {
            printf("Error creating admin file.\n");
            return;
        }
        //write default credentials into the admin file
        fprintf(file, "%s %s\n",  DEFAULT_USERNAME, DEFAULT_PASSWORD);
        fclose(file);
        file = fopen(ADMIN_FILE, "r");
    }

    fscanf(file, "%s %s", storedAdminUsn, storedAdminPass);
    fclose(file);

    do {
        printf("Enter Admin Username: ");
        scanf("%s", enteredAdminUsn);
        // clear any leftover characters in the input buffer
        clearInputBuffer();

        if (strlen(enteredAdminUsn) == 0 || strlen(enteredAdminUsn) >= MAX_PASS_LENGTH) {
            printf("Invalid username length.\n");
            return;
        }

        if(strcmp(enteredAdminUsn, storedAdminUsn) != 0){
            printf("Incorrect username! Try again.\n");
        }
        else{
            int adminChoice;
            do {
            printf("\n--- Admin Options ---\n");
            printf("1. Enter Password\n");
            printf("2. Change Password\n");
            printf("3. Back\n");
            printf("Choose an option: ");

            if (scanf("%d", &adminChoice) != 1) {
                printf("Invalid input. Please enter a number.\n");
                clearInputBuffer();
                continue;
            }

            clearInputBuffer();

            switch (adminChoice) {
                case 1:
                    enterAdminPassword(enteredAdminUsn);
                    break;
                case 2:
                    changeAdminPassword(enteredAdminUsn);
                    break;
                case 3:
                    printf("Returning to dashboard...\n");
                    return;
                default:
                    printf("Invalid choice. please choose between (1-3): \n");
                    sleep(2);
                }
            } while (adminChoice != 3);
        }
    }while(1);
}

void enterAdminPassword(char *enteredAdminUsn) {
    char storedAdminUsn[MAX_PASS_LENGTH], storedAdminPass[MAX_PASS_LENGTH], enteredAdminPass[MAX_PASS_LENGTH];
    //open admin file in read mode
    FILE *file = fopen(ADMIN_FILE, "r");
    if (file == NULL) {
        printf("Error reading admin file!\n");
        return;
    }

    fscanf(file, "%s %s", storedAdminUsn, storedAdminPass);
    fclose(file);
    storedAdminPass[strcspn(storedAdminPass, "\n")] = '\0';

    do {
        printf("Enter Admin Password: ");
        if (scanf("%s", enteredAdminPass) != 1) {
            printf("Invalid input. Try again.\n");
            continue;
        }

        clearInputBuffer();
        enteredAdminPass[strcspn(enteredAdminPass, "\n")] = '\0';
        if (strcmp(enteredAdminPass, storedAdminPass) != 0) {
            printf("Incorrect password! Try again.\n");
        }
    } while (strcmp(enteredAdminPass, storedAdminPass) != 0);

    printf("Login successful!\n");
    adminMenu();
}

void changeAdminPassword(char *enteredAdminUsn) {
    char storedAdminUsn[MAX_PASS_LENGTH], storedAdminPass[MAX_PASS_LENGTH], newAdminPass[MAX_PASS_LENGTH];
    //open admin file in read mode
    FILE *file = fopen(ADMIN_FILE, "r");
    if (file == NULL) {
        printf("Error: Unable to open admin file!\n");
        return;
    }

    fscanf(file, "%s %s", storedAdminUsn, storedAdminPass);
    fclose(file);

    //keep asking for a new password until a valid one is entered
    while (1) {
        printf("Enter New Admin Password: ");
        scanf("%s", newAdminPass);
        clearInputBuffer();

        //validation for the new password
        if (strcmp(newAdminPass, storedAdminPass) == 0) {
            printf("Error: New password cannot be the same as the old password!\n");
        } else if (strcmp(newAdminPass, DEFAULT_PASSWORD) == 0) {
            printf("Error: New password cannot be the same as the default password!\n");
        } else if (! isValidPassword(newAdminPass)){
            printf("Error: Password must contain at least one uppercase letter, one lowercase letter, one number, and one symbol!\n");
        }else{
            break;
        }
    }
    //open admin file in write mode
    file = fopen(ADMIN_FILE, "w");
    if (file == NULL) {
        printf("Error updating password.\n");
        return;
    }
    //update the entered username and new passwrd into file
    fprintf(file, "%s %s\n", enteredAdminUsn, newAdminPass);
    fclose(file);

    printf("Admin password changed successfully!\n");
    adminLogin();
}

void adminMenu() {

    int adminChoice;

    //keep showing the admin menu until the admin chooses to logout
    while (1) {
        printf("\n--- Admin Menu ---\n");
        printf("1. Bus Schedule Management\n");
        printf("2. Bus Management\n");
        printf("3. Route Management\n");
        printf("4. View Bookings\n");
        printf("5. Generate Report\n");
        printf("6. Notification and Announcement\n");
        printf("7. Logout\n");
        printf("Enter your choice: ");

        if (scanf("%d", &adminChoice) != 1) {
                    printf("Invalid input. Please enter a number between 1 and 7.\n");
                    clearInputBuffer();
                    continue;
                }
        
        clearInputBuffer();

        //call the relevant function based on the admin's choice
        switch (adminChoice) {
            case 1: busScheduleManagement(); break;
            case 2: busManagement(); break;
            case 3: routeManagement();break;
            case 4: viewBookings(); break;
            case 5: generateReport(); break;
            case 6: adminSendNotification();break;
            case 7: printf("Logging out...\n");
                    sleep(2);
                    chooseRole();
                    return;
            default: printf("Invalid choice. Please choose between 1 and 7.\n");
        }
    }
}

void busManagement() {
    int choice;
    char input[10];

    while (1) {
        printf("\n--- Bus Management ---\n");
        printf("1. Register Bus\n");
        printf("2. Update Bus Details\n");
        printf("3. Exit\n");
        printf("Choose an option: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error.Please try again.\n");
            continue;
        }

        if (sscanf(input, "%d", &choice) != 1 || choice < 1 || choice > 3) {
            printf("Invalid choice. Please enter a number between 1 and 3.\n");
            continue;
        }

        switch (choice) {
            case 1:
                registerBus();
                break;
            case 2:
                updateBusDetails();
                break;
            case 3:
                printf("Exiting Bus Management...\n");
                sleep(2);
                return; // Go back to adminMenu() wherever it was called
        }
    }
}

void generateBusID(char *bus_id)
{
    FILE *file = fopen("bus.txt", "r");
    int maxID = 0, foundIDs[100] = {0}; // To track missing IDs
    char line[100];

    if (file != NULL)
    {
        while (fgets(line, sizeof(line), file))
        {
            char temp_id[10];
            sscanf(line, "%9[^|]", temp_id); // Extract only the Bus ID part before the first '|'

            if (strncmp(temp_id, "BUS", 3) == 0)
            {
                int num;
                sscanf(temp_id + 3, "%d", &num); // Extract number from "BUSxx"
                if (num >= 1 && num < 100)
                    foundIDs[num] = 1;

                if (num > maxID)
                    maxID = num;
            }
        }
        fclose(file);
    }

    // Find the first missing ID from 1 to maxID
    int newID = 1;
    for (int i = 1; i <= maxID; i++)
    {
        if (foundIDs[i] == 0)
        {
            newID = i;
            break;
        }
        newID = maxID + 1; // No missing ID, assign next ID
    }

    sprintf(bus_id, "BUS%02d", newID);
}

void registerBus() {
    struct Bus bus;
    FILE *file = fopen("bus.txt", "a");

    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    // Auto-generate Bus ID
    generateBusID(bus.bus_id);
    printf("Generated Bus ID: %s\n", bus.bus_id);

    // Prompt for Bus Plate with validation
    do {
        printf("Enter Bus Plate (e.g., ABC1234): ");
        if (scanf("%s", bus.bus_plate) != 1) {
            printf("Failed to read bus plate\n");
            fclose(file);
            return;
        }

        clearInputBuffer();

        // Validate Bus Plate
        if (!isValidBusPlate(bus.bus_plate)) {
            printf("Invalid Bus Plate. Bus Plate must contain both letters and numbers.\n");
        }

    } while (!isValidBusPlate(bus.bus_plate));

    // Prompt for Bus Capacity
    while(1){
        printf("Enter Bus Capacity: ");
        if (scanf("%d", &bus.bus_capacity) != 1) {
            printf("Invalid input. Please enter a valid number.\n");
            clearInputBuffer();
            continue;
        }

        if (bus.bus_capacity <= 0) {
            printf("Bus capacity must be a positive number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();
        break;
    }
    // Set bus status to "Not_in_Service"
    strcpy(bus.bus_status, "Not_in_Service");

    // Save bus details to file
    fprintf(file, "%s|%s|%d|%s\n", bus.bus_id, bus.bus_plate, bus.bus_capacity, bus.bus_status);

    convertUnderscoresToSpace(bus.bus_status);
    // Print bus details
    printf("\nBus registered successfully!\n");
    printf("Bus ID: %s\n", bus.bus_id);
    printf("Bus Plate: %s\n", bus.bus_plate);
    printf("Bus Capacity: %d\n", bus.bus_capacity);
    printf("Bus Status: %s\n", bus.bus_status);

    fclose(file);
    waitForEnter();
}

void updateBusDetails() {
    struct Bus bus_to_update;
    FILE *file = fopen("bus.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");

    if (!file) {
        perror("Error opening bus.txt");
        return;
    }
    if (!tempFile) {
        perror("Error creating temp.txt");
        fclose(file);
        return;
    }

    // Read all buses and display the list
    printf("\n--- Current Bus List ---\n");
    printf(" Bus ID  | Plate    | Capacity | Status\n");
    printf("-----------------------------------------\n");
    struct Bus displayBus;
    rewind(file);
    char line[300];

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%9[^|]|%9[^|]|%d|%29[^\n]",
                   displayBus.bus_id, displayBus.bus_plate, &displayBus.bus_capacity, displayBus.bus_status) == 4) {

            trimWhitespace(displayBus.bus_id);
            trimWhitespace(displayBus.bus_plate);
            trimWhitespace(displayBus.bus_status);

            char readable_status[50];
            strcpy(readable_status, displayBus.bus_status);
            convertUnderscoresToSpace(readable_status);

            printf(" %-6s | %-8s | %-8d | %-15s\n", displayBus.bus_id, displayBus.bus_plate, displayBus.bus_capacity, readable_status);
        }
    }

    // Prompt for Bus ID to update and find it
    printf("\nEnter the Bus ID to update: ");
    char chosenBusID[10];
    scanf("%9s", chosenBusID);
    clearInputBuffer();
    trimWhitespace(chosenBusID);

    for (int i = 0; chosenBusID[i]; i++) {
        chosenBusID[i] = toupper((unsigned char)chosenBusID[i]);
    }

    int found = 0;
    rewind(file); // Go back to the start for searching

    while (fgets(line, sizeof(line), file)) {
        struct Bus searchBus;
        if(sscanf(line, "%9[^|]|%9[^|]|%d|%29[^\n]",
                   searchBus.bus_id, searchBus.bus_plate, &searchBus.bus_capacity, searchBus.bus_status)  == 4) {
            trimWhitespace(searchBus.bus_id);
            trimWhitespace(searchBus.bus_plate);
            trimWhitespace(searchBus.bus_status);

            if (strcasecmp(searchBus.bus_id, chosenBusID) == 0) {
                strcpy(bus_to_update.bus_id, searchBus.bus_id);
                strcpy(bus_to_update.bus_plate, searchBus.bus_plate);
                bus_to_update.bus_capacity = searchBus.bus_capacity;
                strcpy(bus_to_update.bus_status, searchBus.bus_status);
                found = 1;
                break;
            }
        }
    }

    if (!found) {
        printf("Error: Bus ID '%s' not found.\n", chosenBusID);
        fclose(file);
        fclose(tempFile);
        return;
    }

    // Display options to update
    printf("\nBus ID '%s' found!\n", bus_to_update.bus_id);
    printf("Select the field to update:\n");
    printf("1. Bus Plate: %s\n", bus_to_update.bus_plate);
    printf("2. Bus Capacity: %d\n", bus_to_update.bus_capacity);
    char readable_status_current[50];
    strcpy(readable_status_current, bus_to_update.bus_status);
    convertUnderscoresToSpace(readable_status_current);
    printf("3. Bus Status: %s\n", readable_status_current);
    printf("4. Cancel\n");
    printf("Enter your choice: ");
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();

    switch (choice) {
        case 1:
            do {
                printf("Enter new Bus Plate: ");
                scanf("%9s", bus_to_update.bus_plate);
                clearInputBuffer();
                trimWhitespace(bus_to_update.bus_plate);
                if (!isValidBusPlate(bus_to_update.bus_plate)) {
                    printf("Invalid Bus Plate. Bus Plate must contain both letters and numbers.\n");
                }
            } while (!isValidBusPlate(bus_to_update.bus_plate));
            break;
        case 2:
            while (1) {
                printf("Enter new Bus Capacity: ");
                if (scanf("%d", &bus_to_update.bus_capacity) != 1 || bus_to_update.bus_capacity <= 0) {
                    printf("Invalid capacity. Please enter a positive number.\n");
                    clearInputBuffer();
                    continue;
                }
                clearInputBuffer();
                break;
            }
            break;
        case 3:
            printf("Enter new Bus Status (e.g., On_Duty): ");
            scanf("%29s", bus_to_update.bus_status);
            convertSpacesToUnderscores(bus_to_update.bus_status);
            clearInputBuffer();
            trimWhitespace(bus_to_update.bus_status);
            
            break;
        case 4:
            printf("Update canceled.\n");
            fclose(file);
            fclose(tempFile);
            return;
        default:
            printf("Invalid choice!\n");
            fclose(file);
            fclose(tempFile);
            return;
    }

    // Rewrite all buses to temporary file
    struct Bus fileBus;
    rewind(file); // Go back to the start of the original file

    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%9[^|]|%9[^|]|%d|%29[^\n]",
                   fileBus.bus_id, fileBus.bus_plate, &fileBus.bus_capacity, fileBus.bus_status) == 4) {

            trimWhitespace(fileBus.bus_id);
            trimWhitespace(fileBus.bus_plate);
            trimWhitespace(fileBus.bus_status);

            if (strcmp(fileBus.bus_id, chosenBusID) == 0) {
                // Write the updated bus details
                fprintf(tempFile, "%s|%s|%d|%s\n",
                         bus_to_update.bus_id, bus_to_update.bus_plate,
                         bus_to_update.bus_capacity, bus_to_update.bus_status);
            } else {
                // Write the unchanged bus details
                fprintf(tempFile, "%s|%s|%d|%s\n",
                         fileBus.bus_id, fileBus.bus_plate, fileBus.bus_capacity, fileBus.bus_status);
            }
        }
        else {
            fputs(line, tempFile); 
        }
    }

    // Close both files
    fclose(file);
    fclose(tempFile);

    remove("bus.txt");
    if (rename("temp.txt", "bus.txt") != 0) {
        perror("Error renaming temporary file");
    } else {
         printf("Bus details updated successfully!\n");
    }

    waitForEnter();
    return;
}

int isValidBusPlate(char *plate) {
    int hasAlpha = 0, hasDigit = 0;
    int len = strlen(plate);

    // Check if the bus plate contains both letters and numbers
    for (int i = 0; i < len; i++) {
        plate[i] = toupper(plate[i]); // Convert to uppercase
        if (isalpha(plate[i])) hasAlpha = 1;
        if (isdigit(plate[i])) hasDigit = 1;
    }
    return hasAlpha && hasDigit;
}

void showAvailableBuses(const char *date) {
    FILE *bFile = fopen("bus.txt", "r");
    if (bFile == NULL) {
        printf("Error opening bus file.\n");
        return;
    }

    struct Bus b;
    printf("\n%-10s%-15s%-10s%-15s\n", "Bus ID", "Plate Number", "Capacity", "Status");
    printf("--------------------------------------------------\n");

    while (fscanf(bFile, "%9[^|]|%9[^|]|%d|%29[^|\n]\n", b.bus_id, b.bus_plate, &b.bus_capacity, b.bus_status) == 4) {
        printf("%-10s%-15s%-10d%-15s\n", b.bus_id, b.bus_plate, b.bus_capacity, b.bus_status);
    }

    fclose(bFile);
}

void showAvailableRoute()
{
    FILE *file = fopen("route.txt", "r");
    struct Route r;

    if (file == NULL) {
        printf("Error opening route file!\n");
        return;
    }

    printf("\n%-8s | %-18s | %-18s | %-8s\n", "Route ID", "Departure", "Arrival", "Duration");
    printf("---------------------------------------------------------------\n");

    while (fscanf(file, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n", r.route_id, r.departure, r.arrival, r.routeTime) == 4) {
        trimWhitespace(r.route_id);
        trimWhitespace(r.departure);
        trimWhitespace(r.arrival);
        trimWhitespace(r.routeTime);
        convertUnderscoresToSpace(r.departure);
        convertUnderscoresToSpace(r.arrival);

        printf("%-8s | %-18s | %-18s | %-8s\n", r.route_id, r.departure, r.arrival, r.routeTime);
    }

    fclose(file);
}

void routeManagement() {
    int choice;
    char input[10];

    while (1) {
        printf("\n--- Route Management ---\n");
        printf("1. Add Route\n");
        printf("2. Update Route\n");
        printf("3. Delete Route\n");
        printf("4. Exit Route Management\n");
        printf("Choose an option: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error.\n");
            continue;
        }

        if (sscanf(input, "%d", &choice) != 1 || choice < 1 || choice > 4) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                addRoute();
                break;
            case 2:
                updateRoute();
                break;
            case 3:
                deleteRoute();
                break;
            case 4:
                printf("Exiting Route Management...\n");
                sleep(2);
                return;
        }
    }
}

void addRoute()
{
    struct Route r;
    FILE *file = fopen("route.txt", "a");

    if (file == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    //Auto generate Bus ID
    generateRouteID(r.route_id);
    printf("Generated Route ID: %s\n", r.route_id);

    // Prompt for Departure
    while (1) {
        printf("Enter Departure Location: ");
        fgets(r.departure, sizeof(r.departure), stdin);
        r.departure[strcspn(r.departure, "\n")] = '\0'; // remove newline

        if (strlen(r.departure) == 0) {
            printf("Departure location cannot be empty. Please try again.\n");
            continue;
        }

        convertSpacesToUnderscores(r.departure);
        break;
    }
    
        // Prompt for Arrival
    while (1) {
        printf("Enter Arrival Location: ");
        fgets(r.arrival, sizeof(r.arrival), stdin);
        r.arrival[strcspn(r.arrival, "\n")] = '\0';

        if (strlen(r.arrival) == 0) {
            printf("Arrival location cannot be empty. Please try again.\n");
            continue;
        }

        convertSpacesToUnderscores(r.arrival);

        if (strcmp(r.departure, r.arrival) == 0) {
            printf("Error: Departure and Arrival cannot be the same.\n");
            continue;
        }
        break;
    }

    // Prompt for Route Duration (HH:MM)
    while (1) {
        printf("Enter Route Duration (HH:MM): ");
        fgets(r.routeTime, sizeof(r.routeTime), stdin);
        r.routeTime[strcspn(r.routeTime, "\n")] = '\0';

        // Basic format validation: HH:MM
        int h, m;
        if (sscanf(r.routeTime, "%2d:%2d", &h, &m) == 2 && h >= 0 && h <= 23 && m >= 0 && m <= 59) {
            break;
        } else {
            printf("Invalid time format. Please use HH:MM (24-hour).\n");
        }
    }

    // Save route to file
    fprintf(file, "%s|%s|%s|%s\n", r.route_id, r.departure, r.arrival, r.routeTime);
    fclose(file);

    // Success message
    printf("\nRoute added successfully!\n");
    printf("Route ID   : %s\n", r.route_id);
    printf("Departure  : %s\n", r.departure);
    printf("Arrival    : %s\n", r.arrival);
    printf("Route Time : %s\n", r.routeTime);
    
    waitForEnter();
}

void generateRouteID(char* id) {
    FILE *file = fopen("route.txt", "r");
    int maxID = 0;
    char temp[100];

    if (file) {
        while (fgets(temp, sizeof(temp), file)) {
            if (temp[0] == 'R') {
                int idNum = 0;
                sscanf(temp, "R%d", &idNum);
                if (idNum > maxID) maxID = idNum;
            }
        }
        fclose(file);
    }

    sprintf(id, "R%03d", maxID + 1);
}

void updateRoute()
{
    char id[10];
    struct Route r;
    int found = 0;

    FILE *file = fopen("route.txt", "r");
    if (file == NULL) {
        printf("Error opening route.txt!\n");
        waitForEnter();
        return;
    }

    printf("\n======= Existing Routes =======\n");
    printf("%-8s | %-18s | %-18s | %-8s\n", "Route ID", "Departure", "Arrival", "Duration");
printf("---------------------------------------------------------------\n");
    while (fscanf(file, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n", r.route_id, r.departure, r.arrival, r.routeTime) == 4) {
        printf("%-8s | %-18s | %-18s | %8s\n", r.route_id, r.departure, r.arrival, r.routeTime);
    }
    fclose(file);

    printf("\nEnter Route ID to update (or type 'CANCEL' to abort): ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0'; 

    for (int i = 0; id[i]; i++) {
        id[i] = toupper((unsigned char)id[i]);
    }

    // remove newline
    if (strcasecmp(id, "cancel") == 0) {
        printf("Update cancelled.\n");
        waitForEnter();
        return;
    }

    file = fopen("route.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL) {
        printf("Error opening files!\n");
        waitForEnter();
        return;
    }

    while (fscanf(file, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n", r.route_id, r.departure, r.arrival, r.routeTime) == 4) {
        if (strcmp(id, r.route_id) == 0) {
            found = 1;

            printf("\n--- Updating Route ID: %s ---\n", r.route_id);

            while (1) {
                char dep[50];
                strcpy(dep, r.departure);
                convertUnderscoresToSpace(dep);
                printf("Current Departure: %s\nEnter new Departure Location: ", dep);
                fgets(r.departure, sizeof(r.departure), stdin);
                r.departure[strcspn(r.departure, "\n")] = '\0';
                trimWhitespace(r.departure);

                if (strlen(r.departure) == 0) {
                    printf("Departure cannot be empty.\n");
                    continue;
                }
                convertSpacesToUnderscores(r.departure);
                break;
            }

            while (1) {
                char arr[50];
                strcpy(arr, r.arrival);
                convertUnderscoresToSpace(arr);
                printf("Current Arrival: %s\nEnter new Arrival Location: ", arr);
                fgets(r.arrival, sizeof(r.arrival), stdin);
                r.arrival[strcspn(r.arrival, "\n")] = '\0';
                trimWhitespace(r.arrival);

                if (strlen(r.arrival) == 0) {
                    printf("Arrival cannot be empty.\n");
                    continue;
                }

                convertSpacesToUnderscores(r.arrival);

                if (strcmp(r.departure, r.arrival) == 0) {
                    printf("Error: Departure and Arrival cannot be the same.\n");
                    continue;
                }
                break;
            }

            while (1) {
                printf("Current Duration: %s\nEnter new Route Duration (HH:MM): ", r.routeTime);
                fgets(r.routeTime, sizeof(r.routeTime), stdin);
                r.routeTime[strcspn(r.routeTime, "\n")] = '\0';

                int h, m;
                char extra[10];
                if (sscanf(r.routeTime, "%2d:%2d", &h, &m) == 2 && h >= 0 && h <= 23 && m >= 0 && m <= 59) {
                    break;
                } else {
                    printf("Invalid time format. Please use HH:MM (24-hour).\n");
                }
            }
        }

        fprintf(temp, "%s|%s|%s|%s\n", r.route_id, r.departure, r.arrival, r.routeTime);
    }

    fclose(file);
    fclose(temp);

    remove("route.txt");
    rename("temp.txt", "route.txt");

    if (found) {
        printf("\nRoute updated successfully!\n");
    } else {
        printf("\nRoute ID '%s' not found!\n", id);
        sleep(1);
        return;
    }

    waitForEnter();
}

void deleteRoute()
{
    char id[10];
    struct Route r;
    int found = 0;

    FILE *file = fopen("route.txt", "r");

    if (file == NULL) {
        printf("Error opening route.txt!\n");
        waitForEnter();
        return;
    }

    printf("\n======= Existing Routes =======\n");
printf("%-8s | %-18s | %-18s | %-8s\n", "Route ID", "Departure", "Arrival", "Duration");
printf("---------------------------------------------------------------\n");

    while (fscanf(file, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n", r.route_id, r.departure, r.arrival, r.routeTime) == 4) {
        printf("%-8s | %-18s | %-18s | %-8s\n", r.route_id, r.departure, r.arrival, r.routeTime);
    }

    fclose(file);

    printf("\nEnter Route ID to delete (or type 'CANCEL' to abort): ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0'; // remove newline

    for (int i = 0; id[i]; i++) {
        id[i] = toupper((unsigned char)id[i]);
    }

    if (strcasecmp(id, "cancel") == 0) {
        printf("Delete cancelled.\n");
        waitForEnter();
        return;
    }

    file = fopen("route.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL) {
        printf("File error!\n");
        waitForEnter();
        return;
    }

    while (fscanf(file, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n", r.route_id, r.departure, r.arrival, r.routeTime) == 4) {
        if (strcmp(id, r.route_id) == 0) {
            found = 1;
            printf("\nDeleted Route: %s | %s -> %s | Duration: %s\n",
                   r.route_id, r.departure, r.arrival, r.routeTime);
            printf("Route delete successfully!\n");
            continue; // skip writing to temp.txt
        }

        fprintf(temp, "%s|%s|%s|%s\n", r.route_id, r.departure, r.arrival, r.routeTime);
    }

    fclose(file);
    fclose(temp);

    remove("route.txt");
    rename("temp.txt", "route.txt");

    if (!found) {
        printf("Route ID '%s' not found!\n", id);
        sleep(1);
        return;
    }

    waitForEnter();
}

int busScheduleManagement(){
    int option;

    do{
        printf("\n--- Bus Schedule Management ---\n");
        printf("1. Add Bus Schedule\n");
        printf("2. View Bus Schedule\n");
        printf("3. Update Bus Schedule\n");
        printf("4. Delete Bus Schedule\n");
        printf("5. Back\n");
        printf("Enter your option: ");
        scanf("%d", &option);
        clearInputBuffer();

    switch(option){
        case 1:
            addSchedule();
            break;
        case 2:
            viewSchedule();
            break;
        case 3:
            updateSchedule();
            break;
        case 4:
            deleteSchedule();
            break;
        case 5:
            adminMenu();
            break;
        default:
            printf("Invalid choice. Try again.\n");
            break;
        }
    }while (option != 5);
}

void generateScheduleID(char *schedule_id)
{
    FILE *file = fopen("schedule.txt", "r");
    int maxID = 0, missingID = -1;
    char line[100], temp_id[10];

    if (file != NULL)
    {
        while (fgets(line, sizeof(line), file))
        {
            sscanf(line, "%s", temp_id); // Extract the first word from the line
            temp_id[strcspn(temp_id, "\n")] = 0; // Remove newline

            if (strncmp(temp_id, "SCH", 3) == 0)
            {
                int num;
                sscanf(temp_id + 3, "%d", &num);

                if (num > maxID)
                {
                    // Detect missing ID before updating maxID
                    if (missingID == -1 && num != maxID + 1 && maxID > 0)
                        missingID = maxID + 1;

                    maxID = num;
                }
            }
        }
        fclose(file);
    }

    int newID = (missingID != -1) ? missingID : maxID + 1;
    sprintf(schedule_id, "SCH%02d", newID);
}

void addSchedule() {
    struct Schedule s;
    struct Bus b;
    struct Route r;
    int routeFound = 0;
    int conflictFound = 0;

    FILE *bFile = fopen("bus.txt", "r");
    FILE *sFile = fopen("schedule.txt", "a");
    FILE *rFile = fopen("route.txt", "r");

    if (bFile == NULL || sFile == NULL || rFile == NULL) {
        printf("Error opening file!\n");
        return;
    }

    generateScheduleID(s.schedule_id);

    // Validate date input
    while (1) {
        printf("Enter Date (DD/MM/YYYY): ");
        scanf("%s", s.date);
        clearInputBuffer();

        int day, month, year;
        if (sscanf(s.date, "%2d/%2d/%4d", &day, &month, &year) == 3 &&
            day >= 1 && day <= 31 && month >= 1 && month <= 12 && year >= 2024)
            break;
        printf("Invalid date format! Please enter in DD/MM/YYYY.\n");
    }

    showAvailableBuses(s.date);  // This will display buses before adding the schedule

    // Validate Bus ID
    int validBus = 0;
    while (!validBus) {
        printf("\nEnter Bus ID to arrange schedule: ");
        scanf("%s", s.bus_id);
        clearInputBuffer();

        for (int i = 0; s.bus_id[i]; i++) {
            s.bus_id[i] = toupper((unsigned char)s.bus_id[i]);
        }

        rewind(bFile);  // Ensure file pointer is reset
        while (fscanf(bFile, "%9[^|]|%9[^|]|%d|%29[^|\n]\n", b.bus_id, b.bus_plate, &b.bus_capacity, b.bus_status) == 4) {
            if (strcmp(s.bus_id, b.bus_id) == 0) {
                validBus = 1;
                s.available_seat = b.bus_capacity;
                break;
            }
        }

        if (!validBus) {
            printf("Invalid Bus ID! Please enter a valid Bus ID from the list.\n");
        }
    }

    showAvailableRoute();  // Assuming this shows routes correctly

    // Validate Route ID
    while (1) {
        printf("Enter Route ID: ");
        scanf("%s", s.route_id);
        clearInputBuffer();

        for (int i = 0; s.route_id[i]; i++) {
            s.route_id[i] = toupper((unsigned char)s.route_id[i]);
        }

        rewind(rFile);  // Ensure file pointer is reset
        while (fscanf(rFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n", r.route_id, r.departure, r.arrival, r.routeTime) == 4) {
            if (strcmp(s.route_id, r.route_id) == 0) {
                routeFound = 1;
                break;
            }
        }

        if (routeFound) break;
        printf("Invalid Route ID! Please enter a valid Route ID.\n");
    }
    fclose(rFile);

    // Validate departure time
    while (1) {
        printf("Enter Departure Time (HH:MM): ");
        scanf("%s", s.departure_time);
        clearInputBuffer();

        int h, m;
        if (sscanf(s.departure_time, "%2d:%2d", &h, &m) == 2 && h >= 0 && h < 24 && m >= 0 && m < 60)
            break;
        printf("Invalid time format! Please enter in HH:MM (24-hour format).\n");
    }

    // Calculate arrival time
    int dep_hour, dep_min, route_hour, route_min, arr_hour, arr_min;
    sscanf(s.departure_time, "%d:%d", &dep_hour, &dep_min);
    sscanf(r.routeTime, "%d:%d", &route_hour, &route_min);
    arr_hour = dep_hour + route_hour;
    arr_min = dep_min + route_min;

    if (arr_min >= 60) {
        arr_hour += arr_min / 60;
        arr_min = arr_min % 60;
    }
    if (arr_hour >= 24) {
        arr_hour %= 24;
    }

    sprintf(s.arrival_time, "%02d:%02d", arr_hour, arr_min);
    printf("Arrival Time (HH:MM): %s\n", s.arrival_time);

    // Auto-fill available seats by reading bus capacity
    s.available_seat = -1;
    rewind(bFile);  // Ensure file pointer is reset
    while (fscanf(bFile, "%9[^|]|%9[^|]|%d|%29[^|\n]\n", b.bus_id, b.bus_plate, &b.bus_capacity, b.bus_status) == 4) {
        if (strcmp(s.bus_id, b.bus_id) == 0) {
            s.available_seat = b.bus_capacity;
            break;
        }
    }
    fclose(bFile);

    if (s.available_seat == -1) {
        printf("Error: Invalid Bus ID! Bus not found.\n");
        return;
    }

    printf("Available Seats: %d\n", s.available_seat);

    // Validate price input
    while (1) {
        printf("Enter price: ");
        if (scanf("%f", &s.price) != 1 || s.price <= 0) {
            printf("Invalid price! Please enter a positive number.\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    }

    // Check for schedule conflicts before adding
    int tripCount = 0;
    FILE *scheduleFile = fopen("schedule.txt", "r");
    struct Schedule temp;

    while (fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                  temp.schedule_id, temp.bus_id, temp.route_id, temp.date,
                  temp.departure_time, temp.arrival_time,
                  &temp.available_seat, &temp.price) == 8) {

        if (strcmp(temp.bus_id, s.bus_id) == 0 && strcmp(temp.date, s.date) == 0) {
            tripCount++;

            // Check for time conflict (overlapping schedules)
            int temp_dep_hour, temp_dep_min, temp_arr_hour, temp_arr_min;
            int new_dep_hour, new_dep_min, new_arr_hour, new_arr_min;

            // Parse existing schedule times
            sscanf(temp.departure_time, "%d:%d", &temp_dep_hour, &temp_dep_min);
            sscanf(temp.arrival_time, "%d:%d", &temp_arr_hour, &temp_arr_min);

            // Parse new schedule times
            sscanf(s.departure_time, "%d:%d", &new_dep_hour, &new_dep_min);
            sscanf(s.arrival_time, "%d:%d", &new_arr_hour, &new_arr_min);

            // Check if schedules overlap
            if ((new_dep_hour < temp_arr_hour || (new_dep_hour == temp_arr_hour && new_dep_min < temp_arr_min)) &&
                (new_arr_hour > temp_dep_hour || (new_arr_hour == temp_dep_hour && new_arr_min > temp_dep_min))) {
                conflictFound = 1;
                break;
            }
        }
    }
    fclose(scheduleFile);

    if (conflictFound) {
        printf("Error: Schedule conflict detected! The bus already has a schedule at this time.\n");
        // Instead of recursive call, prompt user to try again
        addSchedule();
        return;  // Prevent further processing if conflict occurs
    }

    // Add the new schedule
    fprintf(sFile, "%s|%s|%s|%s|%s|%s|%d|%.2f\n",
            s.schedule_id, s.bus_id, s.route_id, s.date,
            s.departure_time, s.arrival_time,
            s.available_seat, s.price);
    fclose(sFile);

    updateBusStatus(s.bus_id, "In Service");

    printf("Bus schedule added successfully!\n");
    sleep(2);
}

void updateBusStatus(const char *bus_id, const char *new_status) {
    struct Bus bus;
    FILE *busFile = fopen("bus.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    FILE *scheduleFile = fopen("schedule.txt", "r");

    if (!busFile || !tempFile) {
        printf("Error opening bus or temp file!\n");
        return;
    }

    int hasSchedule = 0;

    // Check if this bus has any schedule
    if (scheduleFile) {
        struct Schedule s;
        while (fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      s.schedule_id, s.bus_id, s.route_id, s.date,
                      s.departure_time, s.arrival_time,
                      &s.available_seat, &s.price) == 8) {

            if (strcmp(s.bus_id, bus_id) == 0) {
                hasSchedule = 1;
                break;
            }
        }
        fclose(scheduleFile);
    }

    // Now update the bus status depending on schedule existence
    while (fscanf(busFile, "%9[^|]|%9[^|]|%d|%29[^\n]\n", bus.bus_id, bus.bus_plate, &bus.bus_capacity, bus.bus_status) == 4) {
        if (strcmp(bus.bus_id, bus_id) == 0) {
            if (hasSchedule)
                strcpy(bus.bus_status, "In Service");
            else
                strcpy(bus.bus_status, "Not In Service");
        }
        fprintf(tempFile, "%s|%s|%d|%s\n", bus.bus_id, bus.bus_plate, bus.bus_capacity, bus.bus_status);
    }

    fclose(busFile);
    fclose(tempFile);
    remove("bus.txt");
    rename("temp.txt", "bus.txt");
}


void viewSchedule() {
    struct Schedule schedules[100];
    struct Bus buses[100];
    struct Route routes[100];

    int scheduleCount = 0, busCount = 0, routeCount = 0;

    FILE *sFile = fopen("schedule.txt", "r");
    FILE *bFile = fopen("bus.txt", "r");
    FILE *rFile = fopen("route.txt", "r");

    if (!sFile || !bFile || !rFile) {
        printf("Error opening one or more files!\n");
        return;
    }

    char line[256];

    // Load schedule
    while (fgets(line, sizeof(line), sFile)) {
        trimNewline(line);
        sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f",
            schedules[scheduleCount].schedule_id,
            schedules[scheduleCount].bus_id,
            schedules[scheduleCount].route_id,
            schedules[scheduleCount].date,
            schedules[scheduleCount].departure_time,
            schedules[scheduleCount].arrival_time,
            &schedules[scheduleCount].available_seat,
            &schedules[scheduleCount].price);
        scheduleCount++;
    }

    // Load buses
    while (fgets(line, sizeof(line), bFile)) {
        trimNewline(line);
        sscanf(line, "%9[^|]|%9[^|]|%d|%29[^|]",
            buses[busCount].bus_id,
            buses[busCount].bus_plate,
            &buses[busCount].bus_capacity,
            buses[busCount].bus_status);
        busCount++;
    }

    // Load routes
    while (fgets(line, sizeof(line), rFile)) {
        trimNewline(line);
        sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]",
            routes[routeCount].route_id,
            routes[routeCount].departure,
            routes[routeCount].arrival,
            routes[routeCount].routeTime);
        routeCount++;
    }

    fclose(sFile);
    fclose(bFile);
    fclose(rFile);

    printf("\n=========== Bus Schedules ===========\n");
    printf("%-11s | %-9s | %-12s | %-12s | %-10s | %-8s | %-8s | %-15s | %-10s\n",
           "Schedule ID", "Bus Plate", "From", "To", "Date", "Dep Time", "Arr Time", "Available Seats", "Price (RM)");
    printf("----------------------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < scheduleCount; i++) {
        char *bus_plate = "UNKNOWN";
        char *departure = "UNKNOWN";
        char *arrival = "UNKNOWN";
    
        // Match bus
        for (int j = 0; j < busCount; j++) {
            if (strcmp(schedules[i].bus_id, buses[j].bus_id) == 0) {
                bus_plate = buses[j].bus_plate;
                break;
            }
        }
    
        // Match route
        for (int k = 0; k < routeCount; k++) {
            char *route_id = trimNewline(routes[k].route_id); // Trim route_id
            if (strcmp(schedules[i].route_id, route_id) == 0) {
                departure = routes[k].departure;
                arrival = routes[k].arrival;
                break;
            }
        }
    
        // Print
        printf("%-11s | %-9s | %-12s | %-12s | %-10s | %-8s | %-8s | %-15d | %.2f\n",
               schedules[i].schedule_id, bus_plate, departure, arrival,
               schedules[i].date, schedules[i].departure_time, schedules[i].arrival_time,
               schedules[i].available_seat, schedules[i].price);
    }
    
    waitForEnter();
}

void updateSchedule() {
    struct Schedule schedules[100];
    struct Route routes[100];
    struct Bus buses[100];
    int count = 0, routeCount = 0, busCount = 0, found = 0;
    char target_id[10];
    char line[300];

    FILE *file = fopen("schedule.txt", "r");
    FILE *routeFile = fopen("route.txt", "r");
    FILE *busFile = fopen("bus.txt", "r");

    if (!file || !routeFile || !busFile) {
        printf("Error opening one of the required files!\n");
        return;
    }

    while (fscanf(file, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                  schedules[count].schedule_id, schedules[count].bus_id,
                  schedules[count].route_id, schedules[count].date,
                  schedules[count].departure_time, schedules[count].arrival_time,
                  &schedules[count].available_seat, &schedules[count].price) == 8) {
        trimWhitespace(schedules[count].schedule_id);
        trimWhitespace(schedules[count].bus_id);
        trimWhitespace(schedules[count].route_id);
        trimWhitespace(schedules[count].date);
        trimWhitespace(schedules[count].departure_time);
        trimWhitespace(schedules[count].arrival_time);

        count++;
    }
    fclose(file);

    while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                  routes[routeCount].route_id, routes[routeCount].departure,
                  routes[routeCount].arrival, routes[routeCount].routeTime) == 4) {
                    trimWhitespace(routes[routeCount].route_id);
                    trimWhitespace(routes[routeCount].departure);
                    trimWhitespace(routes[routeCount].arrival);
                    trimWhitespace(routes[routeCount].routeTime);

        routeCount++;
    }
    fclose(routeFile);

    while (fscanf(busFile, "%9[^|]|%9[^|]|%d|%29[^\n]\n",
                  buses[busCount].bus_id, buses[busCount].bus_plate,
                  &buses[busCount].bus_capacity, buses[busCount].bus_status) == 4) {
                    trimWhitespace(buses[busCount].bus_id);
                    trimWhitespace(buses[busCount].bus_plate);
                    trimWhitespace(buses[busCount].bus_status);
        busCount++;
    }
    fclose(busFile);

    printf("\n=========== All Schedules ===========\n");
    for (int i = 0; i < count; i++) {
        printf("%s | %s | %s | %s | %s | %s | %d | %.2f\n",
               schedules[i].schedule_id, schedules[i].bus_id, schedules[i].route_id,
               schedules[i].date, schedules[i].departure_time,
               schedules[i].arrival_time, schedules[i].available_seat, schedules[i].price);
    }

    printf("\nEnter Schedule ID to update: ");
    scanf("%s", target_id);
    clearInputBuffer();

    for (int i = 0; target_id[i]; i++) {
        target_id[i] = toupper((unsigned char)target_id[i]);
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(schedules[i].schedule_id, target_id) == 0) {
            found = 1;
            printf("\nSchedule found!\n");
            while(1){
                printf("1. Date: %s\n", schedules[i].date);
                printf("2. Bus ID: %s\n", schedules[i].bus_id);
                printf("3. Route ID: %s\n", schedules[i].route_id);
                printf("4. Departure Time: %s\n", schedules[i].departure_time);
                printf("5. Price: RM%.2f\n", schedules[i].price);
                printf("6. Cancel Update\n");

                int choice;
                printf("Enter the number of the field you want to update: ");
                scanf("%d", &choice);
                clearInputBuffer();

                switch (choice) {
                    case 1:
                        printf("Enter new Date (DD/MM/YYYY): ");
                        scanf("%s", schedules[i].date);
                        clearInputBuffer();
                        break;
                    case 2:{
                        showAvailableBuses(schedules[i].date);
                        char newBusID[10];
                        printf("Enter new Bus ID (BUS01): ");
                        scanf("%s",  newBusID);
                        clearInputBuffer();

                        for (int b = 0; newBusID[b]; b++) {
                            newBusID[b] = toupper((unsigned char)newBusID[b]);
                        }

                        int validBus = 0;
                        for (int b = 0; b < busCount; b++) {
                            if (strcmp(newBusID, buses[b].bus_id) == 0) {
                                validBus = 1;
                                strcpy(schedules[i].bus_id, newBusID);
                                schedules[i].available_seat = buses[b].bus_capacity;
                                break;
                            }
                        }
                        
                        if (!validBus) {
                            printf("Invalid Bus ID! Update cancelled.\n");
                            sleep(2);
                            return;
                        }
                        break;
                    }
                    case 3:
                        showAvailableRoute();
                        printf("Enter new Route ID: ");
                        scanf("%s", schedules[i].route_id);
                        clearInputBuffer();

                        for (int r = 0; schedules[i].route_id[r]; r++) {
                            schedules[i].route_id[r] = toupper((unsigned char)schedules[i].route_id[r]);
                        }

                        int validRoute = 0;
                        for (int r = 0; r < routeCount; r++) {
                            if (strcmp(schedules[i].route_id, routes[r].route_id) == 0) {
                                validRoute = 1;
                                break;
                            }
                        }

                        if (!validRoute) {
                            printf("Invalid Route ID!\n");
                            return;
                        }
                        break;
                    case 4: {
                        while (1) {
                            printf("Enter new Departure Time (HH:MM): ");
                            scanf("%s", schedules[i].departure_time);
                            clearInputBuffer();
                    
                            int dep_hour, dep_min;
                            // Check format and valid range
                            if (sscanf(schedules[i].departure_time, "%2d:%2d", &dep_hour, &dep_min) == 2 &&
                                dep_hour >= 0 && dep_hour < 24 &&
                                dep_min >= 0 && dep_min < 60) {
                    
                                int route_hour = 0, route_min = 0;
                                for (int r = 0; r < routeCount; r++) {
                                    if (strcmp(schedules[i].route_id, routes[r].route_id) == 0) {
                                        sscanf(routes[r].routeTime, "%d:%d", &route_hour, &route_min);
                                        break;
                                    }
                                }
                    
                                int arr_hour = dep_hour + route_hour;
                                int arr_min = dep_min + route_min;
                    
                                if (arr_min >= 60) {
                                    arr_hour += arr_min / 60;
                                    arr_min %= 60;
                                }
                                if (arr_hour >= 24) arr_hour %= 24;
                    
                                sprintf(schedules[i].arrival_time, "%02d:%02d", arr_hour, arr_min);
                                break; // exit loop if valid
                            } else {
                                printf("Invalid time format! Please enter in HH:MM format (e.g., 14:30).\n");
                            }
                        }
                        break;
                    }
                    case 5: {
                        while (1) {
                            char input[20];
                            float price;
                            printf("Enter new Price: ");
                            scanf("%s", input);
                            clearInputBuffer();
                    
                            // Check if input is a valid float using sscanf
                            if (sscanf(input, "%f", &price) == 1 && price >= 0) {
                                schedules[i].price = price;
                                break;
                            } else {
                                printf("Invalid price! Please enter a non-negative number (e.g., 10.50).\n");
                            }
                        }
                        break;
                    }
                    case 6:
                        printf("Update cancelled.\n");
                        sleep(2);
                        return;
                    default:
                        printf("Invalid choice. Please try again.\n");
                        sleep(2);
                        continue;
                }
                break;
            }   
        }
    }

    if (!found) {
        printf("Schedule ID not found!\n");
        sleep(2);
        return;
    }

    file = fopen("schedule.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%s|%s|%s|%s|%s|%d|%.2f\n",
                schedules[i].schedule_id, schedules[i].bus_id,
                schedules[i].route_id, schedules[i].date,
                schedules[i].departure_time, schedules[i].arrival_time,
                schedules[i].available_seat, schedules[i].price);
    }
    fclose(file);

    printf("Schedule updated successfully!\n");
    sleep(2);
}

void deleteSchedule() {
    struct Schedule schedules[100];
    int count = 0, found = 0;
    char target_id[10];

    FILE *file = fopen("schedule.txt", "r");
    if (!file) {
        printf("Error opening schedule.txt for reading!\n");
        return;
    }

    // Load all schedules
    while (fscanf(file, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                  schedules[count].schedule_id, schedules[count].bus_id,
                  schedules[count].route_id, schedules[count].date,
                  schedules[count].departure_time, schedules[count].arrival_time,
                  &schedules[count].available_seat, &schedules[count].price) == 8) {
        count++;
        if (count >= 100) break;
    }
    fclose(file);

    // Display all schedules
    printf("\n--- All Schedules ---\n");
    if (count == 0) {
        printf("No schedules available.\n");
        waitForEnter();
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("%s|%s|%s|%s|%s|%s|%d|%.2f\n",
            schedules[i].schedule_id, schedules[i].bus_id,
            schedules[i].route_id, schedules[i].date,
            schedules[i].departure_time, schedules[i].arrival_time,
            schedules[i].available_seat, schedules[i].price);
    }

    // Ask for ID
    printf("\nEnter Schedule ID to delete: ");
    fgets(target_id, sizeof(target_id), stdin);
    target_id[strcspn(target_id, "\n")] = 0;

    for (int b = 0; target_id[b]; b++) {
        target_id[b] = toupper((unsigned char)target_id[b]);
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error opening temp.txt for writing!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(schedules[i].schedule_id, target_id) == 0) {
            found = 1;
            continue; // skip writing to temp
        }

        fprintf(temp, "%s|%s|%s|%s|%s|%s|%d|%.2f\n",
            schedules[i].schedule_id, schedules[i].bus_id,
            schedules[i].route_id, schedules[i].date,
            schedules[i].departure_time, schedules[i].arrival_time,
            schedules[i].available_seat, schedules[i].price);
    }

    fclose(temp);

    if (found) {
        remove("schedule.txt");
        rename("temp.txt", "schedule.txt");
        printf("Schedule ID %s deleted successfully.\n", target_id);
    } else {
        remove("temp.txt");
        printf("Schedule ID '%s' not found.\n", target_id);
    }

    waitForEnter();
    busScheduleManagement(); 
}

void viewBookings()
{
    struct Booking booking;
    FILE *file = fopen("booking.txt", "r");

    if (file == NULL)
    {
        printf("No bookings found.\n");
        return;
    }

    printf("\n--- All Bookings ---\n");
    printf("Booking ID | Customer ID | Schedule ID | Seat  | Booking Date | Booking Time | Status\n");
    printf("----------------------------------------------------------------------------------------\n");

    // Read each booking entry from the file
    while (fscanf(file, "%9[^|]|%9[^|]|%9[^|]|%4[^|]|%14[^|]|%9[^|]|%f|%9[^\n]\n",
        booking.booking_id, booking.customer_id, booking.schedule_id, booking.seat,
        booking.booking_date, booking.booking_time, &booking.totalAmount, booking.status) == 8)
    {
        // Print the booking information
        printf("%-11s|%-13s|%-13s|%-6s|%-14s|%-14s|RM%-7.2f|%-11s\n",
            booking.booking_id, booking.customer_id, booking.schedule_id, booking.seat,
            booking.booking_date, booking.booking_time, booking.totalAmount, booking.status);
    }

    fclose(file);

    waitForEnter();
} 

void generateReport() {
    int choice;
    char input[10];

    while (1) {
        printf("\n--- Generate Reports ---\n");
        printf("1. Booking Report\n");
        printf("2. Cancellation Report\n");
        printf("3. Financial Summary Report\n");
        printf("4. Detailed Financial Transactions Report\n");
        printf("5. Popular Route Analysis Report\n");
        printf("6. Back to Admin Menu\n");
        printf("Choose a report to generate: ");

        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &choice) != 1 || choice < 1 || choice > 6) {
            printf("Invalid choice. Please enter a number between 1 and 6.\n");
            continue;
        }

        switch (choice) {
            case 1: bookingReport(); break;
            case 2: cancellationReport(); break;
            case 3: financialSummaryReport(); break;
            case 4: detailedFinancialTransactionsReport(); break;
            case 5: popularRouteAnalysisReport(); break;
            case 6: return;
        }
    }
}

char* convertMonthToNumber(char* month) {
    static char number[3];
    if (strcmp(month, "January") == 0 || strcmp(month, "01") == 0) strcpy(number, "01");
    else if (strcmp(month, "February") == 0 || strcmp(month, "02") == 0) strcpy(number, "02");
    else if (strcmp(month, "March") == 0 || strcmp(month, "03") == 0) strcpy(number, "03");
    else if (strcmp(month, "April") == 0 || strcmp(month, "04") == 0) strcpy(number, "04");
    else if (strcmp(month, "May") == 0 || strcmp(month, "05") == 0) strcpy(number, "05");
    else if (strcmp(month, "June") == 0 || strcmp(month, "06") == 0) strcpy(number, "06");
    else if (strcmp(month, "July") == 0 || strcmp(month, "07") == 0) strcpy(number, "07");
    else if (strcmp(month, "August") == 0 || strcmp(month, "08") == 0) strcpy(number, "08");
    else if (strcmp(month, "September") == 0 || strcmp(month, "09") == 0) strcpy(number, "09");
    else if (strcmp(month, "October") == 0 || strcmp(month, "10") == 0) strcpy(number, "10");
    else if (strcmp(month, "November") == 0 || strcmp(month, "11") == 0) strcpy(number, "11");
    else if (strcmp(month, "December") == 0 || strcmp(month, "12") == 0) strcpy(number, "12");
    else return NULL;
    return number;
}

void bookingReport()
{
    char filterMonth[15] = "", filterYear[10] = "", filterRoute[100] = "", convertedMonth[3] = "";
    int routeChoice = 0;

    printf("Filtering by Month (e.g. April or 04) [Press Enter to skip]: ");
    fgets(filterMonth, sizeof(filterMonth), stdin);
    filterMonth[strcspn(filterMonth, "\n")] = 0;

    if (strlen(filterMonth) > 0) {
        char *monthNum = convertMonthToNumber(filterMonth);
        while (monthNum == NULL) {
            printf("Invalid month entered. Please enter again (e.g. April or 04): ");
            fgets(filterMonth, sizeof(filterMonth), stdin);
            filterMonth[strcspn(filterMonth, "\n")] = 0;
            if (strlen(filterMonth) == 0) break; 
            monthNum = convertMonthToNumber(filterMonth);
        }
        if (monthNum != NULL) {
            strcpy(convertedMonth, monthNum);
            strcpy(filterMonth, monthNum);
        } else {
            filterMonth[0] = '\0';
        }
    }


    printf("Filtering by Year (e.g. 2025) [Press Enter to skip]: ");
    fgets(filterYear, sizeof(filterYear), stdin);
    filterYear[strcspn(filterYear, "\n")] = 0;

    while (strlen(filterYear) > 0) {
        int isValidYear = 1;

        if (strlen(filterYear) != 4) {
            isValidYear = 0;
        } else {
            for (int i = 0; i < 4; i++) {
                if (!isdigit(filterYear[i])) {
                    isValidYear = 0;
                    break;
                }
            }
        }

        if (!isValidYear) {
            printf("Invalid year. Please enter a 4-digit year (e.g. 2025) or press Enter to skip: ");
            fgets(filterYear, sizeof(filterYear), stdin);
            filterYear[strcspn(filterYear, "\n")] = 0;
        } else {
            break;
        }
    }

    // Show available routes
    FILE *routeFile = fopen("route.txt", "r");
    if (!routeFile) {
        printf("Error opening route.txt\n");
        return;
    }

    struct Route routeList[50];
    int routeCount = 0;

    printf("\nAvailable Routes:\n");
    while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                  routeList[routeCount].route_id, routeList[routeCount].departure,
                  routeList[routeCount].arrival, routeList[routeCount].routeTime) == 4) {
        printf("%2d. %s -> %s\n", routeCount + 1, routeList[routeCount].departure, routeList[routeCount].arrival);
        routeCount++;
    }
    fclose(routeFile);

    while (1) {
        printf("Filtering by Route (e.g. 1 for KL_Sentral -> Taiping) [Press Enter to skip]: ");
        fgets(filterRoute, sizeof(filterRoute), stdin);
        filterRoute[strcspn(filterRoute, "\n")] = 0;
    
        if (strlen(filterRoute) == 0) {
            break;
        }
    
        int routeIndex = atoi(filterRoute) - 1;
        if (routeIndex >= 0 && routeIndex < routeCount) {
            snprintf(filterRoute, sizeof(filterRoute), "%s -> %s", routeList[routeIndex].departure, routeList[routeIndex].arrival);
            printf("Filtering by Route: %s\n", filterRoute);
            break;
        } else {
            printf("Invalid route number. Please try again.\n");
        }
    }

    FILE *bFile = fopen("booking.txt", "r");
    if (!bFile) {
        printf("Error opening booking.txt\n");
        return;
    }

    int totalConfirmed = 0;
    char prevBookingID[20] = "";

    struct Booking b;
    while (fscanf(bFile, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%10[^|]|%f|%10[^\n]\n",
        b.booking_id, b.customer_id, b.schedule_id, b.seat,
        b.booking_date, b.booking_time, &b.totalAmount, b.status) == 8) {

        if (strcmp(b.status, "Confirmed") != 0) continue;

        // Extract month and year
        char monthPart[3], yearPart[5];
        strncpy(monthPart, b.booking_date + 3, 2);
        monthPart[2] = '\0';
        strncpy(yearPart, b.booking_date + 6, 4);
        yearPart[4] = '\0';

        if (strlen(filterMonth) > 0 && strcmp(filterMonth, monthPart) != 0) continue;
        if (strlen(filterYear) > 0 && strcmp(filterYear, yearPart) != 0) continue;

        // Load schedule info
        FILE *sFile = fopen("schedule.txt", "r");
        if (!sFile) {
            printf("Error opening schedule.txt\n");
            fclose(bFile);
            return;
        }

        struct Schedule s;
        char matchedRouteID[10] = "";
        int foundSchedule = 0;

        while (fscanf(sFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      s.schedule_id, s.bus_id, s.route_id, s.date,
                      s.departure_time, s.arrival_time, &s.available_seat, &s.price) == 8) {
            if (strcmp(s.schedule_id, b.schedule_id) == 0) {
                strcpy(matchedRouteID, s.route_id);
                foundSchedule = 1;
                break;
            }
        }
        fclose(sFile);
        if (!foundSchedule) continue;

        if (strlen(filterRoute) > 0) {
            int routeMatch = 0;
            for (int i = 0; i < routeCount; i++) {
                char routeName[100];
                snprintf(routeName, sizeof(routeName), "%s -> %s", routeList[i].departure, routeList[i].arrival);
                if (strcmp(filterRoute, routeName) == 0) {
                    if (strcmp(matchedRouteID, routeList[i].route_id) == 0) {
                        routeMatch = 1;
                    }
                    break;
                }
            }

            if (!routeMatch) continue;
        }

        // Count unique booking IDs
        if (strcmp(b.booking_id, prevBookingID) != 0) {
            totalConfirmed++;
            strcpy(prevBookingID, b.booking_id);
        }
    }

    fclose(bFile);

    printf("\n--- Booking Report ---\n");
    printf("Filters - Month: %s | Year: %s | Route: %s\n",
           strlen(convertedMonth) ? convertedMonth : "All",
           strlen(filterYear) ? filterYear : "All",
           strlen(filterRoute) ? filterRoute : "All");
    printf("Total Confirmed Bookings: %d\n", totalConfirmed);

    waitForEnter();
}

void cancellationReport()
{
    char filterMonth[15] = "", filterYear[10] = "", filterRoute[100] = "", convertedMonth[3] = "";
    int routeChoice = 0;

    // Filter by Month
    printf("Filtering by Month (e.g. April or 04) [Press Enter to skip]: ");
    fgets(filterMonth, sizeof(filterMonth), stdin);
    filterMonth[strcspn(filterMonth, "\n")] = 0;

    if (strlen(filterMonth) > 0) {
        char *monthNum = convertMonthToNumber(filterMonth);
        while (monthNum == NULL) {
            printf("Invalid month entered. Please enter again (e.g. April or 04): ");
            fgets(filterMonth, sizeof(filterMonth), stdin);
            filterMonth[strcspn(filterMonth, "\n")] = 0;
            if (strlen(filterMonth) == 0) break;
            monthNum = convertMonthToNumber(filterMonth);
        }
        if (monthNum != NULL) {
            strcpy(convertedMonth, monthNum);
            strcpy(filterMonth, monthNum);
        } else {
            filterMonth[0] = '\0';
        }
    }

    // Filter by Year
    printf("Filtering by Year (e.g. 2025) [Press Enter to skip]: ");
    fgets(filterYear, sizeof(filterYear), stdin);
    filterYear[strcspn(filterYear, "\n")] = 0;

    while (strlen(filterYear) > 0) {
        int isValidYear = 1;

        if (strlen(filterYear) != 4) {
            isValidYear = 0;
        } else {
            for (int i = 0; i < 4; i++) {
                if (!isdigit(filterYear[i])) {
                    isValidYear = 0;
                    break;
                }
            }
        }

        if (!isValidYear) {
            printf("Invalid year. Please enter a 4-digit year (e.g. 2025) or press Enter to skip: ");
            fgets(filterYear, sizeof(filterYear), stdin);
            filterYear[strcspn(filterYear, "\n")] = 0;
        } else {
            break;
        }
    }

    // Load Routes
    FILE *routeFile = fopen("route.txt", "r");
    if (!routeFile) {
        printf("Error opening route.txt\n");
        return;
    }

    struct Route routeList[50];
    int routeCount = 0;
    printf("\nAvailable Routes:\n");
    while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                  routeList[routeCount].route_id,
                  routeList[routeCount].departure,
                  routeList[routeCount].arrival,
                  routeList[routeCount].routeTime) == 4) {
        printf("%2d. %s -> %s\n", routeCount + 1, routeList[routeCount].departure, routeList[routeCount].arrival);
        routeCount++;
    }
    fclose(routeFile);

    while (1) {
        printf("Filtering by Route (e.g. 1 for KL -> Taiping) [Press Enter to skip]: ");
        fgets(filterRoute, sizeof(filterRoute), stdin);
        filterRoute[strcspn(filterRoute, "\n")] = 0;

        if (strlen(filterRoute) == 0) {
            break;
        }

        int routeIndex = atoi(filterRoute) - 1;
        if (routeIndex >= 0 && routeIndex < routeCount) {
            snprintf(filterRoute, sizeof(filterRoute), "%s -> %s", routeList[routeIndex].departure, routeList[routeIndex].arrival);
            printf("Filtering by Route: %s\n", filterRoute);
            break;
        } else {
            printf("Invalid route number. Please try again.\n");
        }
    }

    FILE *bFile = fopen("booking.txt", "r");
    if (!bFile) {
        printf("Error opening booking.txt\n");
        return;
    }

    int totalConfirmed = 0, cancelledBookings = 0;
    float totalCancelledAmount = 0;
    char prevBookingID[20] = "";

    struct Booking b;
    while (fscanf(bFile, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%10[^|]|%f|%10[^\n]\n",
                  b.booking_id, b.customer_id, b.schedule_id, b.seat,
                  b.booking_date, b.booking_time, &b.totalAmount, b.status) == 8) {

        // Extract month and year
        char monthPart[3], yearPart[5];
        strncpy(monthPart, b.booking_date + 3, 2);
        monthPart[2] = '\0';
        strncpy(yearPart, b.booking_date + 6, 4);
        yearPart[4] = '\0';

        if (strlen(filterMonth) > 0 && strcmp(filterMonth, monthPart) != 0) continue;
        if (strlen(filterYear) > 0 && strcmp(filterYear, yearPart) != 0) continue;

        // Match schedule
        FILE *sFile = fopen("schedule.txt", "r");
        if (!sFile) {
            printf("Error opening schedule.txt\n");
            fclose(bFile);
            return;
        }

        struct Schedule s;
        char matchedRouteID[10] = "";
        int foundSchedule = 0;

        while (fscanf(sFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      s.schedule_id, s.bus_id, s.route_id, s.date,
                      s.departure_time, s.arrival_time, &s.available_seat, &s.price) == 8) {
            if (strcmp(s.schedule_id, b.schedule_id) == 0) {
                strcpy(matchedRouteID, s.route_id);
                foundSchedule = 1;
                break;
            }
        }
        fclose(sFile);
        if (!foundSchedule) continue;

        // Filter route
        if (strlen(filterRoute) > 0) {
            int routeMatch = 0;
            for (int i = 0; i < routeCount; i++) {
                char routeName[100];
                snprintf(routeName, sizeof(routeName), "%s -> %s", routeList[i].departure, routeList[i].arrival);
                if (strcmp(filterRoute, routeName) == 0 && strcmp(matchedRouteID, routeList[i].route_id) == 0) {
                    routeMatch = 1;
                    break;
                }
            }
            if (!routeMatch) continue;
        }

        // Tally cancellations
        if (strcmp(b.status, "Cancelled") == 0) {
            if (strcmp(b.booking_id, prevBookingID) != 0) {
                cancelledBookings++;
                strcpy(prevBookingID, b.booking_id);
                totalCancelledAmount += b.totalAmount;
            }
        } else if (strcmp(b.status, "Confirmed") == 0) {
            totalConfirmed++;
        }
    }

    fclose(bFile);

    float cancellationRate = 0;
    if (totalConfirmed + cancelledBookings > 0) {
        cancellationRate = (float)cancelledBookings / (totalConfirmed + cancelledBookings) * 100;
    }

    printf("\n--- Cancellation Report ---\n");
    printf("Filters - Month: %s | Year: %s | Route: %s\n",
           strlen(convertedMonth) ? convertedMonth : "All",
           strlen(filterYear) ? filterYear : "All",
           strlen(filterRoute) ? filterRoute : "All");
    printf("Total Cancelled Bookings: %d\n", cancelledBookings);
    printf("Total Cancelled Amount: RM %.2f\n", totalCancelledAmount);
    printf("Cancellation Rate: %.2f%%\n", cancellationRate);

    waitForEnter();
}

void financialSummaryReport() {
    char filterMonth[15] = "", filterYear[10] = "", filterRoute[100] = "", convertedMonth[3] = "";
    int routeChoice = 0;

    printf("Filtering by Month (e.g. April or 04) [Press Enter to skip]: ");
    fgets(filterMonth, sizeof(filterMonth), stdin);
    filterMonth[strcspn(filterMonth, "\n")] = 0;

    if (strlen(filterMonth) > 0) {
        char *monthNum = convertMonthToNumber(filterMonth);
        while (monthNum == NULL) {
            printf("Invalid month entered. Please enter again (e.g. April or 04): ");
            fgets(filterMonth, sizeof(filterMonth), stdin);
            filterMonth[strcspn(filterMonth, "\n")] = 0;
            if (strlen(filterMonth) == 0) break;
            monthNum = convertMonthToNumber(filterMonth);
        }
        if (monthNum != NULL) {
            strcpy(convertedMonth, monthNum);
            strcpy(filterMonth, monthNum);
        } else {
            filterMonth[0] = '\0';
        }
    }

    printf("Filtering by Year (e.g. 2025) [Press Enter to skip]: ");
    fgets(filterYear, sizeof(filterYear), stdin);
    filterYear[strcspn(filterYear, "\n")] = 0;

    while (strlen(filterYear) > 0) {
        int isValidYear = 1;

        if (strlen(filterYear) != 4) {
            isValidYear = 0;
        } else {
            for (int i = 0; i < 4; i++) {
                if (!isdigit(filterYear[i])) {
                    isValidYear = 0;
                    break;
                }
            }
        }

        if (!isValidYear) {
            printf("Invalid year. Please enter a 4-digit year (e.g. 2025) or press Enter to skip: ");
            fgets(filterYear, sizeof(filterYear), stdin);
            filterYear[strcspn(filterYear, "\n")] = 0;
        } else {
            break;
        }
    }

    FILE *routeFile = fopen("route.txt", "r");
    if (!routeFile) {
        printf("Error opening route.txt\n");
        return;
    }

    struct Route routeList[50];
    int routeCount = 0;
    printf("\nAvailable Routes:\n");
    while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                  routeList[routeCount].route_id,
                  routeList[routeCount].departure,
                  routeList[routeCount].arrival,
                  routeList[routeCount].routeTime) == 4) {
        printf("%2d. %s -> %s\n", routeCount + 1, routeList[routeCount].departure, routeList[routeCount].arrival);
        routeCount++;
    }
    fclose(routeFile);

    while (1) {
        printf("Filtering by Route (e.g. 1 for KL_Sentral -> Taiping) [Press Enter to skip]: ");
        fgets(filterRoute, sizeof(filterRoute), stdin);
        filterRoute[strcspn(filterRoute, "\n")] = 0;

        if (strlen(filterRoute) == 0) {
            break;
        }

        int routeIndex = atoi(filterRoute) - 1;
        if (routeIndex >= 0 && routeIndex < routeCount) {
            snprintf(filterRoute, sizeof(filterRoute), "%s -> %s", routeList[routeIndex].departure, routeList[routeIndex].arrival);
            printf("Filtering by Route: %s\n", filterRoute);
            break;
        } else {
            printf("Invalid route selection. Please enter a number between 1 and %d, or press Enter to skip.\n", routeCount);
        }
    }

    FILE *bFile = fopen("booking.txt", "r");
    if (!bFile) {
        printf("Error opening booking.txt\n");
        return;
    }

    int totalBookings = 0;
    float totalRevenue = 0.0;
    char prevBookingID[20] = "";

    struct Booking b;
    while (fscanf(bFile, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%10[^|]|%f|%10[^\n]\n",
        b.booking_id, b.customer_id, b.schedule_id, b.seat,
        b.booking_date, b.booking_time, &b.totalAmount, b.status) == 8) {

        if (strcmp(b.status, "Confirmed") != 0) continue;

        // Extract month and year
        char monthPart[3], yearPart[5];
        strncpy(monthPart, b.booking_date + 3, 2);
        monthPart[2] = '\0';
        strncpy(yearPart, b.booking_date + 6, 4);
        yearPart[4] = '\0';

        if (strlen(filterMonth) > 0 && strcmp(filterMonth, monthPart) != 0) continue;
        if (strlen(filterYear) > 0 && strcmp(filterYear, yearPart) != 0) continue;

        // Load schedule info
        FILE *sFile = fopen("schedule.txt", "r");
        if (!sFile) {
            printf("Error opening schedule.txt\n");
            fclose(bFile);
            return;
        }

        struct Schedule s;
        char matchedRouteID[10] = "";
        int foundSchedule = 0;

        while (fscanf(sFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      s.schedule_id, s.bus_id, s.route_id, s.date,
                      s.departure_time, s.arrival_time, &s.available_seat, &s.price) == 8) {
            if (strcmp(s.schedule_id, b.schedule_id) == 0) {
                strcpy(matchedRouteID, s.route_id);
                foundSchedule = 1;
                break;
            }
        }
        fclose(sFile);
        if (!foundSchedule) continue;

        if (strlen(filterRoute) > 0) {
            int routeMatch = 0;
            for (int i = 0; i < routeCount; i++) {
                char routeName[100];
                snprintf(routeName, sizeof(routeName), "%s -> %s", routeList[i].departure, routeList[i].arrival);
                if (strcmp(filterRoute, routeName) == 0) {
                    if (strcmp(matchedRouteID, routeList[i].route_id) == 0) {
                        routeMatch = 1;
                    }
                    break;
                }
            }

            if (!routeMatch) continue;
        }

        // Count unique bookings and sum revenue
        if (strcmp(b.booking_id, prevBookingID) != 0) {
            totalBookings++;
            totalRevenue += b.totalAmount;
            strcpy(prevBookingID, b.booking_id);
        }
    }

    fclose(bFile);

    printf("\n--- Financial Summary Report ---\n");
    printf("Filters - Month: %s | Year: %s | Route: %s\n",
           strlen(convertedMonth) ? convertedMonth : "All",
           strlen(filterYear) ? filterYear : "All",
           strlen(filterRoute) ? filterRoute : "All");
    printf("Total Bookings: %d\n", totalBookings);
    printf("Total Revenue: %.2f\n", totalRevenue);
    printf("Average Revenue per Booking: %.2f\n", totalBookings > 0 ? totalRevenue / totalBookings : 0.0);

    waitForEnter();
}

void detailedFinancialTransactionsReport()
{
    char filterMonth[15] = "", filterYear[10] = "", filterRoute[100] = "", convertedMonth[3] = "";
    int routeChoice = 0;

    printf("Filtering by Month (e.g. April or 04) [Press Enter to skip]: ");
    fgets(filterMonth, sizeof(filterMonth), stdin);
    filterMonth[strcspn(filterMonth, "\n")] = 0;

    if (strlen(filterMonth) > 0) {
        char *monthNum = convertMonthToNumber(filterMonth);
        while (monthNum == NULL) {
            printf("Invalid month entered. Please enter again (e.g. April or 04): ");
            fgets(filterMonth, sizeof(filterMonth), stdin);
            filterMonth[strcspn(filterMonth, "\n")] = 0;
            if (strlen(filterMonth) == 0) break;
            monthNum = convertMonthToNumber(filterMonth);
        }
        if (monthNum != NULL) {
            strcpy(convertedMonth, monthNum);
            strcpy(filterMonth, monthNum);
        } else {
            filterMonth[0] = '\0';
        }
    }

    printf("Filtering by Year (e.g. 2025) [Press Enter to skip]: ");
    fgets(filterYear, sizeof(filterYear), stdin);
    filterYear[strcspn(filterYear, "\n")] = 0;

    while (strlen(filterYear) > 0) {
        int isValidYear = 1;

        if (strlen(filterYear) != 4) {
            isValidYear = 0;
        } else {
            for (int i = 0; i < 4; i++) {
                if (!isdigit(filterYear[i])) {
                    isValidYear = 0;
                    break;
                }
            }
        }

        if (!isValidYear) {
            printf("Invalid year. Please enter a 4-digit year (e.g. 2025) or press Enter to skip: ");
            fgets(filterYear, sizeof(filterYear), stdin);
            filterYear[strcspn(filterYear, "\n")] = 0;
        } else {
            break;
        }
    }

    FILE *routeFile = fopen("route.txt", "r");
    if (!routeFile) {
        printf("Error opening route.txt\n");
        return;
    }

    struct Route routeList[50];
    int routeCount = 0;

    printf("\nAvailable Routes:\n");
    while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                  routeList[routeCount].route_id, routeList[routeCount].departure,
                  routeList[routeCount].arrival, routeList[routeCount].routeTime) == 4) {
        printf("%2d. %s -> %s\n", routeCount + 1, routeList[routeCount].departure, routeList[routeCount].arrival);
        routeCount++;
    }
    fclose(routeFile);

    while (1) {
        printf("Filtering by Route (e.g. 1 for KL_Sentral -> Taiping) [Press Enter to skip]: ");
        fgets(filterRoute, sizeof(filterRoute), stdin);
        filterRoute[strcspn(filterRoute, "\n")] = 0;

        if (strlen(filterRoute) == 0) {
            break;
        }

        int routeIndex = atoi(filterRoute) - 1;
        if (routeIndex >= 0 && routeIndex < routeCount) {
            snprintf(filterRoute, sizeof(filterRoute), "%s -> %s", routeList[routeIndex].departure, routeList[routeIndex].arrival);
            printf("Filtering by Route: %s\n", filterRoute);
            break;
        } else {
            printf("Invalid route number. Please try again.\n");
        }
    }

    FILE *bFile = fopen("booking.txt", "r");
    if (!bFile) {
        printf("Error opening booking.txt\n");
        return;
    }

    int totalTransactions = 0;
    float totalAmount = 0.0;

    struct Booking b;
    printf("\n%-12s %-10s %-12s %-10s %-10s %-8s\n", "Booking ID", "Cust ID", "Date", "Amount", "Time", "Status");
    printf("-------------------------------------------------------------\n");

    while (fscanf(bFile, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%10[^|]|%f|%10[^\n]\n",
        b.booking_id, b.customer_id, b.schedule_id, b.seat,
        b.booking_date, b.booking_time, &b.totalAmount, b.status) == 8) {

        if (strcmp(b.status, "Confirmed") != 0) continue;

        // Extract month and year
        char monthPart[3], yearPart[5];
        strncpy(monthPart, b.booking_date + 3, 2);
        monthPart[2] = '\0';
        strncpy(yearPart, b.booking_date + 6, 4);
        yearPart[4] = '\0';

        if (strlen(filterMonth) > 0 && strcmp(filterMonth, monthPart) != 0) continue;
        if (strlen(filterYear) > 0 && strcmp(filterYear, yearPart) != 0) continue;

        // Load schedule info
        FILE *sFile = fopen("schedule.txt", "r");
        if (!sFile) {
            printf("Error opening schedule.txt\n");
            fclose(bFile);
            return;
        }

        struct Schedule s;
        char matchedRouteID[10] = "";
        int foundSchedule = 0;

        while (fscanf(sFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      s.schedule_id, s.bus_id, s.route_id, s.date,
                      s.departure_time, s.arrival_time, &s.available_seat, &s.price) == 8) {
            if (strcmp(s.schedule_id, b.schedule_id) == 0) {
                strcpy(matchedRouteID, s.route_id);
                foundSchedule = 1;
                break;
            }
        }
        fclose(sFile);
        if (!foundSchedule) continue;

        if (strlen(filterRoute) > 0) {
            int routeMatch = 0;
            for (int i = 0; i < routeCount; i++) {
                char routeName[100];
                snprintf(routeName, sizeof(routeName), "%s -> %s", routeList[i].departure, routeList[i].arrival);
                if (strcmp(filterRoute, routeName) == 0) {
                    if (strcmp(matchedRouteID, routeList[i].route_id) == 0) {
                        routeMatch = 1;
                    }
                    break;
                }
            }
            if (!routeMatch) continue;
        }
        
        totalTransactions++;
        totalAmount += b.totalAmount;
    }

    fclose(bFile);

    printf("\n--- Detailed Financial Transactions Report ---\n");
    printf("Filters - Month: %s | Year: %s | Route: %s\n",
           strlen(filterMonth) ? filterMonth : "All",
           strlen(filterYear) ? filterYear : "All",
           strlen(filterRoute) ? filterRoute : "All");
    printf("Total Transactions: %d\n", totalTransactions);
    printf("Total Amount Processed: %.2f\n", totalAmount);
    printf("Average Transaction Amount: %.2f\n", totalTransactions > 0 ? totalAmount / totalTransactions : 0.0);

    waitForEnter();
}


void popularRouteAnalysisReport()
{
    char filterMonth[15] = "", filterYear[10] = "", convertedMonth[3] = "";

    printf("Filtering by Month (e.g. April or 04) [Press Enter to skip]: ");
    fgets(filterMonth, sizeof(filterMonth), stdin);
    filterMonth[strcspn(filterMonth, "\n")] = 0;

    if (strlen(filterMonth) > 0) {
        char *monthNum = convertMonthToNumber(filterMonth);
        while (monthNum == NULL) {
            printf("Invalid month entered. Please enter again (e.g. April or 04): ");
            fgets(filterMonth, sizeof(filterMonth), stdin);
            filterMonth[strcspn(filterMonth, "\n")] = 0;
            if (strlen(filterMonth) == 0) break;
            monthNum = convertMonthToNumber(filterMonth);
        }
        if (monthNum != NULL) {
            strcpy(convertedMonth, monthNum);
            strcpy(filterMonth, monthNum);
        } else {
            filterMonth[0] = '\0';
        }
    }

    printf("Filtering by Year (e.g. 2025) [Press Enter to skip]: ");
    fgets(filterYear, sizeof(filterYear), stdin);
    filterYear[strcspn(filterYear, "\n")] = 0;

    while (strlen(filterYear) > 0) {
        int isValidYear = 1;

        if (strlen(filterYear) != 4) {
            isValidYear = 0;
        } else {
            for (int i = 0; i < 4; i++) {
                if (!isdigit(filterYear[i])) {
                    isValidYear = 0;
                    break;
                }
            }
        }

        if (!isValidYear) {
            printf("Invalid year. Please enter a 4-digit year (e.g. 2025) or press Enter to skip: ");
            fgets(filterYear, sizeof(filterYear), stdin);
            filterYear[strcspn(filterYear, "\n")] = 0;
        } else {
            break;
        }
    }

    // Load routes
    FILE *routeFile = fopen("route.txt", "r");
    if (!routeFile) {
        printf("Error opening route.txt\n");
        return;
    }

    struct Route routeList[50];
    int routeCount = 0;

    while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                  routeList[routeCount].route_id, routeList[routeCount].departure,
                  routeList[routeCount].arrival, routeList[routeCount].routeTime) == 4) {
        routeCount++;
    }
    fclose(routeFile);

    int totalBookingsPerRoute[50] = {0};
    float totalRevenuePerRoute[50] = {0};

    // Open booking file
    FILE *bFile = fopen("booking.txt", "r");
    if (!bFile) {
        printf("Error opening booking.txt\n");
        return;
    }

    struct Booking b;
    while (fscanf(bFile, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%10[^|]|%f|%10[^\n]\n",
                  b.booking_id, b.customer_id, b.schedule_id, b.seat,
                  b.booking_date, b.booking_time, &b.totalAmount, b.status) == 8) {

        if (strcmp(b.status, "Confirmed") != 0) continue;

        // Filter by month and year
        char monthPart[3], yearPart[5];
        strncpy(monthPart, b.booking_date + 3, 2);
        monthPart[2] = '\0';
        strncpy(yearPart, b.booking_date + 6, 4);
        yearPart[4] = '\0';

        if (strlen(filterMonth) > 0 && strcmp(filterMonth, monthPart) != 0) continue;
        if (strlen(filterYear) > 0 && strcmp(filterYear, yearPart) != 0) continue;

        // Load schedule to find route ID
        FILE *sFile = fopen("schedule.txt", "r");
        if (!sFile) {
            printf("Error opening schedule.txt\n");
            fclose(bFile);
            return;
        }

        struct Schedule s;
        char matchedRouteID[10] = "";
        int foundSchedule = 0;

        while (fscanf(sFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      s.schedule_id, s.bus_id, s.route_id, s.date,
                      s.departure_time, s.arrival_time, &s.available_seat, &s.price) == 8) {
            if (strcmp(s.schedule_id, b.schedule_id) == 0) {
                strcpy(matchedRouteID, s.route_id);
                foundSchedule = 1;
                break;
            }
        }
        fclose(sFile);
        if (!foundSchedule) continue;

        // Match route and increment stats
        for (int i = 0; i < routeCount; i++) {
            if (strcmp(matchedRouteID, routeList[i].route_id) == 0) {
                totalBookingsPerRoute[i]++;
                totalRevenuePerRoute[i] += b.totalAmount;
                break;
            }
        }
    }
    fclose(bFile);

    // Print the report
    printf("\n--- Popular Route Analysis Report ---\n");
    printf("Filters - Month: %s | Year: %s\n",
           strlen(filterMonth) ? filterMonth : "All",
           strlen(filterYear) ? filterYear : "All");
    printf("Route ID | Total Bookings | Total Revenue\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < routeCount; i++) {
        if (totalBookingsPerRoute[i] > 0) {
            printf("%-8s | %-15d | %.2f\n", routeList[i].route_id, totalBookingsPerRoute[i], totalRevenuePerRoute[i]);
        }
    }

    waitForEnter();
}

void adminSendNotification() {
    int choice;
    char message[200];

    printf("\n---- Send Notification / Alert ----\n");
    printf("Notification Target:\n");
    printf("1. All Customers\n");
    printf("2. Customers of a Specific Schedule\n");
    printf("3. Specific Customer by ID\n");

    do {
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);
        getchar(); // Clear newline
    
        if (choice < 1 || choice > 3) {
            printf("Invalid choice. Please enter a number between 1 and 3.\n");
        }
    } while (choice < 1 || choice > 3);

    
    FILE *notiFile = fopen("noti.txt", "a");
    if (!notiFile) {
        printf("Failed to open noti.txt\n");
        return;
    }

    if (choice == 1) {
        // Ask for message
        printf("Enter Notification Message: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;

        if (strlen(message) == 0) {
            printf("Message cannot be empty.\n");
            fclose(notiFile);
            return;
        }

        FILE *custFile = fopen("customer.txt", "r");
        if (!custFile) {
            printf("Failed to open customer.txt\n");
            fclose(notiFile);
            return;
        }

        char line[300], cust_id[20];
        int count = 0;
        while (fgets(line, sizeof(line), custFile)) {
            sscanf(line, "%9[^|]", cust_id);
            fprintf(notiFile, "%s|Alert: %s\n", cust_id, message);
        }
        fclose(custFile);
        printf("Notification sent to all customers!\n");
        waitForEnter();

    } else if (choice == 2) {
        // Step 1: Display schedules
        FILE *schedFile = fopen("schedule.txt", "r");
        if (!schedFile) {
            printf("Failed to open schedule.txt\n");
            fclose(notiFile);
            return;
        }

        struct Schedule schedules[100];
        int scheduleCount = 0;
        char line[400];

        printf("\n===== Available Schedules =====\n");
        while (fgets(line, sizeof(line), schedFile)) {
            sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f",
                schedules[scheduleCount].schedule_id,
                schedules[scheduleCount].bus_id,
                schedules[scheduleCount].route_id,
                schedules[scheduleCount].date,
                schedules[scheduleCount].departure_time,
                schedules[scheduleCount].arrival_time,
                &schedules[scheduleCount].available_seat,
                &schedules[scheduleCount].price);

            printf("Schedule ID: %s | Route ID: %s | Date: %s | Time: %s - %s | RM%.2f\n",
                schedules[scheduleCount].schedule_id,
                schedules[scheduleCount].route_id,
                schedules[scheduleCount].date,
                schedules[scheduleCount].departure_time,
                schedules[scheduleCount].arrival_time,
                schedules[scheduleCount].price);

            scheduleCount++;
        }
        fclose(schedFile);

        // Step 2: Ask for Schedule ID
        char targetSchedID[10];
        int validSched = 0;

        printf("\nEnter Schedule ID to send notification to its customers: ");
        scanf("%s", targetSchedID);
        getchar();

        for (int b = 0; targetSchedID[b]; b++) {
            targetSchedID[b] = toupper((unsigned char)targetSchedID[b]);
        }

        for (int i = 0; i < scheduleCount; i++) {
            if (strcmp(targetSchedID, schedules[i].schedule_id) == 0) {
                validSched = 1;
                break;
            }
        }

        if (!validSched) {
            printf("Invalid Schedule ID.\n");
            fclose(notiFile);
            sleep(1);
            return;
        }

        // Step 3: Ask for message
        printf("Enter Notification Message: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;

        if (strlen(message) == 0) {
            printf("Message cannot be empty.\n");
            fclose(notiFile);
            return;
        }

        // Step 4: Match bookings and send notification
        FILE *bookingFile = fopen("booking.txt", "r");
        if (!bookingFile) {
            printf("Failed to open booking.txt\n");
            fclose(notiFile);
            return;
        }

        int notifiedCount = 0;
        char bookingLine[400], booking_id[20], cust_id[20], sched_id[10];
        while (fgets(bookingLine, sizeof(bookingLine), bookingFile)) {
            sscanf(bookingLine, "%9[^|]|%9[^|]|%9[^|]", booking_id, cust_id, sched_id);
            if (strcmp(sched_id, targetSchedID) == 0) {
                fprintf(notiFile, "%s|Alert: %s\n", cust_id, message);
                notifiedCount++;
            }
        }
        fclose(bookingFile);

        if (notifiedCount > 0) {
            printf("Notification sent to %d customer(s) for Schedule ID %s.\n", notifiedCount, targetSchedID);
        } else {
            printf("No bookings found for Schedule ID %s.\n", targetSchedID);
        }
        waitForEnter();

    } else if (choice == 3) {
        char customer_id[20];
        int found = 0;

        printf("Enter Customer ID: ");
        scanf("%s", customer_id);
        getchar(); // Clear newline

        for (int b = 0; customer_id[b]; b++) {
            customer_id[b] = toupper((unsigned char)customer_id[b]);
        }

        FILE *custFile = fopen("customer.txt", "r");
        if (!custFile) {
            printf("Failed to open customer.txt\n");
            fclose(notiFile);
            return;
        }

        char line[300], temp_id[20];
        while (fgets(line, sizeof(line), custFile)) {
            sscanf(line, "%9[^|]", temp_id);
            if (strcasecmp(temp_id, customer_id) == 0) {
                found = 1;
                break;
            }
        }
        fclose(custFile);

        if (!found) {
            printf("Customer ID not found.\n");
            sleep(1);
            fclose(notiFile);
            return;
        }

        printf("Enter Notification Message: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;

        if (strlen(message) == 0) {
            printf("Message cannot be empty.\n");
            fclose(notiFile);
            return;
        }


        fprintf(notiFile, "%s|Alert: %s\n", customer_id, message);
        printf("Notification sent to %s!\n", customer_id);
        waitForEnter();
    }

    fclose(notiFile);
}

char* trimNewline(char* str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
    return str;
}
