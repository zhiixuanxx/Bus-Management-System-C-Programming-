#ifndef ADMIN_H
#define ADMIN_H

int chooseRole();
void adminLogin();
void enterAdminPassword(char *enteredAdminUsn);
void changeAdminPassword(char *enteredAdminUsn);
int isValidPassword(const char *password);
void adminMenu();

void busManagement();
void registerBus();
void updateBusDetails();
int isValidBusPlate(char *plate);
void showAvailableBuses(const char *date);
void generateBusID(char *bus_id);

void routeManagement();
void addRoute();
void updateRoute();
void deleteRoute();
void showAvailableRoute();
void updateBusStatus(const char *bus_id, const char *new_status);

int busScheduleManagement();
void addSchedule();
void viewSchedule();
void updateSchedule();
void deleteSchedule();

void viewBookings();

void generateReport();
void bookingReport();
void cancellationReport();
void financialSummaryReport();
void detailedFinancialTransactionsReport();
void popularRouteAnalysisReport();

void clearInputBuffer();
void clearInputBuffer();
void waitForEnter();
void generateBusID(char *);
void generateCustomerID(char *);
void generateBookingID(char *);
void generateRouteID(char *);
void generateScheduleID(char *);

void adminSendNotification();
void convertSpacesToUnderscores(char *str);
void convertUnderscoresToSpace(char* str);
char* trimNewline(char *str);
void trimWhitespace(char *str);
char* convertMonthToNumber(char* month);

#endif
