/* * NeoBank Admin Tool
 * * Features:
 * - Reads 'bank.dat' created by neobank.c
 * - Admin Login (Password: admin123)
 * - View Users, Search Users, Check Reserves
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define DB_FILE "bank.dat"
#define ADMIN_PASS "admin123"

// --- Data Structures (Must match Client app exactly) ---
typedef struct {
    int id;                 // Account Number
    char name[50];
    char password[20];
    double balance;
    char cardNumber[20];    
    int pin;                // -1 if not set
    int cvv;
} Account;

// --- Global State ---
Account users[MAX_USERS];
int userCount = 0;

// --- Helper Functions ---

void clearScreen() {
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

void loadData() {
    FILE *fp = fopen(DB_FILE, "rb");
    if (fp) {
        fread(&userCount, sizeof(int), 1, fp);
        fread(users, sizeof(Account), userCount, fp);
        fclose(fp);
    } else {
        userCount = 0;
        printf("Warning: No database found. Run neobank client first.\n");
    }
}

void adminDashboard() {
    int back = 0;
    while(!back) {
        clearScreen();
        printf("===================================\n");
        printf("      NEOBANK ADMIN PANEL          \n");
        printf("===================================\n");
        printf("1. List All Users\n");
        printf("2. Search User by ID\n");
        printf("3. Total Bank Reserves\n");
        printf("4. Logout\n");
        printf("-----------------------------------\n");
        printf("Choice: ");
        
        int choice;
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            continue;
        }
        
        switch(choice) {
            case 1: {
                clearScreen();
                printf("--- USER REGISTRY ---\n");
                printf("%-10s %-20s %-15s\n", "ID", "Name", "Balance");
                printf("-----------------------------------------------\n");
                if (userCount == 0) {
                    printf("No users found in database.\n");
                }
                for(int i=0; i<userCount; i++) {
                    printf("%-10d %-20s $%-14.2f\n", users[i].id, users[i].name, users[i].balance);
                }
                pauseSystem();
                break;
            }
            case 2: {
                int searchId;
                printf("Enter Account ID to Search: ");
                scanf("%d", &searchId);
                
                int found = 0;
                for(int i=0; i<userCount; i++) {
                    if(users[i].id == searchId) {
                        printf("\n[FOUND] %s\n", users[i].name);
                        printf("Card: %s | Balance: $%.2f\n", users[i].cardNumber, users[i].balance);
                        found = 1;
                        break;
                    }
                }
                if(!found) printf("[ERROR] User not found.\n");
                pauseSystem();
                break;
            }
            case 3: {
                double total = 0;
                for(int i=0; i<userCount; i++) total += users[i].balance;
                printf("\nTotal Bank Reserves: $%.2f\n", total);
                printf("Total Users: %d\n", userCount);
                pauseSystem();
                break;
            }
            case 4: back = 1; break;
        }
    }
}

int main(int argc, char *argv[]) {
    // 1. Load the shared database
    loadData();

    // 2. Authenticate Admin
    char pass[20];
    clearScreen();
    printf("--- SECURITY CHECK ---\n");
    printf("Enter Admin Password: ");
    scanf("%s", pass);
    
    if (strcmp(pass, ADMIN_PASS) == 0) {
        adminDashboard();
    } else {
        printf("Access Denied.\n");
    }
    
    return 0;
}