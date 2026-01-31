#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "database.h"
#define MAX_ROUTES 50
#define MAX_SCHEDULES 100
#define MAX_SEATS 40

int chooseRole();
void customer(char customer_id[]);
void cusLogin(char customer_id[]);
void cusSignUp(char customer_id[]);
void cusMenu(char customer_id[]);
int isDuplicateUsername(const char *username);

int isValidPassword(const char* password);
int isValidEmail(const char* email);
int isValidPhone(const char* phone);

void searchNBook(char customer_id[]);
void selectRoute(char selectedSource[], char selectedDestination[], struct Route routes[], int numRoutes, char customer_id[]);
int selectSchedule(struct Schedule schedules[], int numSchedules, struct Route routes[], int numRoutes, char selectedSource[], char selectedDestination[], char travelDate[], char customer_id[]);
float bookSeats(char customer_id[], struct Schedule *selectedSchedule, struct Booking bookings[], int *bookingCount);
void displaySeats(char schedule_id[], struct Booking currentBookings[], int currentBookingCount);
void generateBookingID(char *booking_id);
float handleReturnTrip(
    char customer_id[],
    struct Schedule schedules[],
    int numSchedules,
    struct Route routes[],
    int numRoutes,
    char source[],
    char destination[],
    struct Booking bookings[],
    int *bookingCount,
    int *returnIndexPtr,
    char returnDateStr[], 
    char returnSeatsStr[] 
);

void confirmAndPay(char customer_id[], char customer_name[], char departure[], char arrival[], 
    char travel_date[], char dep_time[], char arr_time[], char bus_plate[], 
    char selectedSeats[], float departurePrice, float returnPrice, 
    int numSeats, int isRoundTrip, char return_date[], char return_dep_time[], 
    char return_arr_time[], char return_bus_plate[], char returnSeats[], 
    char schedule_id_departure[], char schedule_id_return[]);

void processPayment(char customer_id[], float totalPrice, char booking_id[], int numSeats, char departure[], char arrival[], char travel_date[], char departure_time[], char payment_method[]);
char* selectPayment();
void updateBookingStatusToConfirmed(char booking_id[]);
void reduceScheduleSeats(char schedule_id[], int numSeats);
void increaseScheduleSeats(char schedule_id[], int numSeats);

void myTicket(char customer_id[]);
void updateProfile(char customer_id[]);
void updatePersonalInfo(char customer_id[]);
void changeUserUsn(char customer_id[]);
void changeUserPass(char customer_id[]);
void changeUserName(char customer_id[]);
void changeUserEmail(char customer_id[]);
void changeUserContactNum(char customer_id[]);

void changeFieldInCustomerFile(char customer_id[], int fieldIndex, char newValue[]);
void displayCustomerProfile(const char *customer_id);

void displayAvailableLocations();
void displayAvailablePaymentMethods();
void manageFrequentRoutes(char customer_id[]);
void manageSavedPayments(char customer_id[]);
void loadFrequentRoutes(char customer_id[], char routes[5][100], int *routeCount);
void loadSavedPayments(char customer_id[], char methods[3][20], int *methodCount);
void displaySavedRoutes(char routes[5][100], int count);
void displaySavedPayments(char methods[3][20], int count);
void addFrequentRoute(char customer_id[], char departure[], char arrival[]);
void addSavedPaymentMethod(char customer_id[], char paymentMethod[]);
void promptToSaveFrequentRoute(char customer_id[], char departure[], char arrival[]);
void promptToSavePaymentMethod(char customer_id[], char payment_method[]);

void viewPastTickets(char customer_id[]);
void displayUpcomingTickets(char customer_id[]);
void cancelTicket(char customer_id[]);

void viewNotifications(char customer_id[]);
void viewNotifications(char customer_id[]);

void clearInputBuffer();
void getCurrentDateTime(char *date, char *time);
int compareDateToToday(const char *dateStr);
void waitForEnter();
char* trimNewline(char* str);
int loadBusByID(char busID[], struct Bus *bus);
void convertSpacesToUnderscores(char *str);
void convertUnderscoresToSpace(char *str);
int isSeatAvailable(char *schedule_id, char *seat, struct Booking bookings[], int bookingCount);
void trimWhitespace(char *str);
int getBusPlateNumber(const char bus_id_to_find[], char plate_output[], size_t output_size);
void getCustomerDetails(char customer_id_input[], char customer_name_output[]);
int isValidDateFormat(const char *date);
#endif