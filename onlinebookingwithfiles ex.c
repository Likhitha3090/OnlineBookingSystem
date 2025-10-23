#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>

#define MAX_LENGTH 9
#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_SERVICES 3
#define MAX_CUSTOMERS 100
#define MAX_MOVIE_TICKETS 100

typedef struct {
    int roomNumber;
    char customerName[50];
    int isBooked;
} Room;

typedef struct {
    char username[30];
    char password[MAX_LENGTH + 1];
} Customer;

typedef struct {
    char itemName[30];
    int price;
} FoodItem;

typedef struct {
    char serviceName[30];
    int price;
} TravelService;

typedef struct {
    char movieName[50];
    char showTime[10];
    int seatNumber;
    int price;
} MovieTicket;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
MovieTicket movieTickets[MAX_MOVIE_TICKETS];

int movieTicketCount = 0;
int customerCount = 0;

FoodItem menu[MAX_ITEMS] = {
    {"Pasta", 12}, {"Pizza", 15}, {"Burger", 10}, {"Salad", 8}, {"Coffee", 5}
};

TravelService services[MAX_SERVICES] = {
    {"Airport Pickup", 50}, {"City Tour", 100}, {"Luxury Car Rental", 200}
};

// File paths
const char *CUSTOMER_FILE = "customers.dat";
const char *ROOM_FILE = "rooms.dat";
const char *TICKET_FILE = "tickets.dat";

// Function prototypes
void getMaskedInput(char *password, int length);
void initializeRooms();
void displayRooms();
void bookRoom();
void cancelBooking();
void orderFood();
void bookTravelService();
void customerRegistration();
int customerLogin();
void generateBill(int total);
void bookMovieTicket();
void viewPreviousBookings();

void loadCustomers();
void saveCustomers();
void loadRooms();
void saveRooms();
void loadTickets();
void saveTickets();

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void printCurrentTime() {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    printf("Current Time: %02d-%02d-%04d %02d:%02d:%02d\n",
           tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900,
           tm.tm_hour, tm.tm_min, tm.tm_sec);
}

int main() {
    int choice, loggedIn = 0;

    // Load saved data
    loadCustomers();
    loadRooms();
    loadTickets();

    while (1) {
        printf("\n===== Welcome to LuxeStay Hotel =====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            customerRegistration();
            saveCustomers();
            loggedIn = customerLogin();
        } else if (choice == 2) {
            loggedIn = customerLogin();
        } else if (choice == 3) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Try again.\n");
            continue;
        }

        if (!loggedIn) {
            printf("Login failed! Returning to main menu...\n");
            continue;
        }

        while (loggedIn) {
            printCurrentTime();
            printf("\n===== Customer Dashboard =====\n");
            printf("1. View Available Rooms\n");
            printf("2. Book a Room\n");
            printf("3. Cancel Booking\n");
            printf("4. Order Food\n");
            printf("5. Book Travel Service\n");
            printf("6. Book Movie Tickets\n");
            printf("7. View Previous Bookings\n");
            printf("8. Logout\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);
            getchar();

            switch (choice) {
                case 1: displayRooms(); break;
                case 2: bookRoom(); saveRooms(); break;
                case 3: cancelBooking(); saveRooms(); break;
                case 4: orderFood(); break;
                case 5: bookTravelService(); break;
                case 6: bookMovieTicket(); saveTickets(); break;
                case 7: viewPreviousBookings(); break;
                case 8:
                    printf("Logging out...\n");
                    loggedIn = 0;
                    break;
                default:
                    printf("Invalid option. Try again.\n");
            }
        }
    }

    // Save data before exit just in case
    saveCustomers();
    saveRooms();
    saveTickets();

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        strcpy(rooms[i].customerName, "None");
        rooms[i].isBooked = 0;
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room No\tStatus\t\tCustomer\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t%s\t\t%s\n", rooms[i].roomNumber,
               rooms[i].isBooked ? "Booked" : "Available",
               rooms[i].isBooked ? rooms[i].customerName : "-");
    }
}

void getMaskedInput(char *password, int length) {
    char ch;
    int i = 0;
    printf("Enter your PIN/Password (max %d characters): ", MAX_LENGTH);
    while (i < length) {
        ch = getch();
        if (ch == 13 || ch == '\n') {
            break;
        }
        if (ch == 127 || ch == 8) {
            if (i > 0) {
                printf("\b \b");
                i--;
            }
        } else if ((ch >= 32 && ch <= 126) && i < length) {
            password[i] = ch;
            printf("*");
            i++;
        }
    }
    password[i] = '\0';
    printf("\n");
}

void bookRoom() {
    int roomNum;
    char name[50];

    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNum);
    getchar();

    if (roomNum < 1 || roomNum > MAX_ROOMS || rooms[roomNum - 1].isBooked) {
        printf("Invalid or already booked room!\n");
        return;
    }

    printf("Enter your name: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';

    strcpy(rooms[roomNum - 1].customerName, name);
    rooms[roomNum - 1].isBooked = 1;

    printf("Room %d successfully booked for %s!\n", roomNum, name);
}

void cancelBooking() {
    int roomNum;
    printf("Enter room number to cancel booking (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNum);
    getchar();

    if (roomNum < 1 || roomNum > MAX_ROOMS || !rooms[roomNum - 1].isBooked) {
        printf("Invalid room number or no booking found!\n");
        return;
    }

    rooms[roomNum - 1].isBooked = 0;
    strcpy(rooms[roomNum - 1].customerName, "None");

    printf("Booking for Room %d has been canceled successfully!\n", roomNum);
}

void orderFood() {
    int choice, quantity, total = 0;

    printf("\n===== Food Menu =====\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s - $%d\n", i + 1, menu[i].itemName, menu[i].price);
    }
    printf("Enter the number of the item to order (0 to finish): ");

    while (1) {
        scanf("%d", &choice);
        if (choice == 0)
            break;
        if (choice < 1 || choice > MAX_ITEMS) {
            printf("Invalid choice, try again: ");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);
        total += menu[choice - 1].price * quantity;
        printf("Item added! Order more? (Enter item number or 0 to finish): ");
    }

    if (total > 0) {
        printf("Food Order Successful! Total: $%d\n", total);
        generateBill(total);
    } else {
        printf("No items ordered.\n");
    }
}

void bookTravelService() {
    int choice, total = 0;

    printf("\n===== Travel Services =====\n");
    for (int i = 0; i < MAX_SERVICES; i++) {
        printf("%d. %s - $%d\n", i + 1, services[i].serviceName, services[i].price);
    }
    printf("Enter the number of the service to book (0 to finish): ");

    while (1) {
        scanf("%d", &choice);
        if (choice == 0)
            break;
        if (choice < 1 || choice > MAX_SERVICES) {
            printf("Invalid choice, try again: ");
            continue;
        }

        total += services[choice - 1].price;
        printf("%s booked! Book another? (Enter number or 0 to finish): ", services[choice - 1].serviceName);
    }

    if (total > 0) {
        printf("Travel Service Booking Successful! Total: $%d\n", total);
        generateBill(total);
    } else {
        printf("No services booked.\n");
    }
}

void generateBill(int total) {
    printf("\n===== LuxeStay Billing =====\n");
    printf("Total Amount Due: $%d\n", total);
    printf("Thank you for your stay!\n");
}

void customerRegistration() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("Customer limit reached!\n");
        return;
    }

    printf("Enter username: ");
    fgets(customers[customerCount].username, sizeof(customers[customerCount].username), stdin);
    customers[customerCount].username[strcspn(customers[customerCount].username, "\n")] = '\0';

    getMaskedInput(customers[customerCount].password, MAX_LENGTH);

    printf("Registration successful!\n");
    customerCount++;
}

int customerLogin() {
    char username[30], password[MAX_LENGTH + 1];

    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    getMaskedInput(password, MAX_LENGTH);

    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].username, username) == 0 &&
            strcmp(customers[i].password, password) == 0) {
            printf("Login successful!\n");
            return 1;
        }
    }

    printf("Login failed! Incorrect username or password.\n");
    return 0;
}

void bookMovieTicket() {
    if (movieTicketCount >= MAX_MOVIE_TICKETS) {
        printf("No more movie tickets can be booked!\n");
        return;
    }

    MovieTicket newTicket;

    printf("Enter movie name: ");
    fgets(newTicket.movieName, 50, stdin);
    newTicket.movieName[strcspn(newTicket.movieName, "\n")] = '\0';

    printf("Show timings:\n");
    printf("6:15AM to 9:15AM\n9:30AM to 12:45PM\n1:00PM to 3:15PM\n3:30PM to 6:45PM\n7:00PM to 10:15PM\n");
    printf("Enter the show time: ");
    fgets(newTicket.showTime, 10, stdin);
    newTicket.showTime[strcspn(newTicket.showTime, "\n")] = '\0';

    printf("Enter seat number: ");
    scanf("%d", &newTicket.seatNumber);
while (scanf("%d", &newTicket.seatNumber) != 1){
    while (getchar() != '\n');  // clear the buffer after invalid input
}
while (getchar() != '\n');  // clear leftover newline after valid getMaskedInput
    getchar();

    newTicket.price = 12;

    movieTickets[movieTicketCount++] = newTicket;
    printf("Movie ticket booked successfully!\n");
}

void viewPreviousBookings() {
    int found = 0;
    printf("\n===== Previous Room Bookings =====\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked) {
            printf("Room %d booked by %s\n", rooms[i].roomNumber, rooms[i].customerName);
            found = 1;
        }
    }
    if (!found)
        printf("No room bookings found.\n");

    found = 0;
    printf("\n===== Movie Tickets Booked =====\n");
    for (int i = 0; i < movieTicketCount; i++) {
        printf("Movie: %s | Show: %s | Seat: %d | Price: $%d\n",
               movieTickets[i].movieName, movieTickets[i].showTime,
               movieTickets[i].seatNumber, movieTickets[i].price);
        found = 1;
    }
    if (!found)
        printf("No movie tickets booked yet.\n");
}

// ========== FILE HANDLING FUNCTIONS ==========

void loadCustomers() {
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    if (fp == NULL) {
        customerCount = 0; // no file found, start fresh
        return;
    }
    fread(&customerCount, sizeof(int), 1, fp);
    fread(customers, sizeof(Customer), customerCount, fp);
    fclose(fp);
}

void saveCustomers() {
    FILE *fp = fopen(CUSTOMER_FILE, "wb");
    if (fp == NULL) {
        printf("Error saving customers!\n");
        return;
    }
    fwrite(&customerCount, sizeof(int), 1, fp);
    fwrite(customers, sizeof(Customer), customerCount, fp);
    fclose(fp);
}

void loadRooms() {
    FILE *fp = fopen(ROOM_FILE, "rb");
    if (fp == NULL) {
        initializeRooms(); // no file found, initialize empty rooms
        return;
    }
    fread(rooms, sizeof(Room), MAX_ROOMS, fp);
    fclose(fp);
}

void saveRooms() {
    FILE *fp = fopen(ROOM_FILE, "wb");
    if (fp == NULL) {
        printf("Error saving rooms!\n");
        return;
    }
    fwrite(rooms, sizeof(Room), MAX_ROOMS, fp);
    fclose(fp);
}

void loadTickets() {
    FILE *fp = fopen(TICKET_FILE, "rb");
    if (fp == NULL) {
        movieTicketCount = 0;
        return;
    }
    fread(&movieTicketCount, sizeof(int), 1, fp);
    fread(movieTickets, sizeof(MovieTicket), movieTicketCount, fp);
    fclose(fp);
}

void saveTickets() {
    FILE *fp = fopen(TICKET_FILE, "wb");
    if (fp == NULL) {
        printf("Error saving tickets!\n");
        return;
    }
    fwrite(&movieTicketCount, sizeof(int), 1, fp);
    fwrite(movieTickets, sizeof(MovieTicket), movieTicketCount, fp);
    fclose(fp);
}
