/* * NeoBank & ATM Simulation - Core C Version
 * No GUI, No External Libraries. Standard C99.
 * * Features:
 * - Data Persistence (Binary File I/O)
 * - Two Modes: Online Banking & ATM
 * - Account Creation, Login, Deposit, Withdraw
 * - PIN Management
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_USERS 100
#define DB_FILE "bank.dat"
#define CLS_CMD "clear" // Use "cls" for Windows

// --- Data Structures ---

typedef struct {
    int id;                 // Account Number
    char name[50];
    char password[20];
    double balance;
    char cardNumber[20];    // Format: XXXX-XXXX-XXXX-XXXX
    int pin;                // -1 if not set
    int cvv;
} Account;

// --- Global State ---
Account users[MAX_USERS];
int userCount = 0;

// --- Function Prototypes ---
void loadData();
void saveData();
void clearScreen();
void pauseSystem();
void generateCard(char *dest);
int generateId();

// Menus
void mainMenu();
void bankMode();
void atmMode();
void userDashboard(int userIndex);
void atmDashboard(int userIndex);

// Actions
void createAccount();
int loginUser(); // Returns index or -1
int authenticateCard(); // Returns index or -1
void deposit(int userIndex);
void withdraw(int userIndex);
void setPin(int userIndex);
void viewDetails(int userIndex);

// --- Utilities ---

void clearScreen() {
    // Simple ASCII escape code for clearing screen on POSIX
    // For Windows, strictly use system("cls")
    #ifdef _WIN32
        system("cls");
    #else
        printf("\033[H\033[J");
    #endif
}

void pauseSystem() {
    printf("\nPress Enter to continue...");
    getchar(); // Consume newline
    getchar(); // Wait for input
}

void saveData() {
    FILE *fp = fopen(DB_FILE, "wb");
    if (fp) {
        fwrite(&userCount, sizeof(int), 1, fp);
        fwrite(users, sizeof(Account), userCount, fp);
        fclose(fp);
    }
}

void loadData() {
    FILE *fp = fopen(DB_FILE, "rb");
    if (fp) {
        fread(&userCount, sizeof(int), 1, fp);
        fread(users, sizeof(Account), userCount, fp);
        fclose(fp);
    } else {
        userCount = 0;
    }
}

int generateId() {
    // Simple ID generation based on count + random offset
    return 1000 + userCount + (rand() % 900);
}

void generateCard(char *dest) {
    sprintf(dest, "4%d%d%d-%d%d%d%d-%d%d%d%d-%d%d%d%d",
        rand()%10, rand()%10, rand()%10,
        rand()%10, rand()%10, rand()%10, rand()%10,
        rand()%10, rand()%10, rand()%10, rand()%10,
        rand()%10, rand()%10, rand()%10, rand()%10
    );
}

// --- Main ---

int main() {
    srand(time(NULL));
    loadData();
    
    while(1) {
        mainMenu();
    }
    return 0;
}

// --- Menu Logic ---

void mainMenu() {
    clearScreen();
    printf("====================================\n");
    printf("      NEOBANK CORE SYSTEM v1.0      \n");
    printf("====================================\n");
    printf("1. Online Banking (Register/Login)\n");
    printf("2. ATM Interface (Card/PIN)\n");
    printf("3. Exit\n");
    printf("====================================\n");
    printf("Select Mode: ");
    
    int choice;
    if (scanf("%d", &choice) != 1) {
        while(getchar() != '\n'); // flush buffer
        return;
    }

    switch(choice) {
        case 1: bankMode(); break;
        case 2: atmMode(); break;
        case 3: 
            saveData();
            printf("Exiting... Data Saved.\n");
            exit(0);
        default: break;
    }
}

// --- Banking Mode ---

void bankMode() {
    int back = 0;
    while(!back) {
        clearScreen();
        printf("--- ONLINE BANKING PORTAL ---\n");
        printf("1. Login to Dashboard\n");
        printf("2. Open New Account\n");
        printf("3. Back to Main Menu\n");
        printf("Choice: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                int idx = loginUser();
                if(idx != -1) userDashboard(idx);
                break;
            }
            case 2: createAccount(); break;
            case 3: back = 1; break;
        }
    }
}

void createAccount() {
    if (userCount >= MAX_USERS) {
        printf("Bank user limit reached.\n");
        pauseSystem();
        return;
    }

    Account u;
    printf("\n--- OPEN ACCOUNT ---\n");
    printf("Enter Full Name: ");
    while(getchar() != '\n'); // flush
    scanf("%[^\n]", u.name);
    
    printf("Set Password: ");
    scanf("%s", u.password);
    
    printf("Initial Deposit ($): ");
    scanf("%lf", &u.balance);

    if (u.balance < 100) {
        printf("Error: Minimum deposit is $100.\n");
        pauseSystem();
        return;
    }

    u.id = generateId();
    generateCard(u.cardNumber);
    u.pin = -1; // Not set
    u.cvv = 100 + (rand() % 900);

    users[userCount++] = u;
    saveData();

    printf("\n[SUCCESS] Account Created!\n");
    printf("Account ID: %d (Use this to login)\n", u.id);
    printf("Card Number: %s\n", u.cardNumber);
    pauseSystem();
}

int loginUser() {
    int id;
    char pass[20];
    
    printf("\n--- LOGIN ---\n");
    printf("Account ID: ");
    scanf("%d", &id);
    printf("Password: ");
    scanf("%s", pass);

    for (int i = 0; i < userCount; i++) {
        if (users[i].id == id && strcmp(users[i].password, pass) == 0) {
            return i;
        }
    }

    printf("[ERROR] Invalid Credentials.\n");
    pauseSystem();
    return -1;
}

void userDashboard(int idx) {
    int logout = 0;
    while(!logout) {
        clearScreen();
        Account *u = &users[idx];
        printf("--- DASHBOARD: %s ---\n", u->name);
        printf("Account ID: %d\n", u->id);
        printf("Balance   : $%.2f\n", u->balance);
        printf("Card PIN  : %s\n", (u->pin == -1) ? "NOT SET" : "****");
        printf("------------------------\n");
        printf("1. View Card Details\n");
        printf("2. Set/Change PIN\n");
        printf("3. Deposit Funds\n");
        printf("4. Withdraw Funds\n");
        printf("5. Logout\n");
        printf("Choice: ");

        int choice;
        scanf("%d", &choice);

        switch(choice) {
            case 1: viewDetails(idx); break;
            case 2: setPin(idx); break;
            case 3: deposit(idx); break;
            case 4: withdraw(idx); break;
            case 5: logout = 1; break;
        }
    }
}

void viewDetails(int idx) {
    clearScreen();
    Account u = users[idx];
    printf("--- DIGITAL DEBIT CARD ---\n");
    printf("|--------------------------------|\n");
    printf("| NeoBank                        |\n");
    printf("| %s             |\n", u.cardNumber);
    printf("|                                |\n");
    printf("| Holder: %-15s CVV:%d |\n", u.name, u.cvv);
    printf("|--------------------------------|\n");
    pauseSystem();
}

void setPin(int idx) {
    int pin;
    printf("\nEnter new 4-digit PIN: ");
    scanf("%d", &pin);
    
    if (pin < 1000 || pin > 9999) {
        printf("Error: PIN must be 4 digits.\n");
    } else {
        users[idx].pin = pin;
        saveData();
        printf("PIN updated successfully.\n");
    }
    pauseSystem();
}

void deposit(int idx) {
    double amt;
    printf("\nEnter amount to deposit: $");
    scanf("%lf", &amt);
    if (amt > 0) {
        users[idx].balance += amt;
        saveData();
        printf("Success! New Balance: $%.2f\n", users[idx].balance);
    } else {
        printf("Invalid amount.\n");
    }
    pauseSystem();
}

// --- ATM Mode ---

void atmMode() {
    clearScreen();
    printf("--- ATM INTERFACE ---\n");
    printf("Simulate Inserting Card...\n");
    
    int idx = authenticateCard();
    if (idx != -1) {
        atmDashboard(idx);
    }
}

int authenticateCard() {
    char inputCard[25];
    int inputPin;
    
    printf("Enter Card Number (Format XXXX-XXXX...): ");
    scanf("%s", inputCard);

    int userIdx = -1;
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].cardNumber, inputCard) == 0) {
            userIdx = i;
            break;
        }
    }

    if (userIdx == -1) {
        printf("[ATM] Cannot read card. Invalid number.\n");
        pauseSystem();
        return -1;
    }

    if (users[userIdx].pin == -1) {
        printf("[ATM] PIN not set. Please visit Online Bank to set PIN.\n");
        pauseSystem();
        return -1;
    }

    printf("Enter 4-Digit PIN: ");
    scanf("%d", &inputPin);

    if (users[userIdx].pin == inputPin) {
        return userIdx;
    } else {
        printf("[ATM] Incorrect PIN. Transaction Cancelled.\n");
        pauseSystem();
        return -1;
    }
}

void atmDashboard(int idx) {
    int eject = 0;
    while(!eject) {
        clearScreen();
        printf("--- ATM: SELECT TRANSACTION ---\n");
        printf("1. Withdraw Cash\n");
        printf("2. Check Balance\n");
        printf("3. Eject Card\n");
        printf("Choice: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: withdraw(idx); break;
            case 2: 
                printf("\nAvailable Balance: $%.2f\n", users[idx].balance);
                pauseSystem();
                break;
            case 3: 
                printf("Please take your card.\n");
                pauseSystem();
                eject = 1; 
                break;
        }
    }
}

void withdraw(int idx) {
    double amt;
    printf("\nEnter Amount: $");
    scanf("%lf", &amt);
    
    if (amt <= 0) {
        printf("Invalid amount.\n");
    } else if (amt > users[idx].balance) {
        printf("Insufficient Funds.\n");
    } else {
        users[idx].balance -= amt;
        saveData();
        printf("Dispensing Cash... \n");
        printf("[SUCCESS] Please take your cash.\n");
        printf("Remaining Balance: $%.2f\n", users[idx].balance);
    }
    pauseSystem();
}