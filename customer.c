#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <windows.h>
#include "customer.h"
#include "database.h"

#define MAX_ROUTES 50
#define MAX_SCHEDULES 100
#define MAX_SEATS 40
#define MAX_BOOKINGS 100

void customer(char customer_id[])
{
    int choice;

    do {
        printf("\n--- Customer ---\n");
        printf("1. Login\n");
        printf("2. Sign Up\n");
        printf("3. Exit\n");
        printf("Enter your choice (1-3): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 3.\n");
            clearInputBuffer();
            choice = 0; 
            continue;
        }

        clearInputBuffer(); 

        switch (choice)
        {
        case 1:
            cusLogin(customer_id);
            break;
        case 2:
            cusSignUp(customer_id);
            break;
        case 3:
            printf("Exiting...\n");
            sleep(2);
            chooseRole();
            return;
        default:
            printf("Invalid choice. Please enter a number between 1 and 3.\n");
            break;
        }
    } while (choice < 1 || choice > 3);
}


void cusLogin(char customer_id[])
{
    struct Customer customer;

    while (1)
    {
        int found = 0;

        printf("\n--- Customer Login ---\n");

        while (1) {
            printf("Enter Username: ");
            fgets(customer.cus_username, sizeof(customer.cus_username), stdin);
            customer.cus_username[strcspn(customer.cus_username, "\n")] = 0;

            if (strlen(customer.cus_username) == 0) {
                printf("Username cannot be empty. Please try again.\n");
            } else {
                break;
            }
        }

        while(1)
        {printf("Enter Password: ");
            fgets(customer.cus_password, sizeof(customer.cus_password), stdin);
            customer.cus_password[strcspn(customer.cus_password, "\n")] = 0;

            if (strlen(customer.cus_password) == 0) {
                printf("Password cannot be empty. Please try again.\n");
            } else {
                break;
            }
        }

        FILE *file = fopen("customer.txt", "r");
        if (file == NULL)
        {
            printf("Error: Unable to open customer.txt file.\n");
            return;
        }

        char line[300];
        while (fgets(line, sizeof(line), file))
        {
            struct Customer temp;

            sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%99[^|]|%99[^|]|%s",
                   temp.customer_id,
                   temp.cus_username,
                   temp.cus_password,
                   temp.cus_name,
                   temp.cus_email,
                   temp.cus_phone);

            if (strcmp(customer.cus_username, temp.cus_username) == 0 &&
                strcmp(customer.cus_password, temp.cus_password) == 0)
            {
                found = 1;
                strcpy(customer_id, temp.customer_id);
                break;
            }
        }

        fclose(file);

        if (found)
        {
            printf("Login successful! Welcome, %s.\n", customer.cus_username);
            sleep(2);
            cusMenu(customer_id);
        }
        else
        {
            printf("Invalid username or password. Please try again.\n");
        }
    }
}


void generateCustomerID(char* customer_id)
{
    FILE *file = fopen("customer.txt", "r");
    int maxID = 0;
    char line[300];

    if (file != NULL)
    {
        while (fgets(line, sizeof(line), file))
        {
            char temp_id[10];
            sscanf(line, "%9[^|]", temp_id); 

            if (strncmp(temp_id, "CUS", 3) == 0)
            {
                int num;
                sscanf(temp_id + 3, "%d", &num);
                if (num > maxID)
                    maxID = num;
            }
        }
        fclose(file);
    }

    sprintf(customer_id, "CUS%04d", maxID + 1);
}

void cusSignUp(char customer_id[])
{
    struct Customer newCustomer;

    printf("\n--- Customer Sign Up ---\n");

    generateCustomerID(newCustomer.customer_id);

    // Username input with duplicate check
    do {
        printf("Enter Username: ");
        fgets(newCustomer.cus_username, sizeof(newCustomer.cus_username), stdin);
        newCustomer.cus_username[strcspn(newCustomer.cus_username, "\n")] = '\0';

        if (strlen(newCustomer.cus_username) == 0) {
            printf("Username cannot be empty. Please try again.\n");
        }

        else if (isDuplicateUsername(newCustomer.cus_username)) {
            printf("Username already taken. Please try another.\n");
        } else {
            break;
        }
    } while (1);

    // Password input with validation
    do {
        printf("Enter Password: ");
        fgets(newCustomer.cus_password, sizeof(newCustomer.cus_password), stdin);
        newCustomer.cus_password[strcspn(newCustomer.cus_password, "\n")] = '\0';


        if (!isValidPassword(newCustomer.cus_password)) {
            printf("Weak password. Must contain at least one uppercase, one lowercase, one digit, and one symbol.\n");
        }else{
            break;
        }
    } while (1);

    do {
        printf("Enter Full Name: ");
        fgets(newCustomer.cus_name, sizeof(newCustomer.cus_name), stdin);
        newCustomer.cus_name[strcspn(newCustomer.cus_name, "\n")] = '\0';

        if (strlen(newCustomer.cus_name) == 0) {
            printf("Full name cannot be empty. Please try again.\n");
        }
    } while (strlen(newCustomer.cus_name) == 0);
    convertSpacesToUnderscores(newCustomer.cus_name);

    // Email input with validation
    do {
        printf("Enter Email: ");
        fgets(newCustomer.cus_email, sizeof(newCustomer.cus_email), stdin);
        newCustomer.cus_email[strcspn(newCustomer.cus_email, "\n")] = '\0';

        if (!isValidEmail(newCustomer.cus_email)) {
            printf("Invalid email format! Must include '@' and end with '.com'\n");
        } else {
            break;
        }
    } while (1);

    // Phone number input with validation
    do {
        printf("Enter Phone Number: ");
        fgets(newCustomer.cus_phone, sizeof(newCustomer.cus_phone), stdin);
        newCustomer.cus_phone[strcspn(newCustomer.cus_phone, "\n")] = '\0';

        if (!isValidPhone(newCustomer.cus_phone)) {
            printf("Invalid phone number! Must be 10-15 digits.\n");
        } else {
            break;
        }
    } while (1);

    FILE* file = fopen("customer.txt", "a");
    if (file == NULL) {
        printf("Error opening customer.txt file.\n");
        return;
    }

    fprintf(file, "%s|%s|%s|%s|%s|%s\n", newCustomer.customer_id, newCustomer.cus_username, newCustomer.cus_password,
            newCustomer.cus_name, newCustomer.cus_email, newCustomer.cus_phone);
    fclose(file);

    printf("Sign-up successful!\n");
    sleep(2);
    customer(customer_id);
}

int isDuplicateUsername(const char *username) {
    FILE *file = fopen("customer.txt", "r");
    if (!file) return 0;

    char line[500], existingUsername[50];
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%*[^|]|%[^|]|", existingUsername);
        if (strcmp(username, existingUsername) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0; 
}

void cusMenu(char customer_id[]) {
    int choice;

    do {
        printf("\n--- Customer Menu ---\n");
        printf("1. Search and Book\n");
        printf("2. My Ticket\n");
        printf("3. Update Profile\n");
        printf("4. Notifications & Alerts\n");
        printf("5. Logout\n");

        printf("Enter your choice (1-5): ");
        while (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) {
            printf("Invalid input. Please enter a number between 1 and 5: ");
            clearInputBuffer();
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                searchNBook(customer_id);
                break;
            case 2:
                myTicket(customer_id);
                break;
            case 3:
                updateProfile(customer_id);
                break;
            case 4:
                viewNotifications(customer_id);
                break;
            case 5:
                printf("Logging out...\n");
                sleep(1);
                chooseRole();
                return;
        }
    } while (1);
}


int isValidEmail(const char* email) {
    int i = 0;
    int hasAt = 0;
    int hasDotCom = 0;

    //Check for @ and make sure it's not the first character
    while (email[i] != '\0') {
        if (email[i] == '@' && i > 0) {
            hasAt = 1;
            break;
        }
        i++;
    }

    if (!hasAt) return 0;

    int len = strlen(email);
    if (len >= 4 &&
        email[len - 4] == '.' &&
        email[len - 3] == 'c' &&
        email[len - 2] == 'o' &&
        email[len - 1] == 'm') {
        hasDotCom = 1;
    }

    if (!hasDotCom) return 0;

    return 1;
}

int isValidPhone(const char* phone) {
    int len = strlen(phone);
    if (len < 10 || len > 15) return 0;
    for (int i = 0; i < len; ++i) {
        if (phone[i] < '0' || phone[i] > '9') return 0;
    }
    return 1;
}

void searchNBook(char customer_id[]) {
    char customer_name[50] = ""; 
    char selectedDeparture[50], selectedArrival[50];
    char travel_date[15], dep_time[10], arr_time[10];
    char bus_plate[10];
    char selectedSeats[200] = "";
    int numSeats = 0;
    float departurePrice = 0, returnPrice = 0, totalPrice = 0;
    int isRoundTrip = 0;
    char return_date[15] = "";
    char return_dep_time[10] = "", return_arr_time[10] = "", return_bus_plate[10] = "";
    char returnSeats[200] = ""; 
    char schedule_id_departure[20] = "", schedule_id_return[20] = "";

    struct Schedule selectedDepartureSchedule;
    struct Schedule selectedReturnSchedule;   
    int departureIndex = -1;
    int returnIndex = -1;
    int endDepBookingIndex = 0; 

    struct Booking bookings[MAX_BOOKINGS];
    int bookingCount = 0;                  

    // --- 1. Load Routes from route.txt ---
    struct Route routes[MAX_ROUTES];
    FILE *routeFile = fopen("route.txt", "r");
    if (!routeFile) {
        perror("Error opening route.txt");
        return;
    }
    int numRoutes = 0;

    while (numRoutes < MAX_ROUTES &&
           fscanf(routeFile, " %9[^|]|%49[^|]|%49[^|]|%9[^\n]",
                  routes[numRoutes].route_id,
                  routes[numRoutes].departure,
                  routes[numRoutes].arrival,
                  routes[numRoutes].routeTime) == 4) 
    {
        trimWhitespace(routes[numRoutes].route_id);
        trimWhitespace(routes[numRoutes].departure);
        trimWhitespace(routes[numRoutes].arrival);
        trimWhitespace(routes[numRoutes].routeTime);
        numRoutes++;
    }
    fclose(routeFile);
    if (numRoutes == 0) {
        printf("Error: No routes loaded from route.txt\n");
        return;
    }

    // --- 2. Select Route ---
    selectRoute(selectedDeparture, selectedArrival, routes, numRoutes, customer_id);

    // --- 3. Enter Travel Date ---
    do {
        printf("Enter travel date (DD/MM/YYYY): ");
        scanf(" %[^\n]", travel_date);
    
        if (!isValidDateFormat(travel_date)) {
            printf("Invalid date format or value. Please use DD/MM/YYYY.\n");
        }
    } while (!isValidDateFormat(travel_date));
    
    trimWhitespace(travel_date); 

    // --- 4. One-way or Round-trip ---
    printf("Is this a one-way or round-trip booking? (1 = One-way, 2 = Round-trip): ");
    while (scanf("%d", &isRoundTrip) != 1 || (isRoundTrip != 1 && isRoundTrip != 2)) {
        printf("Invalid input. Please enter 1 or 2: ");
        // Clear buffer after invalid input
        while (getchar() != '\n' && getchar() != EOF);
    }
    // Clear buffer after successful scanf
    while (getchar() != '\n' && getchar() != EOF);


    // --- 5. Load Schedules from schedule.txt ---
    struct Schedule schedules[MAX_SCHEDULES];
    FILE *scheduleFile = fopen("schedule.txt", "r");
    if (!scheduleFile) {
        perror("Error opening schedule.txt");
        return;
    }
    int numSchedules = 0;
    while (numSchedules < MAX_SCHEDULES &&
           fscanf(scheduleFile, " %9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f", 
                  schedules[numSchedules].schedule_id,
                  schedules[numSchedules].bus_id,
                  schedules[numSchedules].route_id,
                  schedules[numSchedules].date,
                  schedules[numSchedules].departure_time,
                  schedules[numSchedules].arrival_time,
                  &schedules[numSchedules].available_seat,
                  &schedules[numSchedules].price) == 8) 
    {
        trimWhitespace(schedules[numSchedules].schedule_id);
        trimWhitespace(schedules[numSchedules].bus_id);
        trimWhitespace(schedules[numSchedules].route_id);
        trimWhitespace(schedules[numSchedules].date);
        trimWhitespace(schedules[numSchedules].departure_time);
        trimWhitespace(schedules[numSchedules].arrival_time);
        numSchedules++;
    }
    fclose(scheduleFile);
     if (numSchedules == 0) {
        printf("Error: No schedules loaded from schedule.txt\n");
        return;
    }

    // --- 6. Select Schedule for Departure ---
    departureIndex = selectSchedule(schedules, numSchedules, routes, numRoutes, selectedDeparture, selectedArrival, travel_date, customer_id);
    if (departureIndex == -1) {
        printf("No suitable departure schedule found or selected.\n");
        return; 
    }
    selectedDepartureSchedule = schedules[departureIndex]; 

    // --- 7. Book Seats for Departure ---
    int initialBookingIndexDeparture = bookingCount; 
    departurePrice = bookSeats(customer_id, &selectedDepartureSchedule, bookings, &bookingCount);
    if (departurePrice <= 0) { 
        printf("Departure booking failed (seats).\n");
        return;
    }
    numSeats = bookingCount - initialBookingIndexDeparture;
    endDepBookingIndex = bookingCount;
    totalPrice += departurePrice;

    // --- 8. If Round-Trip, Handle Return Booking ---
    if (isRoundTrip == 2) {
        returnPrice = handleReturnTrip(customer_id, schedules, numSchedules, routes, numRoutes,
                                     selectedDeparture, selectedArrival, bookings, &bookingCount,
                                     &returnIndex, return_date, returnSeats); 
        if (returnPrice <= 0 || returnIndex == -1) {
            printf("Return trip booking failed.\n");
            printf("Cancelling entire booking due to return trip failure.\n");
            return;
        }
        selectedReturnSchedule = schedules[returnIndex]; 
        totalPrice += returnPrice;
    }

    // A. Get Customer Name
    getCustomerDetails(customer_id, customer_name); 

    // B. Copy details from selectedDepartureSchedule
    strcpy(dep_time, selectedDepartureSchedule.departure_time);
    strcpy(arr_time, selectedDepartureSchedule.arrival_time);
    if (!getBusPlateNumber(selectedDepartureSchedule.bus_id, bus_plate, sizeof(bus_plate)))
    {
        strcpy(bus_plate, "N/A");
    }

    strcpy(schedule_id_departure, selectedDepartureSchedule.schedule_id);

    // C. Build departure seats string
    char departureSeatStr[200] = "";
    int firstSeatDep = 1;
    // Loop from where departure bookings started up to where they ended
    for (int i = initialBookingIndexDeparture; i < endDepBookingIndex; i++) {
         // Check schedule ID just to be safe 
         if (strcmp(bookings[i].schedule_id, schedule_id_departure) == 0) {
              if (!firstSeatDep) {
                  strcat(departureSeatStr, ", ");
              }
              strcat(departureSeatStr, bookings[i].seat);
              firstSeatDep = 0;
         }
    }
    strcpy(selectedSeats, departureSeatStr);

    // D. Copy details and prepare seats for return trip (if applicable)
    if (isRoundTrip == 2 && returnIndex != -1) {
        strcpy(return_dep_time, selectedReturnSchedule.departure_time);
        strcpy(return_arr_time, selectedReturnSchedule.arrival_time);
        if (!getBusPlateNumber(selectedReturnSchedule.bus_id, return_bus_plate, sizeof(return_bus_plate))) {
            strcpy(return_bus_plate, "N/A");
        }
        strcpy(schedule_id_return, selectedReturnSchedule.schedule_id);
    } else {
        
        strcpy(return_date, ""); 
        strcpy(return_dep_time, "");
        strcpy(return_arr_time, "");
        strcpy(return_bus_plate, "");
        strcpy(returnSeats, ""); 
        strcpy(schedule_id_return, "");
    }

    confirmAndPay(customer_id, customer_name, selectedDeparture, selectedArrival,
                  travel_date, dep_time, arr_time, bus_plate, selectedSeats,
                  departurePrice, returnPrice, numSeats, (isRoundTrip == 2), 
                  return_date, return_dep_time, return_arr_time, return_bus_plate,
                  returnSeats, schedule_id_departure, schedule_id_return);
}

void selectRoute(char selectedDeparture[], char selectedArrival[], struct Route routes[], int numRoutes, char customer_id[]) {
    char uniqueDepartures[MAX_ROUTES][50];
    int uniqueDepCount = 0;
    int depChoice, arrChoice;

    char frequentRoutes[5][100];
    int routeCount = 0;
    loadFrequentRoutes(customer_id, frequentRoutes, &routeCount);

    if (routeCount > 0) {
        printf("\n=== Your Saved Frequent Routes ===\n");
        for (int i = 0; i < routeCount; i++) {
            printf("%d. %s\n", i + 1, frequentRoutes[i]);
        }

        int option;
        do {
            printf("Use saved route? (Enter number or 0 to choose manually): ");
            if (scanf("%d", &option) != 1) {
                while (getchar() != '\n'); // clear invalid input
                option = -1;
            } else if (option < 0 || option > routeCount) {
                printf("Invalid option. Please enter a number between 0 and %d.\n", routeCount);
            }
        } while (option < 0 || option > routeCount);
        getchar();

        if (option > 0 && option <= routeCount) {
            sscanf(frequentRoutes[option - 1], "%99[^-]->%99[^-]", selectedDeparture, selectedArrival);
            selectedDeparture[strcspn(selectedDeparture, " ")] = '\0';
            selectedArrival[strcspn(selectedArrival, " ")] = '\0';
            return;
        }
    }

    // Collect unique departure locations
    printf("\nAvailable Departure Locations:\n");
    for (int i = 0; i < numRoutes; i++) {
        int isUnique = 1;
        for (int j = 0; j < uniqueDepCount; j++) {
            if (strcmp(routes[i].departure, uniqueDepartures[j]) == 0) {
                isUnique = 0;
                break;
            }
        }
        if (isUnique) {
            strcpy(uniqueDepartures[uniqueDepCount++], routes[i].departure);
        }
    }

    for (int i = 0; i < uniqueDepCount; i++) {
        char temp[50];
        strcpy(temp, uniqueDepartures[i]);
        convertUnderscoresToSpace(temp);
        printf("%d. %s\n", i + 1, temp);
    }

    printf("Enter departure number: ");
    scanf("%d", &depChoice);
    getchar();

    if (depChoice < 1 || depChoice > uniqueDepCount) {
        printf("Invalid departure selection.\n");
        return;
    }
    strcpy(selectedDeparture, uniqueDepartures[depChoice - 1]);

    // Collect unique arrival locations that are not the same as departure
    char uniqueArrivals[MAX_ROUTES][50];
    int uniqueArrCount = 0;

    printf("\nAvailable Arrival Locations from %s:\n", selectedDeparture);
    for (int i = 0; i < numRoutes; i++) {
        if (strcmp(routes[i].departure, selectedDeparture) == 0 && strcmp(routes[i].arrival, selectedDeparture) != 0) {
            int isUnique = 1;
            for (int j = 0; j < uniqueArrCount; j++) {
                if (strcmp(routes[i].arrival, uniqueArrivals[j]) == 0) {
                    isUnique = 0;
                    break;
                }
            }
            if (isUnique) {
                strcpy(uniqueArrivals[uniqueArrCount++], routes[i].arrival);
            }
        }
    }

    for (int i = 0; i < uniqueArrCount; i++) {
        char tempArrival[50];
        strcpy(tempArrival, uniqueArrivals[i]);
        convertUnderscoresToSpace(tempArrival);
        printf("%d. %s\n", i + 1, tempArrival);
    }
    if (uniqueArrCount == 0) {
        printf("No available arrival locations from %s.\n", selectedDeparture);
        return;
    }

    printf("Enter arrival number: ");
    scanf("%d", &arrChoice);
    getchar();

    if (arrChoice < 1 || arrChoice > uniqueArrCount) {
        printf("Invalid arrival selection.\n");
        exit(1);
    }
    strcpy(selectedArrival, uniqueArrivals[arrChoice - 1]);

    // Save if not already a frequent route
    int alreadySaved = 0;
    for (int i = 0; i < routeCount; i++) {
        char dep[30], arr[30];
        sscanf(frequentRoutes[i], "%99[^-]->%99[^-]", dep, arr);
        if (strcmp(dep, selectedDeparture) == 0 && strcmp(arr, selectedArrival) == 0) {
            alreadySaved = 1;
            break;
        }
    }

    if (!alreadySaved && routeCount < 5) {
        promptToSaveFrequentRoute(customer_id, selectedDeparture, selectedArrival);
    }
}

int selectSchedule(struct Schedule schedules[], int numSchedules, struct Route routes[], int numRoutes, 
                   char selectedDeparture[], char selectedArrival[], char travelDate[], char customer_id[]) {
    trimNewline(selectedDeparture);
    trimNewline(selectedArrival);
    trimNewline(travelDate);

    int matchingIndexes[10];  // Store original indexes of matching schedules
    int matchingCount = 0;

    printf("\n=== Available Schedules ===\n");
    printf("%-5s | %-12s | %-28s | %-15s | %-12s | %-12s | %-10s | %-10s\n",
           "No.", "Schedule ID", "Route", "Date", "Departure", "Arrival", "Seats", "Price");
    printf("---------------------------------------------------------------------------------------------------------------------------\n");

    // Loop and find matching schedules
    for (int i = 0; i < numSchedules; i++) {
        for (int j = 0; j < numRoutes; j++) {
            trimNewline(routes[j].departure);
            trimNewline(routes[j].arrival);
            trimNewline(schedules[i].date);

            if (strcmp(routes[j].route_id, schedules[i].route_id) == 0 &&
                strcasecmp(routes[j].departure, selectedDeparture) == 0 &&
                strcasecmp(routes[j].arrival, selectedArrival) == 0 &&
                strcmp(schedules[i].date, travelDate) == 0) {

                char routeDisplay[45];
                sprintf(routeDisplay, "%s -> %s", routes[j].departure, routes[j].arrival);
                printf("%-5d | %-12s | %-28s | %-15s | %-12s | %-12s | %-10d | RM%-9.2f\n",
                       matchingCount + 1,
                       schedules[i].schedule_id,
                       routeDisplay,
                       schedules[i].date,
                       schedules[i].departure_time,
                       schedules[i].arrival_time,
                       schedules[i].available_seat,
                       schedules[i].price);
                matchingIndexes[matchingCount++] = i;
            }
        }
    }

    if (matchingCount == 0) {
        printf("No matching schedules found.\n");
        return -1;
    }

    int choice;
    do {
        printf("\nPlease select a schedule by number (1-%d): ", matchingCount);
        scanf("%d", &choice);

        if (choice < 1 || choice > matchingCount) {
            printf("Invalid selection. Please enter a number between 1 and %d.\n", matchingCount);
        }
    } while (choice < 1 || choice > matchingCount);

    int selectedIndex = matchingIndexes[choice - 1];
    printf("Schedule %s selected successfully.\n", schedules[selectedIndex].schedule_id);
    return selectedIndex;
}


float bookSeats(char customer_id[], struct Schedule *selectedSchedule, struct Booking bookings[], int *bookingCount) {
    int numTickets;
    char seats[10][4]; 
    float totalPrice = 0;

    // Display the seat layout before entering seats
    displaySeats(selectedSchedule->schedule_id, bookings, *bookingCount);

    printf("Enter number of pax: ");
    while (scanf("%d", &numTickets) != 1 || numTickets <= 0 || numTickets > 10) {
        printf("Invalid input. Please enter a positive number (max 10): ");
        while(getchar() != '\n');  // Clear the buffer within the error loop
    }

    while(getchar() != '\n' && getchar() != EOF);

    // Loop to enter seats
    for (int i = 0; i < numTickets; i++) {
        int validSeat = 0;
        while (!validSeat) { 
            char inputBuffer[10];
            int inputOk = 0; 

            printf("Enter seat %d (e.g., 1A): ", i + 1); 

            if (fgets(inputBuffer, sizeof(inputBuffer), stdin) != NULL) {
                trimWhitespace(inputBuffer); 
                if (strlen(inputBuffer) > 0 && strlen(inputBuffer) < 4) {
                    for (int j = 0; inputBuffer[j]; j++) {
                        inputBuffer[j] = toupper((unsigned char)inputBuffer[j]);
                    }
                     strcpy(seats[i], inputBuffer);
                     inputOk = 1;          
                } else if (strlen(inputBuffer) == 0) {
                     printf("No input detected. Please try again.\n");
                } else {
                     printf("Seat code '%s' is invalid length.\n", inputBuffer);
                     if (strchr(inputBuffer, '\n') == NULL) { 
                         while(getchar() != '\n' && getchar() != EOF);
                     }
                }
            } else {
                printf("Error reading input.\n");
                return 0.0;
            }

            if (inputOk) { 
                if (!isSeatAvailable(selectedSchedule->schedule_id, seats[i], bookings, *bookingCount)) {
                    printf("Seat %s is already taken. Please choose another one.\n", seats[i]);
                    displaySeats(selectedSchedule->schedule_id, bookings, *bookingCount); 
                } else {
                    printf("Seat %s selected.\n", seats[i]); // User feedback
                    validSeat = 1; 
                }
            }
        } 
        
    } 

    int initialBookingIndex = *bookingCount;
    for (int i = 0; i < numTickets; i++) {
        struct Booking booking;
        char currentDate[15], currentTime[10];
        getCurrentDateTime(currentDate, currentTime);

        generateBookingID(booking.booking_id);
        strcpy(booking.customer_id, customer_id);
        strcpy(booking.schedule_id, selectedSchedule->schedule_id);
        strcpy(booking.seat, seats[i]);
        strcpy(booking.status, "Pending"); 
        strcpy(booking.booking_date, currentDate);
        strcpy(booking.booking_time, currentTime);
        booking.totalAmount = selectedSchedule->price;

        if (*bookingCount < MAX_BOOKINGS) {
             bookings[*bookingCount] = booking;
             (*bookingCount)++;
        } else {
            printf("Error: Maximum number of bookings reached. Cannot add more seats.\n");

            *bookingCount = initialBookingIndex; 
            return 0.0; 
        }
    }

    // --- Update Schedule File (Reduce available seats) ---
    selectedSchedule->available_seat -= numTickets; 

    FILE *scheduleFile = fopen("schedule.txt", "r");
    if (!scheduleFile) {
        perror("Error opening schedule.txt for reading"); 

        *bookingCount = initialBookingIndex; 
        selectedSchedule->available_seat += numTickets; 
        return 0;
    }

    struct Schedule allSchedules[MAX_SCHEDULES];
    int scheduleCount = 0;
    int readResult;

    while (scheduleCount < MAX_SCHEDULES &&
           (readResult = fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                  allSchedules[scheduleCount].schedule_id,
                  allSchedules[scheduleCount].bus_id,
                  allSchedules[scheduleCount].route_id,
                  allSchedules[scheduleCount].date,
                  allSchedules[scheduleCount].departure_time,
                  allSchedules[scheduleCount].arrival_time,
                  &allSchedules[scheduleCount].available_seat,
                  &allSchedules[scheduleCount].price)) == 8) {

        trimWhitespace(allSchedules[scheduleCount].schedule_id);
        trimWhitespace(allSchedules[scheduleCount].bus_id);
        trimWhitespace(allSchedules[scheduleCount].route_id);
        trimWhitespace(allSchedules[scheduleCount].date);
        trimWhitespace(allSchedules[scheduleCount].departure_time);
        trimWhitespace(allSchedules[scheduleCount].arrival_time);
        scheduleCount++;
    }
    fclose(scheduleFile);

    int found = 0;
    trimWhitespace(selectedSchedule->schedule_id);
    for (int i = 0; i < scheduleCount; i++) {
        if (strcmp(allSchedules[i].schedule_id, selectedSchedule->schedule_id) == 0) {
            allSchedules[i].available_seat = selectedSchedule->available_seat;
            found = 1;
            break;
        }
    }

    if (!found) {
         printf("Error: Could not find schedule %s to update seat count in memory.\n", selectedSchedule->schedule_id);
         *bookingCount = initialBookingIndex;
         selectedSchedule->available_seat += numTickets;
         return 0.0;
    }


    // Write the updated schedules back to the file
    scheduleFile = fopen("schedule.txt", "w");
    if (!scheduleFile) {
        perror("Error opening schedule.txt for writing");
        *bookingCount = initialBookingIndex;
        selectedSchedule->available_seat += numTickets;
        return 0;
    }

    for (int i = 0; i < scheduleCount; i++) {
        fprintf(scheduleFile, "%s|%s|%s|%s|%s|%s|%d|%.2f\n",
                allSchedules[i].schedule_id,
                allSchedules[i].bus_id,
                allSchedules[i].route_id,
                allSchedules[i].date,
                allSchedules[i].departure_time,
                allSchedules[i].arrival_time,
                allSchedules[i].available_seat,
                allSchedules[i].price);
    }
    fclose(scheduleFile);

    totalPrice = selectedSchedule->price * numTickets;

    return totalPrice;
}

int isSeatAvailable(char *schedule_id, char *seat, struct Booking bookings[], int bookingCount) {
    for (int i = 0; i < bookingCount; i++) {
        if (strcmp(bookings[i].schedule_id, schedule_id) == 0 && strcmp(bookings[i].seat, seat) == 0) {
            return 0;  // Seat is already taken
        }
    }
    return 1;  // Seat is available
}

float handleReturnTrip(char customer_id[], struct Schedule schedules[], int numSchedules, struct Route routes[], int numRoutes, char source[], char destination[], 
    struct Booking bookings[], int *bookingCount, int *returnIndexPtr, char returnDateStr[], char returnSeatsStr[] )
{
    char returnDate[15], sourceCopy[50], destinationCopy[50];
    int returnIndexes[50], count = 0;
    int selectedIndex = -1;

    // Swap source and destination
    strcpy(sourceCopy, destination);
    strcpy(destinationCopy, source);
    trimNewline(sourceCopy);
    trimNewline(destinationCopy);

    printf("\nReturn trip route: %s -> %s\n", sourceCopy, destinationCopy);

    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Enter return date (DD/MM/YYYY): ");
    if (fgets(returnDate, sizeof(returnDate), stdin) == NULL) {
        printf("Error reading return date.\n");
        if(feof(stdin)){
            printf("End of input detected.\n");
        }
        else if (ferror(stdin)){
            perror("Error reading from stdin");
        }
        return 0.0; 
    }
    trimNewline(returnDate);

    
    // Display return schedules
    printf("\n=== Available Return Trip Schedules ===\n");
    printf("%-5s | %-12s | %-28s | %-15s | %-12s | %-12s | %-10s | %-10s\n",
           "No.", "Schedule ID", "Route", "Date", "Departure", "Arrival", "Seats", "Price");
    printf("-------------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < numSchedules; i++) {
        trimWhitespace(schedules[i].date);
        trimWhitespace(schedules[i].route_id);
        for (int j = 0; j < numRoutes; j++) {
            trimWhitespace(routes[j].departure);
            trimWhitespace(routes[j].arrival);
            trimWhitespace(routes[j].route_id);

            if (
                strcmp(schedules[i].route_id, routes[j].route_id) == 0 &&
                strcasecmp(routes[j].departure, sourceCopy) == 0 &&
                strcasecmp(routes[j].arrival, destinationCopy) == 0 &&
                strcmp(schedules[i].date, returnDate) == 0
            ) {
                char routeDisplay[60];
                sprintf(routeDisplay, "%s -> %s", routes[j].departure, routes[j].arrival);
                printf("%-5d | %-12s | %-28s | %-15s | %-12s | %-12s | %-10d | RM%-9.2f\n",
                       count + 1,
                       schedules[i].schedule_id,
                       routeDisplay, 
                       schedules[i].date,
                       schedules[i].departure_time,
                       schedules[i].arrival_time,
                       schedules[i].available_seat,
                       schedules[i].price);

                if (count < sizeof(returnIndexes) / sizeof(returnIndexes[0])) {
                    returnIndexes[count++] = i;
                } else {
                    printf("DEBUG: returnIndexes array is full.\n");
                }
            }
        }
    }

    if (count == 0) {
        printf("No return schedules found for %s -> %s on %s\n", sourceCopy, destinationCopy, returnDate);
        *returnIndexPtr = -1; 
        strcpy(returnDateStr, "");
        strcpy(returnSeatsStr, "");
        return 0.0;
    }

    int selection;
    int scanf_result;
    do {
        printf("\nSelect a return trip by number (1-%d): ", count);
        scanf_result = scanf("%d", &selection);
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF);
        if (scanf_result != 1) {
            printf("Invalid input. Please enter a number.\n");
        selection = 0;
        }else if (selection < 1 || selection > count) {
            printf("Invalid selection. Try again.\n");
        }
    } while (selection < 1 || selection > count);

    // Book the selected return schedule
    selectedIndex = returnIndexes[selection - 1];
    printf("\n--- Booking Seats for Return Trip ---\n");
    int initialBookingIndexReturn = *bookingCount;

    float returnPrice = bookSeats(customer_id, &schedules[selectedIndex], bookings, bookingCount);

    if (returnPrice <= 0) {
        printf("Failed to book return trip seats.\n");
        *returnIndexPtr = -1; 

        strcpy(returnDateStr, "");
        strcpy(returnSeatsStr, "");
        return 0.0; 
    }

    char constructedReturnSeats[200] = ""; 
    int firstSeatRet = 1;
    int finalBookingIndexReturn = *bookingCount;
    for (int i = initialBookingIndexReturn; i < finalBookingIndexReturn; i++) {

        if (strcmp(bookings[i].schedule_id, schedules[selectedIndex].schedule_id) == 0) {
             if (!firstSeatRet) {
                 strcat(constructedReturnSeats, ", ");
             }
             strcat(constructedReturnSeats, bookings[i].seat);
             firstSeatRet = 0;
        }
    }

    *returnIndexPtr = selectedIndex;    
    strcpy(returnDateStr, returnDate);      
    strcpy(returnSeatsStr, constructedReturnSeats);

    printf("\nReturn trip booked successfully!\nSchedule ID: %s\nDate: %s\n",
        schedules[selectedIndex].schedule_id,
        schedules[selectedIndex].date);

    return returnPrice;
}

void confirmAndPay(char customer_id[], char customer_name[], char departure[], char arrival[],
                   char travel_date[], char departure_time[], char arrival_time[],
                   char bus_plate[], char seats[], float departurePrice, float returnPrice,
                   int numSeats, int isRoundTrip, char return_date[], char return_time[],
                   char return_arrival_time[], char return_bus_plate[], char return_seats[],
                   char schedule_id_departure[], char schedule_id_return[]) {

    float grandTotal = departurePrice + (isRoundTrip ? returnPrice : 0);
    char confirm;

    convertUnderscoresToSpace(customer_name);
    convertUnderscoresToSpace(departure);
    convertUnderscoresToSpace(arrival);
    
    printf("\n===== Booking Confirmation =====\n");
    printf("Customer        : %s\n", customer_name);
    printf("From            : %s\n", departure);
    printf("To              : %s\n", arrival);
    printf("Travel Date     : %s\n", travel_date);
    printf("Departure Time  : %s\n", departure_time);
    printf("Arrival Time    : %s\n", arrival_time);
    printf("Bus Plate       : %s\n", bus_plate);
    printf("Seats           : %s\n", seats);
    printf("Price           : RM%.2f\n", departurePrice);

    if (isRoundTrip) {
        printf("\n-- Return Trip --\n");
        printf("From            : %s\n", arrival);
        printf("To              : %s\n", departure);
        printf("Return Date     : %s\n", return_date);
        printf("Departure Time  : %s\n", return_time);
        printf("Arrival Time    : %s\n", return_arrival_time);
        printf("Bus Plate       : %s\n", return_bus_plate);
        printf("Seats           : %s\n", return_seats);
        printf("Return Price    : RM%.2f\n", returnPrice);
    }

    printf("\nTotal Departure Price : RM%.2f", departurePrice);
    if (isRoundTrip) printf("\nTotal Return Price    : RM%.2f", returnPrice);
    printf("\nGrand Total           : RM%.2f\n", grandTotal);

    do {
        printf("\nProceed to payment? (Y/N): ");
        if (scanf(" %c", &confirm) != 1) {
            while (getchar() != '\n'); 
            confirm = ' '; // reset
        } else {
            while (getchar() != '\n');
            if (confirm != 'Y' && confirm != 'y' && confirm != 'N' && confirm != 'n') {
                printf("Invalid input. Please enter Y or N.\n");
                confirm = ' '; 
            }
        }
    } while (confirm != 'Y' && confirm != 'y' && confirm != 'N' && confirm != 'n');

    if (confirm == 'Y' || confirm == 'y') {
        char booking_id_dep[20], booking_id_ret[20], payment_method[30];
        generateBookingID(booking_id_dep);
        generateBookingID(booking_id_ret);

        // Append departure booking to booking.txt
        FILE *f = fopen("booking.txt", "a");
        if (f) {
            char currentDate[15], currentTime[10];
            getCurrentDateTime(currentDate, currentTime);
            fprintf(f, "%s|%s|%s|%s|%s|%s|%.2f|%s\n",
                    booking_id_dep, customer_id, schedule_id_departure, seats,
                    currentDate, currentTime, departurePrice, "Pending");

            if (isRoundTrip) {
                fprintf(f, "%s|%s|%s|%s|%s|%s|%.2f|%s\n",
                        booking_id_ret, customer_id, schedule_id_return, return_seats,
                        currentDate, currentTime, returnPrice, "Pending");
            }
            fclose(f);
        }

        // Call processPayment only ONCE with combined total
        processPayment(customer_id, grandTotal, booking_id_dep, numSeats, departure, arrival, travel_date, departure_time, payment_method);

        // Update schedule seat count
        reduceScheduleSeats(schedule_id_departure, numSeats);
        if (isRoundTrip) {
            updateBookingStatusToConfirmed(booking_id_ret); 
            reduceScheduleSeats(schedule_id_return, numSeats);
        }
    } else {
        printf("Booking cancelled by customer.\n");
    }
}

void displaySeats(char schedule_id[], struct Booking currentBookings[], int currentBookingCount) {
    char bookedSeats[200][4];  // Store booked seat codes
    int bookedCount = 0;

    FILE *file = fopen("booking.txt", "r");
    if (!file) {
        printf("Error: Cannot open booking.txt\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char booking_id[20], customer_id[20], file_schedule_id[20];
        char seat[10], booking_date[20], booking_time[15];
        float totalAmount;
        char status[20];
        int parsed = sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%9[^|]|%f|%9[^\n]",
                            booking_id, customer_id, file_schedule_id, seat,
                            booking_date, booking_time, &totalAmount, status);

        if (parsed != 8){ 
            continue;}

        trimNewline(file_schedule_id);
        trimNewline(seat);
        trimNewline(status);

        // Only track booked (non-cancelled) seats for this schedule
        if (strcmp(file_schedule_id, schedule_id) == 0 && strcmp(status, "Cancelled") != 0) {
            if (bookedCount < 100) {
                seat[strlen(seat) - 1] = toupper(seat[strlen(seat) - 1]); // Normalize seat format
                strcpy(bookedSeats[bookedCount++], seat);
            }
        }
    }
    fclose(file);

    // Display the seat layout
    printf("\nSeat Layout for Schedule %s:\n", schedule_id);
    printf("Legend: [XX] = Booked, [1A] = Available\n\n");

    for (int row = 1; row <= 10; row++) {
        for (int col = 0; col < 4; col++) {
            char seatCode[4];
            snprintf(seatCode, sizeof(seatCode), "%d%c", row, 'A' + col);
            seatCode[strlen(seatCode) - 1] = toupper(seatCode[strlen(seatCode) - 1]);

            int isBooked = 0;
            for (int i = 0; i < bookedCount; i++) {
                if (strcmp(seatCode, bookedSeats[i]) == 0) {
                    isBooked = 1;
                    break;
                }
            }

            if (isBooked)
                printf("[XX] ");
            else
                printf("[%s] ", seatCode);
        }
        printf("\n");
    }
}

void promptToSaveFrequentRoute(char customer_id[], char departure[], char arrival[]) {
    char choice;
    printf("Would you like to save this route as a frequent route? (Y/N): ");
    scanf(" %c", &choice);
    trimNewline(&choice);

    if (toupper(choice) == 'Y') {
        FILE *fp = fopen("frequent_routes.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "%s|%s|%s\n", customer_id, departure, arrival);
            fclose(fp);
            printf("Route saved successfully!\n");
        } else {
            printf("Error saving frequent route.\n");
        }
    }
}

void promptToSavePaymentMethod(char customer_id[], char payment_method[]) {
    char choice;
    printf("Would you like to save this payment method for quick booking? (Y/N): ");
    scanf(" %c", &choice);
    trimNewline(&choice);

    if (toupper(choice) == 'Y') {
        FILE *fp = fopen("saved_payments.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "%s|%s\n", customer_id, payment_method);
            fclose(fp);
            printf("Payment method saved successfully!\n");
        } else {
            printf("Error saving payment method.\n");
        }
    }
}


void myTicket(char customer_id[]) {
    int choice;

    printf("\n--- My Tickets ---\n");
    printf("1. Upcoming Tickets\n");
    printf("2. Past Tickets\n");
    printf("3. Cancel Ticket\n");
    printf("4. Back\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    clearInputBuffer(); // Consume the newline left by scanf

    if (choice == 1) {
        displayUpcomingTickets(customer_id);
    } else if (choice == 2) {
        viewPastTickets(customer_id);
    } else if (choice == 3) {
        cancelTicket(customer_id);
    } else if (choice ==4) {
        cusMenu(customer_id);
    } else {
        printf("Invalid choice.\n");
    }
}

void displayUpcomingTickets(char customer_id[])
{
    FILE *bookingFile = fopen("booking.txt", "r");
    FILE *scheduleFile = fopen("schedule.txt", "r");
    FILE *routeFile = fopen("route.txt", "r");
    FILE *customerFile = fopen("customer.txt", "r");

    if (!bookingFile || !scheduleFile || !routeFile || !customerFile) {
        printf("Error opening files.\n");
        return;
    }

    struct Booking booking;
    struct Schedule schedule;
    struct Route route;
    struct Bus bus;
    struct Customer customer;

    char line[300];
    char customerName[100] = "Unknown";
    int foundTickets = 0;

    // Get customer's name
    while (fgets(line, sizeof(line), customerFile)) {
        char temp_cust_id[20], temp_user[50], temp_pass[50], temp_name[100], temp_email[50], temp_phone[20];
         if (sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%99[^|]|%99[^|]|%19[^\n]",
               temp_cust_id, temp_user, temp_pass, temp_name, temp_email, temp_phone) == 6) {
            trimWhitespace(temp_cust_id);
            trimWhitespace(temp_name);
            if (strcmp(temp_cust_id, customer_id) == 0) {
                strcpy(customerName, temp_name);
                break; // Found the name
            }
        }
    }
    fclose(customerFile); 

    printf("\n--- Upcoming Tickets for %s ---\n", customerName);
    

    // Print header
    printf("\n%-20s %-12s %-20s %-20s %-10s %-10s %-12s %-6s %-8s\n",
           "Customer Name", "Event Date", "From", "To", "Dep Time", "Arr Time", "Bus Plate", "Seat", "Price");
    printf("----------------------------------------------------------------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), bookingFile)) {
        // Corrected order for booking fields
        if(sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%9[^|]|%f|%9[^|]",
               booking.booking_id, booking.customer_id, booking.schedule_id,
               booking.seat, booking.booking_date, booking.booking_time, &booking.totalAmount, booking.status) != 8){
                continue;
               }
                trimWhitespace(booking.customer_id);
                trimWhitespace(booking.schedule_id);
                trimWhitespace(booking.seat);
                trimWhitespace(booking.status);

                if (strcmp(booking.customer_id, customer_id) != 0) continue;
                if (strcmp(booking.status, "Confirmed") != 0) continue;

        // Find matching schedule
        rewind(scheduleFile);
        int scheduleFound = 0;
        while (fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      schedule.schedule_id, schedule.bus_id, schedule.route_id, schedule.date,
                      schedule.departure_time, schedule.arrival_time, &schedule.available_seat, &schedule.price) == 8){
            trimWhitespace(schedule.schedule_id); 
            trimWhitespace(schedule.bus_id);
            trimWhitespace(schedule.route_id);
            trimWhitespace(schedule.date);
            trimWhitespace(schedule.departure_time);
            trimWhitespace(schedule.arrival_time);

            if (strcmp(schedule.schedule_id, booking.schedule_id) == 0) {
                scheduleFound = 1;
                break;
            }
        }
        if (!scheduleFound) {
            continue;
        }
        // Check if it's upcoming
        int dateComparisonResult = compareDateToToday(schedule.date);
        if (dateComparisonResult >= 0) {
            // Find matching route
            rewind(routeFile);
            int routeFound = 0;
            while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                          route.route_id, route.departure, route.arrival, route.routeTime) == 4) {
                trimWhitespace(route.route_id);
                trimWhitespace(route.departure);
                trimWhitespace(route.arrival);
                if (strcmp(route.route_id, schedule.route_id) == 0) {
                    routeFound = 1;
                    break;
                }
            }
            if (!routeFound) {
                continue;
            }

            // Find matching bus
            if (!loadBusByID(schedule.bus_id, &bus)) {
                continue;
            }

            // Display the upcoming ticket
            printf("%-20s %-12s %-20s %-20s %-10s %-10s %-12s %-6s RM%.2f\n",
                   customerName, schedule.date, route.departure, route.arrival,
                   schedule.departure_time, schedule.arrival_time, bus.bus_plate,
                   booking.seat, booking.totalAmount);

            foundTickets = 1;
        
        }
        else{
            printf("Date %s is NOT upcoming/today. Skipping.\n", schedule.date, dateComparisonResult);
        }
    }

    if (!foundTickets)
        printf("No upcoming tickets found.\n");

    fclose(bookingFile);
    fclose(scheduleFile);
    fclose(routeFile);
    fclose(customerFile);

    waitForEnter();
}

int loadBusByID(char busID[], struct Bus *bus) {
    FILE *busFile = fopen("bus.txt", "r");
    if (!busFile) {
        printf("Failed to open bus.txt\n");
        return 0;
    }

    int found = 0;

    strcpy(bus->bus_id, "");
    strcpy(bus->bus_plate, "N/A");
    bus->bus_capacity = 0;
    strcpy(bus->bus_status, "");

    char file_bus_id[20];
    char file_plate[20];
    int capacity;
    char status[30];

    while (fscanf(busFile, "%9[^|]|%9[^|]|%d|%29[^\n]\n", file_bus_id, file_plate, &capacity, status) == 4) {
        trimWhitespace(file_bus_id);
        trimWhitespace(file_plate);
        trimWhitespace(status);
        trimWhitespace(busID);

        if (strcmp(file_bus_id, busID) == 0) {

            strcpy(bus->bus_id, file_bus_id);
            strcpy(bus->bus_plate, file_plate);
            bus->bus_capacity = capacity;
            strcpy(bus->bus_status, status);
            found = 1; // Set found flag
            break; // Exit loop once found
        }
    }
    fclose(busFile);
    return found; // found
}

void viewPastTickets(char customer_id[])
{
    FILE *bookingFile = fopen("booking.txt", "r");
    FILE *scheduleFile = fopen("schedule.txt", "r");
    FILE *routeFile = fopen("route.txt", "r");
    FILE *customerFile = fopen("customer.txt", "r");

    if (!bookingFile || !scheduleFile || !routeFile || !customerFile) {
        printf("Error opening files.\n");
        return;
    }

    struct Booking booking;
    struct Schedule schedule;
    struct Route route;
    struct Bus bus;
    struct Customer customer;

    char line[300];
    char customerName[100] = "Unknown";
    int foundTickets = 0;

    // Get customer's name
    while (fgets(line, sizeof(line), customerFile)) {
        char temp_cust_id[20], temp_user[50], temp_pass[50], temp_name[100], temp_email[50], temp_phone[20];
        if (sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%99[^|]|%99[^|]|%19[^|\n]",
            temp_cust_id, temp_user, temp_pass, temp_name, temp_email, temp_phone) == 6){
            trimWhitespace(temp_cust_id);
            trimWhitespace(temp_name);
            if (strcmp(temp_cust_id, customer_id) == 0) {
                strcpy(customerName, temp_name);
                break;
            }
        }
    }
    fclose(customerFile);

    // Print header
    printf("\n--- Past Tickets for %s (%s) ---\n", customerName, customer_id);
    printf("\n%-20s %-12s %-20s %-20s %-10s %-10s %-12s %-6s %-8s\n",
           "Customer Name", "Event Date", "From", "To", "Dep Time", "Arr Time", "Bus Plate", "Seat", "Price");
    printf("----------------------------------------------------------------------------------------------------------------------------------\n");


    while (fgets(line, sizeof(line), bookingFile)) {
        // Corrected order for booking fields
        if(sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%9[^|]|%f|%9[^\n]",
            booking.booking_id, booking.customer_id, booking.schedule_id,
            booking.seat, booking.booking_date, booking.booking_time, &booking.totalAmount, booking.status) != 8){
                continue;
            }
            trimWhitespace(booking.customer_id);
            trimWhitespace(booking.schedule_id);
            trimWhitespace(booking.seat);
            trimWhitespace(booking.status);

        if (strcmp(booking.customer_id, customer_id) != 0)

        // Find matching schedule
        rewind(scheduleFile);
        int scheduleFound = 0;
        while (fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      schedule.schedule_id, schedule.bus_id, schedule.route_id, schedule.date,
                      schedule.departure_time, schedule.arrival_time, &schedule.available_seat, &schedule.price) == 8){
                        trimWhitespace(schedule.schedule_id); 
                        trimWhitespace(schedule.bus_id);     
                        trimWhitespace(schedule.route_id);
                        trimWhitespace(schedule.date);
                        trimWhitespace(schedule.departure_time);
                        trimWhitespace(schedule.arrival_time); 
            if (strcmp(schedule.schedule_id, booking.schedule_id) == 0) {
                scheduleFound = 1;
                break;
            }
        }
        if (!scheduleFound) continue;

        // Check if it's past
        if (compareDateToToday(schedule.date) == -1) {

            // Find matching route
            rewind(routeFile);
            int routeFound = 0;
            while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]\n",
                          route.route_id, route.departure, route.arrival, route.routeTime) == 4) {
                            trimWhitespace(route.route_id);
                            trimWhitespace(route.departure);
                            trimWhitespace(route.arrival);    
                if (strcmp(route.route_id, schedule.route_id) == 0) {
                    routeFound = 1;
                    break;
                }
            }
            if (!routeFound) {
                continue;
            }

            // Find matching bus
            if (!loadBusByID(schedule.bus_id, &bus)) {
                strcpy(bus.bus_plate,"N/A");
            }

            // Display the past ticket
            printf("%-20s %-12s %-20s %-20s %-10s %-10s %-12s %-6s RM%.2f\n",
                   customerName, schedule.date, route.departure, route.arrival,
                   schedule.departure_time, schedule.arrival_time, bus.bus_plate,
                   booking.seat, booking.totalAmount);

            foundTickets = 1;
        
        }
    }

    if (!foundTickets)
        printf("No past tickets found.\n");

    fclose(bookingFile);
    fclose(scheduleFile);
    fclose(routeFile);

    fclose(customerFile);

    waitForEnter();
}

void cancelTicket(char customer_id[])
{
    FILE *bookingFile = fopen("booking.txt", "r+");
    FILE *customerFile = fopen("customer.txt", "r");
    FILE *scheduleFile = fopen("schedule.txt", "r+");

    if (!bookingFile || !customerFile || !scheduleFile) {
        perror("Error opening required files");
        if (bookingFile) fclose(bookingFile);
        if (customerFile) fclose(customerFile);
        if (scheduleFile) fclose(scheduleFile);
        return;
    }

    // Get Customer Name
    char line[300], customerName[100] = "Unknown";
    while (fgets(line, sizeof(line), customerFile)) {
        char id[20], user[50], pass[50], name[100], email[50], phone[20];
        if (sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%99[^|]|%99[^|]|%19[^\n]", id, user, pass, name, email, phone) == 6) {
            trimWhitespace(id);
            if (strcmp(id, customer_id) == 0) {
                strcpy(customerName, name);
                break;
            }
        }
    }
    fclose(customerFile);

    // Load Bookings into Memory
    struct Booking bookings[100];
    int count = 0;
    rewind(bookingFile);
    while (fgets(line, sizeof(line), bookingFile)) {
        struct Booking b;
        if (sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%9[^|]|%f|%9[^\n]",
                   b.booking_id, b.customer_id, b.schedule_id, b.seat, b.booking_date,
                   b.booking_time, &b.totalAmount, b.status) == 8) {
            trimWhitespace(b.customer_id);
            trimWhitespace(b.status);
            trimWhitespace(b.schedule_id);
            if (strcmp(b.customer_id, customer_id) == 0 && strcmp(b.status, "Confirmed") == 0) {
                // Get schedule info
                rewind(scheduleFile);
                struct Schedule sched;
                while (fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                              sched.schedule_id, sched.bus_id, sched.route_id, sched.date,
                              sched.departure_time, sched.arrival_time, &sched.available_seat, &sched.price) == 8) {
                    trimWhitespace(sched.schedule_id);
                    if (strcmp(sched.schedule_id, b.schedule_id) == 0) {
                        // check date is today or future
                        if (compareDateToToday(sched.date) >= 0) {
                            bookings[count++] = b;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (count == 0) {
        printf("No upcoming confirmed bookings found.\n");
        fclose(bookingFile);
        fclose(scheduleFile);
        waitForEnter();
        return;
    }

    // Display
    printf("\n--- Cancel Ticket for %s ---\n", customerName);
    printf("\n%-4s %-12s %-15s %-15s %-10s %-10s %-12s %-6s %-8s\n",
           "No.", "Booking ID", "From", "To", "Dep Time", "Arr Time", "Bus Plate", "Seat", "Price");
    printf("--------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        struct Schedule sched;
        struct Route route;
        struct Bus bus;

        // Fetch schedule
        rewind(scheduleFile);
        while (fscanf(scheduleFile, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f\n",
                      sched.schedule_id, sched.bus_id, sched.route_id, sched.date,
                      sched.departure_time, sched.arrival_time, &sched.available_seat, &sched.price) == 8) {
            trimWhitespace(sched.schedule_id);
            if (strcmp(sched.schedule_id, bookings[i].schedule_id) == 0) break;
        }

        // Fetch route
        FILE *routeFile = fopen("route.txt", "r");
        if (routeFile) {
            while (fscanf(routeFile, "%9[^|]|%49[^|]|%49[^|]|%9[^\n]",
                          route.route_id, route.departure, route.arrival, route.routeTime) == 4) {
                trimWhitespace(route.route_id);
                if (strcmp(route.route_id, sched.route_id) == 0) break;
            }
            fclose(routeFile);
        }

        // Fetch bus
        loadBusByID(sched.bus_id, &bus);

        printf("%-4d %-12s %-15s %-15s %-10s %-10s %-12s %-6s RM%-7.2f\n",
               i + 1, bookings[i].booking_id, route.departure, route.arrival,
               sched.departure_time, sched.arrival_time, bus.bus_plate,
               bookings[i].seat, bookings[i].totalAmount);
    }

    // Prompt
    int choice = 0;
    printf("\nEnter the ticket number to cancel (0 to exit): ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > count) {
        printf("Cancellation aborted.\n");
        fclose(bookingFile);
        fclose(scheduleFile);
        return;
    }
    clearInputBuffer();

    // Cancel all bookings with the same booking ID
    char cancelId[20];
    strcpy(cancelId, bookings[choice - 1].booking_id);
    printf("\nCancelling Booking ID: %s...\n", cancelId);

    // Rewind & rewrite in-place
    rewind(bookingFile);
    FILE *mem = tmpfile(); // temporary in-memory stream
    while (fgets(line, sizeof(line), bookingFile)) {
        struct Booking b;
        if (sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%9[^|]|%f|%9[^\n]",
                   b.booking_id, b.customer_id, b.schedule_id, b.seat,
                   b.booking_date, b.booking_time, &b.totalAmount, b.status) == 8) {
            trimWhitespace(b.booking_id);
            if (strcmp(b.booking_id, cancelId) == 0) {
                fprintf(mem, "%s|%s|%s|%s|%s|%s|%.2f|Cancelled\n",
                        b.booking_id, b.customer_id, b.schedule_id, b.seat,
                        b.booking_date, b.booking_time, b.totalAmount);
            } else {
                fputs(line, mem);
            }
        } else {
            fputs(line, mem);
        }
    }

    // Write back from memory
    fclose(bookingFile);  

    FILE *writeBack = fopen("booking.txt", "w");  // Reopen for writing
    if (!writeBack) {
        perror("Could not open booking.txt for writing");
    } else {
        rewind(mem);
        while (fgets(line, sizeof(line), mem)) {
            fputs(line, writeBack);
        }
        printf("Booking %s successfully cancelled.\n", cancelId);
        printf("**Please check your notification for cancellation message.\n");
        fclose(writeBack);
    }
    fclose(mem);
    fclose(scheduleFile);

    increaseScheduleSeats(bookings[choice - 1].schedule_id, 1);

    // Append notification
    FILE *notiFile = fopen("noti.txt", "a");
    if (notiFile) {
        fprintf(notiFile, "%s|Ticket Cancelled. Booking ID: %s has been cancelled.\n", customer_id, cancelId);
        fclose(notiFile);
    }

    waitForEnter();
}

void displayCustomerProfile(const char *customer_id) {
    FILE *file = fopen("customer.txt", "r");
    if (!file) {
        printf("Unable to open customer.txt\n");
        return;
    }

    char line[1024];
    struct Customer c;
    int found = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, "|");
        if (token && strcmp(token, customer_id) == 0) {
            strcpy(c.customer_id, token);
            strcpy(c.cus_username, strtok(NULL, "|"));
            strcpy(c.cus_password, strtok(NULL, "|"));
            strcpy(c.cus_name, strtok(NULL, "|"));
            strcpy(c.cus_email, strtok(NULL, "|"));
            strcpy(c.cus_phone, strtok(NULL, "|"));

            for (int i = 0; i < 5; i++) strcpy(c.frequentRoutes[i], "-");
            for (int i = 0; i < 5; i++) {
                token = strtok(NULL, "|");
                if (token) strcpy(c.frequentRoutes[i], token);
            }

            for (int i = 0; i < 3; i++) strcpy(c.savedPaymentMethods[i], "-");
            for (int i = 0; i < 3; i++) {
                token = strtok(NULL, "|\n");
                if (token) strcpy(c.savedPaymentMethods[i], token);
            }

            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found) {
        printf("Customer not found.\n");
        return;
    }

    // Mask password with '*'
    char maskedPassword[51];
    int len = strlen(c.cus_password);
    for (int i = 0; i < len; i++) maskedPassword[i] = '*';
    maskedPassword[len] = '\0';

    convertUnderscoresToSpace(c.cus_name);

    printf("\n========== Your Profile ==========\n");
    printf("Username       : %s\n", c.cus_username);
    printf("Password       : %s\n", maskedPassword);
    printf("Full Name      : %s\n", c.cus_name);
    printf("Email          : %s\n", c.cus_email);
    printf("Phone          : %s\n", c.cus_phone);

    printf("\n--- Frequent Routes ---\n");
    FILE *routeFile = fopen("frequent_routes.txt", "r");
    if (routeFile) {
        char routeLine[256];
        int routeFound = 0;
        while (fgets(routeLine, sizeof(routeLine), routeFile)) {
            char *rid = strtok(routeLine, "|");
            char *from = strtok(NULL, "|");
            char *to = strtok(NULL, "|\n");

            if (rid && from && to && strcmp(rid, customer_id) == 0) {
                printf("- %s to %s\n", from, to);
                routeFound = 1;
            }
        }
        if (!routeFound) printf("No frequent routes saved.\n");
        fclose(routeFile);
    } else {
        printf("Unable to open frequent_routes.txt\n");
    }

    printf("\n--- Saved Payment Methods ---\n");
    FILE *payFile = fopen("saved_payments.txt", "r");
    if (payFile) {
        char payLine[256];
        int payFound = 0;
        while (fgets(payLine, sizeof(payLine), payFile)) {
            char *pid = strtok(payLine, "|");
            char *method = strtok(NULL, "|\n");

            if (pid && method && strcmp(pid, customer_id) == 0) {
                printf("- %s\n", method);
                payFound = 1;
            }
        }
        if (!payFound) printf("No saved payment methods.\n");
        fclose(payFile);
    } else {
        printf("Unable to open saved_payments.txt\n");
    }
    printf("==================================\n");
}

void updateProfile(char customer_id[])
{
    int choice;
    displayCustomerProfile(customer_id);
    
    do {
        printf("\n--- Update Profile ---\n");
        printf("1. Update Personal Information\n");
        printf("2. Manage Frequent Routes\n");
        printf("3. Manage Saved Payment Methods\n");
        printf("4. Exit\n");

        char input[10];
        printf("Enter your choice: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; 

        if (strlen(input) == 1 && isdigit(input[0])) {
            choice = input[0] - '0';
        } else {
            printf("Invalid input. Please enter a number between 1 and 4.\n");
            continue;
        }

        switch (choice) {
            case 1:
                updatePersonalInfo(customer_id);
                break;
            case 2:
                manageFrequentRoutes(customer_id);
                break;
            case 3:
                manageSavedPayments(customer_id);
                break;
            case 4:
                printf("Exiting update profile...\n");
                cusMenu(customer_id);
                break;
            default:
                printf("Invalid choice. Please select between 1 and 4.\n");
        }

    } while (choice != 4);
}

void updatePersonalInfo(char customer_id[])
{
    int choice;
    char input[10];

    do {
        printf("\n--- Update Personal Information ---\n");
        printf("1. Change Username\n");
        printf("2. Change Password\n");
        printf("3. Change Name\n");
        printf("4. Change Email\n");
        printf("5. Change Contact Number\n");
        printf("6. Exit\n");
        printf("Select number of field you want to update: ");

        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        if (strlen(input) == 1 && isdigit(input[0])) {
            choice = input[0] - '0';
        } else {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                changeUserUsn(customer_id); break;
            case 2:
                changeUserPass(customer_id); break;
            case 3:
                changeUserName(customer_id); break;
            case 4:
                changeUserEmail(customer_id); break;
            case 5:
                changeUserContactNum(customer_id); break;
            case 6:
                printf("Exiting update personal information...\n");
                return;
            default:
                printf("Invalid choice. Please select between 1 and 6.\n");
        }

    } while (choice != 6);
}

void changeUserUsn(char customer_id[]) {
    char newUsn[50];
    printf("Enter new username: ");
    fgets(newUsn, sizeof(newUsn), stdin);
    newUsn[strcspn(newUsn, "\n")] = 0;

    if (isDuplicateUsername(newUsn)) {
        printf("Error: The username '%s' is already taken. Please choose another one.\n", newUsn);
        return; 
    }

    changeFieldInCustomerFile(customer_id, 1, newUsn);
    printf("Username updated successfully.\n");
    sleep(2);
}

void changeUserPass(char customer_id[])
{
    char newPass[50];
    do {
        printf("Enter new password (must include upper, lower, digit, symbol): ");
        fgets(newPass, sizeof(newPass), stdin);
        newPass[strcspn(newPass, "\n")] = 0;

        if (!isValidPassword(newPass)) {
            printf("Invalid password format. Please try again.\n");
        } else {
            break;
        }
    } while (1);
    changeFieldInCustomerFile(customer_id, 2, newPass);
    printf("Password updated successfully.\n");
    sleep(2);
}

void changeUserName(char customer_id[]) {
    char newName[100];
    printf("Enter new name: ");
    fgets(newName, sizeof(newName), stdin);
    newName[strcspn(newName, "\n")] = 0;
    changeFieldInCustomerFile(customer_id, 3, newName);
    printf("Name updated successfully.\n");
    sleep(2);
}

void changeUserEmail(char customer_id[])
{
    char newEmail[100];
    do {
        printf("Enter new email (must include @ and end with .com): ");
        fgets(newEmail, sizeof(newEmail), stdin);
        newEmail[strcspn(newEmail, "\n")] = 0;

        if (!isValidEmail(newEmail)) {
            printf("Invalid email format. Please try again.\n");
        } else {
            break;
        }
    } while (1);
    changeFieldInCustomerFile(customer_id, 4, newEmail);
    printf("Email updated successfully.\n");
    sleep(2);
}

void changeUserContactNum(char customer_id[])
{
    char newPhone[20];
    do {
        printf("Enter new contact number (digits only, 10-15 characters): ");
        fgets(newPhone, sizeof(newPhone), stdin);
        newPhone[strcspn(newPhone, "\n")] = 0;

        if (!isValidPhone(newPhone)) {
            printf("Invalid phone number. Please try again.\n");
        } else {
            break;
        }
    } while (1);
    changeFieldInCustomerFile(customer_id, 5, newPhone);
    printf("Contact number updated successfully.\n");
    sleep(2);
}

void changeFieldInCustomerFile(char customer_id[], int fieldIndex, char newValue[]) {
    FILE *file = fopen("customer.txt", "r");
    FILE *temp = fopen("temp_customer.txt", "w");
    char line[300];
    struct Customer c;

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%99[^|]|%99[^|]|%19[^|\n]",
               c.customer_id, c.cus_username, c.cus_password,
               c.cus_name, c.cus_email, c.cus_phone);

        if (strcmp(c.customer_id, customer_id) == 0) {
            switch (fieldIndex) {
                case 1: strcpy(c.cus_username, newValue); break;
                case 2: strcpy(c.cus_password, newValue); break;
                case 3: strcpy(c.cus_name, newValue); break;
                case 4: strcpy(c.cus_email, newValue); break;
                case 5: strcpy(c.cus_phone, newValue); break;
            }
        }

        fprintf(temp, "%s|%s|%s|%s|%s|%s\n",
                c.customer_id, c.cus_username, c.cus_password,
                c.cus_name, c.cus_email, c.cus_phone);
    }

    fclose(file);
    fclose(temp);
    remove("customer.txt");
    rename("temp_customer.txt", "customer.txt");
}

void displayAvailableLocations() {
    FILE *fp = fopen("route.txt", "r");
    if (!fp) {
        perror("Error opening route.txt");
        return;
    }

    char line[200], routeID[10], from[50], to[50], duration[10];
    char uniqueDepartures[MAX_ROUTES][50];
    char uniqueArrivals[MAX_ROUTES][50];
    int depCount = 0, arrCount = 0;

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%s", routeID, from, to, duration);

        // Check and add unique departure
        int isUniqueDep = 1;
        for (int i = 0; i < depCount; i++) {
            if (strcmp(uniqueDepartures[i], from) == 0) {
                isUniqueDep = 0;
                break;
            }
        }
        if (isUniqueDep) {
            strcpy(uniqueDepartures[depCount++], from);
        }

        // Check and add unique arrival
        int isUniqueArr = 1;
        for (int i = 0; i < arrCount; i++) {
            if (strcmp(uniqueArrivals[i], to) == 0) {
                isUniqueArr = 0;
                break;
            }
        }
        if (isUniqueArr) {
            strcpy(uniqueArrivals[arrCount++], to);
        }
    }

    fclose(fp);

    // Display results
    printf("\n--- Available Departure Locations ---\n");
    for (int i = 0; i < depCount; i++) {
        convertUnderscoresToSpace(uniqueDepartures[i]);
        printf("%d. %s\n", i + 1, uniqueDepartures[i]);
    }

    printf("\n--- Available Arrival Locations ---\n");
    for (int i = 0; i < arrCount; i++) {
        convertUnderscoresToSpace(uniqueArrivals[i]);
        printf("%d. %s\n", i + 1, uniqueArrivals[i]);
    }
}

void manageFrequentRoutes(char customer_id[]) {
    int choice;
    printf("\n=== Manage Frequent Routes ===\n");
    printf("1. View Frequent Routes\n");
    printf("2. Add Frequent Route\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    clearInputBuffer();

    if (choice == 1) {
        char routes[5][100];
        int routeCount = 0;
        loadFrequentRoutes(customer_id, routes, &routeCount);

        if (routeCount == 0) {
            printf("You have no saved frequent routes.\n");
            sleep(2);
        } else {
            displaySavedRoutes(routes, routeCount);
            waitForEnter();
        }
    }
    else if (choice == 2) {
        char departure[50], arrival[50];
        char routes[5][100]; 
        int routeCount = 0;
    
        // Display available locations
        displayAvailableLocations();
    
        // Prompt for input
        printf("\nEnter departure (e.g. KL Sentral): ");
        fgets(departure, sizeof(departure), stdin);
        departure[strcspn(departure, "\n")] = '\0';
        trimWhitespace(departure); 

        convertSpacesToUnderscores(departure);

        for (int i = 0; departure[i]; i++) {
            departure[i] = tolower(departure[i]);
        }
    
        printf("Enter arrival (e.g. Ipoh): ");
        fgets(arrival, sizeof(arrival), stdin);
        arrival[strcspn(arrival, "\n")] = '\0';
        trimWhitespace(arrival);

        convertSpacesToUnderscores(arrival);

        for (int i = 0; arrival[i]; i++) {
            arrival[i] = tolower(arrival[i]);
        }
    
        int is_valid_departure = 0;
        int is_valid_arrival = 0;
    
        // Check if departure contains at least one alphabetic character
        for (int i = 0; departure[i] != '\0'; i++) {
            if (isalpha(departure[i])) { 
                is_valid_departure = 1;
                break;
            }
        }
    
        // Check if arrival contains at least one alphabetic character
        for (int i = 0; arrival[i] != '\0'; i++) {
            if (isalpha(arrival[i])) { 
                is_valid_arrival = 1;
                break;
            }
        }
    
        // Combine validation checks
        if (strlen(departure) == 0 || strlen(arrival) == 0) {
            printf("Departure and arrival cannot be empty.\n");
            waitForEnter(); 
            return; // Exit this case
        } else if (!is_valid_departure) {
            printf("Invalid departure location. Please enter a valid name.\n");
             waitForEnter();
            return; 
        } else if (!is_valid_arrival) {
             printf("Invalid arrival location. Please enter a valid name.\n");
             waitForEnter();
            return;
        }
    
        loadFrequentRoutes(customer_id, routes, &routeCount);
    
        int alreadySaved = 0;
        for (int i = 0; i < routeCount; i++) {
            char dep[50], arr[50]; 
            if (sscanf(routes[i], "%49[^ ] -> %49[^\n]", dep, arr) == 2) {
                trimWhitespace(dep); 
                trimWhitespace(arr);
                if (strcmp(dep, departure) == 0 && strcmp(arr, arrival) == 0) {
                    alreadySaved = 1;
                    break;
                }
            }
        }
    
        if (alreadySaved) {
            printf("This route is already saved in your frequent routes.\n");
            waitForEnter();
        } else if (routeCount >= 5) {
            printf("You have reached the maximum limit of 5 frequent routes.\n");
            waitForEnter();
        } else {
            addFrequentRoute(customer_id, departure, arrival);
            printf("Route [%s -> %s] added successfully!\n", departure, arrival);
            sleep(2); 
        }

        // Show updated list
        loadFrequentRoutes(customer_id, routes, &routeCount);
        displaySavedRoutes(routes, routeCount);
    }
    else {
        printf("Invalid choice.\n");
        manageFrequentRoutes(customer_id);  // Recurse only if needed
    }
}

void loadFrequentRoutes(char customer_id[], char routes[5][100], int *routeCount) {
    FILE *file = fopen("frequent_routes.txt", "r");
    if (!file) {
        printf("Could not open frequent_routes.txt\n");
        return;
    }

    char line[200];
    *routeCount = 0;

    while (fgets(line, sizeof(line), file) && *routeCount < 5) {
        char cid[10], from[50], to[50];
        sscanf(line, "%9[^|]|%49[^|]|%49[^\n]", cid, from, to);

        if (strcmp(cid, customer_id) == 0) {
            sprintf(routes[*routeCount], "%s->%s", from, to);
            (*routeCount)++;
        }
    }

    fclose(file);
}

void displaySavedRoutes(char routes[5][100], int count) {
    printf("\n=== Your Saved Frequent Routes ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, routes[i]);
    }
}

void addFrequentRoute(char customer_id[], char departure[], char arrival[]) {

    convertSpacesToUnderscores(departure);
    convertSpacesToUnderscores(arrival);

    int count;
    char routes[5][100];
    loadFrequentRoutes(customer_id, routes, &count);
    if (count >= 5) {
        printf("You have reached the maximum number of frequent routes.\n");
        return;
    }

    FILE *fp = fopen("frequent_routes.txt", "a");
    if (fp) {
        fprintf(fp, "%s|%s|%s\n", customer_id, departure, arrival);
        fclose(fp);
    } else {
        printf("Error saving frequent route.\n");
    }
}

void loadSavedPayments(char customer_id[], char methods[3][20], int *methodCount) {
    FILE *fp = fopen("saved_payments.txt", "r");
    char line[100], cid[10], method[20];
    *methodCount = 0;

    if (fp) {
        while (fgets(line, sizeof(line), fp)) {
            sscanf(line, "%9[^|]|%19[^\n]", cid, method);
            if (strcmp(cid, customer_id) == 0 && *methodCount < 3) {
                strcpy(methods[*methodCount], method);
                (*methodCount)++;
            }
        }
        fclose(fp);
    }
    return;
}


void displaySavedPayments(char methods[3][20], int count) {
    if (count <= 0) { 
        printf("\nYou have no saved payment method.\n");
        sleep(2);

        } else {
        printf("\nYour Saved Payment Methods:\n");
        for (int i = 0; i < count; i++) {
            printf("%d. %s\n", i + 1, methods[i]);
        }
    }
}

void manageSavedPayments(char customer_id[])
{
    int choice;
    char methods[3][20]; 
    int methodCount = 0;
    loadSavedPayments(customer_id, methods, &methodCount);

    printf("\n=== Manage Saved Payment Methods ===\n");
    printf("1. View Saved Payment Methods\n");
    printf("2. Add Payment Method\n");
    printf("3. Back\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    clearInputBuffer();

    if (choice == 1) {
        displaySavedPayments(methods, methodCount);
        waitForEnter(); 
    }
    else if (choice == 2) {
      
        loadSavedPayments(customer_id, methods, &methodCount); 


        if (methodCount >= 3) { 
            printf("You have reached the maximum limit of 3 saved payment methods.\n");
            waitForEnter();
        
            return; 
        }

        char paymentMethodInput[50]; 
        char trimmedMethod[50];      


        // Display available payment methods
        displayAvailablePaymentMethods();

        const char *valid_methods[] = {
            "Online banking", "Credit/Debit Card", "Touch n Go E-Wallet",
            "Grab Pay", "Boost", "PayNow", "Alipay", "ShopeePay"
        };
        const int num_valid_methods = sizeof(valid_methods) / sizeof(valid_methods[0]);

        printf("\nEnter the exact name of the payment method to add: "); 
        fgets(paymentMethodInput, sizeof(paymentMethodInput), stdin);
        paymentMethodInput[strcspn(paymentMethodInput, "\n")] = '\0';  

        strcpy(trimmedMethod, paymentMethodInput); 
        trimWhitespace(trimmedMethod);

        if (strlen(trimmedMethod) == 0) {
            printf("Payment method cannot be empty.\n");
            waitForEnter();
        
            return; 
        }

        int is_valid_method = 0;
        char validatedMethodName[50]; 

        for (int i = 0; i < num_valid_methods; i++) {

            if (strcasecmp(trimmedMethod, valid_methods[i]) == 0) {
           
                is_valid_method = 1;
                strcpy(validatedMethodName, valid_methods[i]); 
                break; 
            }
        }

        if (!is_valid_method) {
            printf("Invalid payment method. Please select from the list.\n");
            waitForEnter();
            return; 
        }

        int alreadySaved = 0;
        for(int i = 0; i < methodCount; i++) {
            if (strcasecmp(validatedMethodName, methods[i]) == 0) {
                alreadySaved = 1;
                break;
            }
        }

        if (alreadySaved) {
            printf("This payment method is already saved.\n");
            waitForEnter();
            return; 
        }

        addSavedPaymentMethod(customer_id, validatedMethodName);

        printf("Payment method '%s' added successfully!\n", validatedMethodName);
        sleep(2); 

    } 
    else if (choice == 3) {
        return;
    }
    else { // Invalid choice
        printf("Invalid choice.\n");
        waitForEnter(); 
    }
}

void displayAvailablePaymentMethods() {
    printf("\n--- Available Payment Methods ---");
    printf("\n1. Online banking");
    printf("\n2. Credit/Debit Card");
    printf("\n3. Touch n Go E-Wallet");
    printf("\n4. Grab Pay");
    printf("\n5. Boost");
    printf("\n6. PayNow");
    printf("\n7. Alipay");
    printf("\n8. ShopeePay");
}

void addSavedPaymentMethod(char customer_id[], char paymentMethod[]) {
    FILE *fp = fopen("saved_payments.txt", "a");
    if (fp) {
        fprintf(fp, "%s|%s\n", customer_id, paymentMethod);
        fclose(fp);
        printf("Payment method saved successfully!\n");
        sleep(2);
    } else {
        printf("Error saving payment method.\n");
    }
}

void processPayment(char customer_id[], float totalPrice, char booking_id[], int numSeats, char departure[], char arrival[], char travel_date[], char departure_time[], char payment_method[])
{
    char method[20];
    char savedMethods[3][20];
    int savedCount = 0;

    loadSavedPayments(customer_id, savedMethods, &savedCount);

    if (savedCount > 0) {
        printf("\n=== Your Saved Payment Methods ===\n");
        for (int i = 0; i < savedCount; i++) {
            printf("%d. %s\n", i + 1, savedMethods[i]);
        }
        int opt;
        while (1) {
            printf("Use saved method? (Enter number 1-%d or 0 to enter new): ", savedCount);
            if (scanf("%d", &opt) != 1) {
                printf("Invalid input. Please enter a number.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();

            if (opt == 0) {
                strcpy(method, selectPayment());
                break;
            } else if (opt > 0 && opt <= savedCount) {
                strcpy(method, savedMethods[opt - 1]);
                break;
            } else {
                printf("Invalid selection. Please choose between 1 and %d, or 0 to enter a new method.\n", savedCount);
            }
        }

    } else {
        strcpy(method, selectPayment());
    }

    strcpy(payment_method, method);

    printf("\nPayment of RM%.2f using %s successful!\n", totalPrice, method);

    // Check if it's a new method
    int alreadySaved = 0;
    for (int i = 0; i < savedCount; i++) {
        if (strcmp(savedMethods[i], method) == 0) {
            alreadySaved = 1;
            break;
        }
    }

    if (!alreadySaved && savedCount < 3) {
        promptToSavePaymentMethod(customer_id, method);
    }
    strcpy(payment_method, method); 

    // Update booking status
    updateBookingStatusToConfirmed(booking_id);

    // Sanitize strings
    trimNewline(departure);
    trimNewline(arrival);
    trimNewline(travel_date);
    trimNewline(departure_time);

    // Send Notification
    FILE *notiFile = fopen("noti.txt", "a");
    if (notiFile) {
        // Friendly booking confirmation
        fprintf(notiFile, "%s|Your ticket has been booked! %d seat(s) from %s to %s on %s at %s. Safe travels!\n",
            customer_id, numSeats, departure, arrival, travel_date, departure_time);

        // Friendly e-invoice message
        fprintf(notiFile, "%s|Payment received: RM%.2f via %s. Thank you for booking with us!\n",
            customer_id, totalPrice, payment_method);

        fclose(notiFile);
    } else {
        printf("Unable to send booking notification.\n");
    }

    printf("Booking successfully confirmed!\n");
    printf("**Please check your notification.\n");
    printf("**Ticket details can view in My Ticket.\n");
    printf("Thank you for using our service!\n");
    sleep(3);
    cusMenu(customer_id);
}

char* selectPayment() {
    static char method[30]; // static so it persists after return
    int choice;

    while (1) {
        printf("\n===== Select Payment Method =====\n");
        printf("1. Online banking");
        printf("\n2. Credit/Debit Card");
        printf("\n3. Touch n Go E-Wallet");
        printf("\n4. Grab Pay");
        printf("\n5. Boost");
        printf("\n6. PayNow");
        printf("\n7. Alipay");
        printf("\n8. ShopeePay");
        printf("\n9. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer(); // flush newline or leftover chars

        switch (choice) {
            case 1: strcpy(method, "Online banking"); return method;
            case 2: strcpy(method, "Credit/Debit Card"); return method;
            case 3: strcpy(method, "Touch n Go E-Wallet"); return method;
            case 4: strcpy(method, "Grab Pay"); return method;
            case 5: strcpy(method, "Boost"); return method;
            case 6: strcpy(method, "PayNow"); return method;
            case 7: strcpy(method, "Alipay"); return method;
            case 8: strcpy(method, "ShopeePay"); return method;
            case 9:
                printf("Payment cancelled by user.\n");
                strcpy(method, "Payment Cancelled");
                return method;
            default:
                printf("Invalid choice. Please enter a number between 1 and 9.\n");
                break;
        }
    }
}

void reduceScheduleSeats(char schedule_id[], int numSeats) {
    FILE *file = fopen("schedule.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[512];

    if (!file || !temp) {
        printf("Error opening schedule file.\n");
        return;
    }

    int found = 0;
    while (fgets(line, sizeof(line), file)) {
        struct Schedule currentSchedule;

        int parsed = sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f",
            currentSchedule.schedule_id, 
            currentSchedule.bus_id,
            currentSchedule.route_id, 
            currentSchedule.date,     
            currentSchedule.departure_time,
            currentSchedule.arrival_time,
            currentSchedule.available_seat,
            currentSchedule.price);

        if (parsed != 8) {
            fprintf(temp, "%s", line);
            continue;
        }

        trimWhitespace(currentSchedule.schedule_id);
        trimWhitespace(currentSchedule.bus_id);
        trimWhitespace(currentSchedule.route_id);
        trimWhitespace(currentSchedule.date);  
        trimWhitespace(currentSchedule.departure_time);
        trimWhitespace(currentSchedule.arrival_time);

        char trimmed_input_sid[20];
        strncpy(trimmed_input_sid, schedule_id, sizeof(trimmed_input_sid)-1);
        trimmed_input_sid[sizeof(trimmed_input_sid)-1] = '\0';
        trimWhitespace(trimmed_input_sid);

        if (strcmp(currentSchedule.schedule_id, trimmed_input_sid) == 0) {
            currentSchedule.available_seat -= numSeats;
            if (currentSchedule.available_seat < 0) currentSchedule.available_seat = 0;
            found = 1; // Mark that we modified the target schedule
        }

        fprintf(temp, "%s|%s|%s|%s|%s|%s|%d|%.2f\n",
                currentSchedule.schedule_id,
                currentSchedule.bus_id,
                currentSchedule.route_id,  
                currentSchedule.date,
                currentSchedule.departure_time,
                currentSchedule.arrival_time,
                currentSchedule.available_seat,
                currentSchedule.price);
    }

    fclose(file);
    fclose(temp);

    if (found) {
        if (remove("schedule.txt") != 0) {
            remove("temp.txt");
        }else if (rename("temp.txt", "schedule.txt") != 0) {
        }else{
            return;
        }
    remove("temp.txt");
    }
}

void updateBookingStatusToConfirmed(char booking_id[]) {
    FILE *file = fopen("booking.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[512];

    if (!file || !temp) {
        printf("Error opening booking file.\n");
        return;
    }

    char currentDate[15], currentTime[10];
    getCurrentDateTime(currentDate, currentTime);  // Get updated time

    int found = 0;
    while (fgets(line, sizeof(line), file)) {
        char b_booking_id[20], b_customer_id[20], b_schedule_id[20];
        char b_seat[10], b_booking_date[20], b_booking_time[15];
        float b_totalAmount;
        char b_status[20];

        int parsed = sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%3[^|]|%14[^|]|%9[^|]|%f|%9[^\n]",
               b_booking_id, b_customer_id, b_schedule_id, b_seat,
               b_booking_date, b_booking_time, &b_totalAmount, b_status);
               if(parsed != 8){
                fprintf(temp, "%s", line);
                continue;
               }

               trimWhitespace(b_booking_id);
                trimWhitespace(b_status);

        if (strcmp(b_booking_id, booking_id) == 0) {
            strcpy(b_status, "Confirmed");
            strcpy(b_booking_time, currentTime);
            strcpy(b_booking_date, currentDate); 
            found = 1;
        }

        fprintf(temp, "%s|%s|%s|%s|%s|%s|%.2f|%s\n",
            b_booking_id, b_customer_id, b_schedule_id, b_seat,
            b_booking_date, b_booking_time, b_totalAmount, b_status);
    }

    fclose(file);
    fclose(temp);

    remove("booking.txt");
    rename("temp.txt", "booking.txt");
}

void increaseScheduleSeats(char schedule_id[], int numSeats) {
    FILE *file = fopen("schedule.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    char line[512];

    if (!file || !temp) {
        printf("Error opening schedule file.\n");
        return;
    }

    int found = 0;
    while (fgets(line, sizeof(line), file)) {
        struct Schedule currentSchedule;

        int parsed = sscanf(line, "%9[^|]|%9[^|]|%9[^|]|%14[^|]|%9[^|]|%9[^|]|%d|%f",
            currentSchedule.schedule_id, 
            currentSchedule.bus_id,
            currentSchedule.route_id, 
            currentSchedule.date,     
            currentSchedule.departure_time,
            currentSchedule.arrival_time,
            &currentSchedule.available_seat,
            &currentSchedule.price);

        if (parsed != 8) {
            fprintf(temp, "%s", line);
            continue;
        }

        trimWhitespace(currentSchedule.schedule_id);
        trimWhitespace(currentSchedule.bus_id);
        trimWhitespace(currentSchedule.route_id);
        trimWhitespace(currentSchedule.date);  
        trimWhitespace(currentSchedule.departure_time);
        trimWhitespace(currentSchedule.arrival_time);

        char trimmed_input_sid[20];
        strncpy(trimmed_input_sid, schedule_id, sizeof(trimmed_input_sid)-1);
        trimmed_input_sid[sizeof(trimmed_input_sid)-1] = '\0';
        trimWhitespace(trimmed_input_sid);

        if (strcmp(currentSchedule.schedule_id, trimmed_input_sid) == 0) {
            currentSchedule.available_seat += numSeats;
            if (currentSchedule.available_seat < 0) {
                currentSchedule.available_seat = 0;  
            }
            found = 1;
        }

        fprintf(temp, "%s|%s|%s|%s|%s|%s|%d|%.2f\n",
                currentSchedule.schedule_id,
                currentSchedule.bus_id,
                currentSchedule.route_id,  
                currentSchedule.date,
                currentSchedule.departure_time,
                currentSchedule.arrival_time,
                currentSchedule.available_seat,
                currentSchedule.price);
    }

    fclose(file);
    fclose(temp);

    if (found) {
        if (remove("schedule.txt") != 0) {
            perror("Error removing original schedule.txt");
            remove("temp.txt");
        } else if (rename("temp.txt", "schedule.txt") != 0) {
            perror("Error renaming temp.txt to schedule.txt");
        }
    } else {
        printf("No matching schedule found for ID %s.\n", schedule_id);
        remove("temp.txt");
    }
}

void viewNotifications(char customer_id[]) {
    FILE *file = fopen("noti.txt", "r");
    if (!file) {
        printf("No notifications available.\n");
        return;
    }

    char line[256];
    int found = 0;
    char notifications[100][200];  // Array to store notifications
    int notificationCount = 0;
    char printedNotifications[100][200];  // Temporary array to track printed notifications
    int printedCount = 0;

    // Read all notifications and store them in an array
    while (fgets(line, sizeof(line), file)) {
        char id[20], message[200];
        sscanf(line, "%9[^|]|%199[^\n]", id, message);

        if (strcmp(id, customer_id) == 0) {
            // Check if the notification is a duplicate
            int isDuplicate = 0;
            for (int i = 0; i < printedCount; i++) {
                if (strcmp(printedNotifications[i], message) == 0) {
                    isDuplicate = 1;
                    break;
                }
            }

            if (!isDuplicate) {
                // Store the notification and mark it as printed
                strcpy(notifications[notificationCount], message);
                notificationCount++;
                strcpy(printedNotifications[printedCount], message);  // Add to printed list
                printedCount++;
                found = 1;
            }
        }
    }

    fclose(file);

    if (found) {
        printf("\n--- Notifications & Alerts ---\n");
        // Print notifications in reverse order (latest at the top)
        for (int i = notificationCount - 1; i >= 0; i--) {
            printf("%s\n", notifications[i]);
        }
    } else {
        printf("You have no new notifications.\n");
        sleep(2);
    }

    cusMenu(customer_id);
    waitForEnter();
}


void getCurrentDateTime(char *currentDate, char *currentTime) {
    time_t now;
    struct tm *tm_info;

    time(&now);
    tm_info = localtime(&now);

    if(tm_info == NULL)
    {
        printf("Local time failed");
        if (currentDate) strcpy(currentDate, "ERR_DATE");
        if (currentTime) strcpy(currentTime, "ERR_TIME");
        return;
    }
    strftime(currentDate, 15, "%d/%m/%Y", tm_info);
    strftime(currentTime, 10, "%H:%M", tm_info);
}

void generateBookingID(char *booking_id) {
    FILE *file = fopen("booking.txt", "r");
    int maxID = 0;
    char line[300];

    if (file) {
        while (fgets(line, sizeof(line), file)) {
            char temp_id[10];
            sscanf(line, "%9[^|]|", temp_id);  // extract booking ID
            if (strncmp(temp_id, "BK", 2) == 0) {
                int num;
                sscanf(temp_id + 2, "%d", &num); // skip 'BK'
                if (num > maxID) maxID = num;
            }
        }
        fclose(file);
    }

    sprintf(booking_id, "BK%04d", maxID + 1);
}

int compareDateToToday(const char *dateStr) {
    struct tm input_date_tm = {0}; 
    time_t now_t;
    struct tm today_tm;           

    int day = 0, month = 0, year = 0;
    int items_parsed;

    if (dateStr == NULL) {
        return -2;
    }

    items_parsed = sscanf(dateStr, "%d/%d/%d", &day, &month, &year);


    if (items_parsed != 3) {
        return -2; 
    }

    if (year < 1900 || year > 2999 ||
        month < 1 || month > 12 ||
        day < 1 || day > 31) { 
         return -2; 
    }

    input_date_tm.tm_mday = day;
    input_date_tm.tm_mon = month - 1;
    input_date_tm.tm_year = year - 1900;
    input_date_tm.tm_isdst = -1; 

    time_t input_t = mktime(&input_date_tm);
    if (input_t == (time_t)-1) {
         
         return -2; 
    }

    now_t = time(NULL);
    if (now_t == (time_t)-1) {
        perror("Error getting current time");
        return -2;
    }
    struct tm *temp_tm = localtime(&now_t);
     if (temp_tm == NULL) {
         perror("Error converting time with localtime");
         return -2;
    }
    today_tm = *temp_tm; // Copy local time struct

    today_tm.tm_hour = 0;
    today_tm.tm_min = 0;
    today_tm.tm_sec = 0;
    today_tm.tm_isdst = -1; // Also normalize DST for today's mktime call

    time_t today_normalized_t = mktime(&today_tm);
    if (today_normalized_t == (time_t)-1) {
        perror("Error normalizing today's date with mktime");
        return -2;
    }

    // --- Compare the time_t values ---
    if (input_t > today_normalized_t) {
        return 1;  // Input date is strictly in the future
    } else if (input_t < today_normalized_t) {
        return -1; // Input date is strictly in the past
    } else {
        return 0;  // Input date is today
    }
}

void trimWhitespace(char *str) {
    if (str == NULL) return;

    char *start = str;
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*start)) {
        start++;
    }

    // If string is all spaces, handle that
    if (*start == '\0') {
        *str = '\0'; // String is empty
        return;
    }

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }

    // Write new null terminator
    *(end + 1) = '\0';

    // Shift string to the left if leading spaces were trimmed
    if (str != start) {
        memmove(str, start, (end - start) + 2); // +1 for char, +1 for null
    }
}

void getCustomerDetails(char customer_id[], char customer_name_output[]) {
    FILE *file;
    char line[256];
    int found = 0;  

    strcpy(customer_name_output, "Unknown Customer");

    trimWhitespace(customer_id);

    file = fopen("customer.txt", "r");
    if (file == NULL) {
        perror("Error opening customer.txt in getCustomerDetails");
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char file_cus_id[20];    
        char file_username[50];
        char file_password[50];
        char file_name[50];
        char file_email[50];
        char file_phone[20];

        int items_parsed = sscanf(line, "%9[^|]|%49[^|]|%49[^|]|%99[^|]|%99[^|]|%19[^\n]",
                                  file_cus_id,
                                  file_username,
                                  file_password,
                                  file_name,
                                  file_email,
                                  file_phone);

        if (items_parsed == 6) { 
            trimWhitespace(file_cus_id);
            trimWhitespace(file_name);

            
            if (strcmp(file_cus_id, customer_id) == 0) {
               
                strcpy(customer_name_output, file_name);
                found = 1; 
                break;  
            }
        } else {
            
           
        }
    }

    fclose(file);

    if (!found) {
        printf("Warning: Customer ID '%s' not found in customer.txt.\n", customer_id);
        
    }
}

int getBusPlateNumber(const char bus_id_to_find[], char plate_output[], size_t output_size) {
    FILE *busFile;
    char line[100]; 
    int found = 0;


    if (output_size > 0) {
        plate_output[0] = '\0';
    } else {
        return 0; 
    }

    busFile = fopen("bus.txt", "r");
    if (busFile == NULL) {
        perror("Error opening bus.txt in getBusPlateNumber");
        return 0; 
    }

    while (fgets(line, sizeof(line), busFile)) {
        char file_bus_id[20];   
        char file_plate[20];    
        int capacity;           
        char status[30];         


        int parsed = sscanf(line, "%9[^|]|%9[^|]|%d|%29[^\n]",
                           file_bus_id, file_plate, &capacity, status);

        if (parsed == 4) { 
            trimWhitespace(file_bus_id);
            trimWhitespace(file_plate);

            if (strcmp(file_bus_id, bus_id_to_find) == 0) {
                strncpy(plate_output, file_plate, output_size - 1);
                plate_output[output_size - 1] = '\0';
                found = 1;
                break;
            }
        }
    }

    fclose(busFile);

    if (!found) {
        printf("Warning: Bus ID '%s' not found in bus.txt.\n", bus_id_to_find);
    }

    return found;
}

int isValidDateFormat(const char *date) {
    // Check format: DD/MM/YYYY
    if (strlen(date) != 10 || date[2] != '/' || date[5] != '/') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(date[i])) return 0;
    }

    int day = atoi(&date[0]);
    int month = atoi(&date[3]);
    int year = atoi(&date[6]);

    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;

    int maxDay = 31;
    if (month == 2) {
        // Leap year check
        int leap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        maxDay = leap ? 29 : 28;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        maxDay = 30;
    }

    if (day < 1 || day > maxDay) return 0;

    return 1;
}
