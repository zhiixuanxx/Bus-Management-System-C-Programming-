#ifndef DATABASE_H
#define DATABASE_H

struct Bus{
    char bus_id[10];
    char bus_plate[10];
    int bus_capacity;
    char bus_status[30];
};

struct Schedule{
    char schedule_id[10];
    char bus_id[10];
    char route_id[10];
    char date[15];
    char departure_time[10];
    char arrival_time[10];
    int available_seat;
    float price;
};

struct Route{
    char route_id[10];
    char departure[50];
    char arrival[50];
    char routeTime[10];
};

struct Booking
{
    char booking_id[10];
    char customer_id[10];
    char schedule_id[10];
    char seat[4];
    char booking_date[15];
    char booking_time[10];
    float totalAmount;
    char status[10];
};

struct Customer{
    char customer_id[10];
    char cus_username[50];
    char cus_password[50];
    char cus_name[100];
    char cus_email[100];
    char cus_phone[20];
    char frequentRoutes[5][100];
    char savedPaymentMethods[3][20];
};

#endif
