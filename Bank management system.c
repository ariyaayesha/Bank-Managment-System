#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct GlobalVariables {
    int f;
    int s;
    int t;
} globals;

typedef struct E_Banking {
    char name[30];
    int Ac;
    char Gender[10];
    char pass[5]; // Increased password array size to accommodate the null terminator
    double Balance;

    struct E_Banking* next;
} e;

globals globalVars; // Global variables structure

void border(char headline[]) {
    printf("\n\t%s\n", headline);
    for (int i = 0; i < 45; i++) {
        printf("*");
    }
    printf("\n");
    for (int i = 0; i < 45; i++) {
        printf("*");
    }
    printf("\n");
}

void saveGlobalsToFile() {
    FILE* file = fopen("globals_data.txt", "wb");
    if (file != NULL) {
        fwrite(&globalVars, sizeof(globals), 1, file);
        fclose(file);
    } else {
        printf("Error opening file for writing global variables.\n");
    }
}

void loadGlobalsFromFile() {
    FILE* file = fopen("globals_data.txt", "rb");
    if (file != NULL) {
        fread(&globalVars, sizeof(globals), 1, file);
        fclose(file);
    } else {
        printf("Error opening file for reading global variables.\n");
    }
}

void searchf(e* r, e* s, int ac, char p[]) {
    e* c = r;
    int temp = 0;
    int a;
    double n;
    while (r != s) {
        if (r->Ac == ac && strncmp(r->pass, p, sizeof(r->pass)) == 0) {
            printf("Your Account Information:\n");
            printf("Name:%s\n", r->name);
            printf("Current Balance:%.2lf\n", r->Balance);
            printf("Now what do you want:\n");
            printf("1.Deposit.\n");
            printf("2.Withdraw.\n");
            printf("Enter your choice:\n");
            scanf("%d", &a);
            printf("How much.\n");
            scanf("%lf", &n);
            if (a == 1) {
                r->Balance = r->Balance + n;
                c->Balance = c->Balance + n;
            } else if (a == 2) {
                if (r->Balance >= n) {
                    r->Balance = r->Balance - n;
                    c->Balance = c->Balance - n;
                } else {
                    printf("You don't have enough balance.");
                }
            }
            printf("Current Balance:%.2lf\n", r->Balance);
            temp++;
            return;
        }
        r = r->next;
    }
    if (temp == 0) {
        printf("Not found\n");
    }
}

void insertAfterNode(e* add1, int number, char n[], char g[], char p[], double b) {
    e* ptr = (e*)malloc(sizeof(e));
    strcpy(ptr->name, n);
    strcpy(ptr->Gender, g);
    strcpy(ptr->pass, p);
    ptr->Balance = b;
    ptr->Ac = number;

    ptr->next = add1->next;
    add1->next = ptr;
    printf("Account create successful\n");
    printf("Your Ac Number is:%d\n", ptr->Ac);
}

void createNewAccount(e* add1, int number) {
    char n[30];
    char g[10];
    char p[5]; // Increased password array size to accommodate the null terminator
    double b;
    fflush(stdin);
    printf("Enter your Full Name:\n");
    scanf(" %[^\n]", n);
    printf("Enter your Gender:\n");
    scanf("%s", g);
    printf("Enter a password (4 characters):\n");
    for (int x = 0; x < 4; x++) {
        p[x] = getchar();
        printf("*");
    }
    p[4] = '\0'; // Add null terminator to the password
    printf("\n");
    printf("Enter your Balance:\n");
    scanf("%lf", &b);
    if (b < 500) {
        printf("Minimum Balance 500\n");
        printf("Enter your Balance:\n");
        scanf("%lf", &b);
    }
    insertAfterNode(add1, number, n, g, p, b);
}

void displaylinked(e* head) {
    while (head != NULL) {
        printf("Name:%s\n", head->name);
        printf("Gender:%s\n", head->Gender);
        printf("Password:%s\n", head->pass);
        printf("Account Number:%d\n", head->Ac);
        printf("Current Balance:%.2lf\n", head->Balance);
        printf("\n");
        head = head->next;
    }
}

void saveToFile(e* head) {
    FILE* file = fopen("account_data.txt", "wb");
    if (file != NULL) {
        while (head != NULL) {
            fwrite(head, sizeof(e), 1, file);
            head = head->next;
        }
        fclose(file);
    } else {
        printf("Error opening file for writing.\n");
    }
}

void loadFromFile(e** head) {
    FILE* file = fopen("account_data.txt", "rb");
    if (file != NULL) {
        e* current = *head;
        while (fread(current, sizeof(e), 1, file) == 1) {
            current->next = (e*)malloc(sizeof(e));
            current = current->next;
        }
        current->next = NULL;
        fclose(file);
    } else {
        printf("No existing account data found.\n");
    }
}

void freeLinkedList(e* head) {
    e* current = head;
    while (current != NULL) {
        e* next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    e* head = (e*)malloc(sizeof(e));
    e* second = (e*)malloc(sizeof(e));
    e* third = (e*)malloc(sizeof(e));
    e* forth = (e*)malloc(sizeof(e));

    head->next = second;
    second->next = third;
    third->next = forth;
    forth->next = NULL;

    // Initialize global variables
    globalVars.f = 100100000;
    globalVars.s = 200200000;
    globalVars.t = 300300000;

    loadGlobalsFromFile(); // Load global variables from file

    strcpy(head->name, "Rose Bank");
    strcpy(head->Gender, "Bank");
    strcpy(head->pass, "ratan12");
    head->Ac = globalVars.f++;
    head->Balance = 1500000.00;

    strcpy(second->name, "Black Rose Bank");
    strcpy(second->Gender, "Bank");
    strcpy(second->pass, "rosto07");
    second->Ac = globalVars.s++;
    second->Balance = 1500000.00;

    strcpy(third->name, "White Rose Bank");
    strcpy(third->Gender, "Bank");
    strcpy(third->pass, "Bank11");
    third->Ac = globalVars.t++;
    third->Balance = 1500000.00;

    loadFromFile(&head); // Load additional account data from file

    int a, ac, branch;
    char p[5]; // Increased password array size to accommodate the null terminator
    while (1) {
        border("Welcome");
        printf("1. Create a new account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: \n");
        scanf("%d", &a);
        if (a == 1) {
            border("Create New Account");
            printf("Which branch do you want to create your account in?\n");
            printf("1. Rose Bank\n");
            printf("2. Black Rose Bank\n");
            printf("3. White Rose Bank\n");
            printf("Enter your choice: \n");
            scanf("%d", &branch);
            if (branch == 1) {
                border("Give Your Information");
                createNewAccount(head, globalVars.f++);
            } else if (branch == 2) {
                border("Give Your Information");
                createNewAccount(second, globalVars.s++);
            } else if (branch == 3) {
                border("Give Your Information");
                createNewAccount(third, globalVars.t++);
            }
        } else if (a == 2) {
            border("Login");
            printf("In which branch do you have your account?\n");
            printf("1. Rose Bank\n");
            printf("2. Black Rose Bank\n");
            printf("3. White Rose Bank\n");
            printf("Enter your choice: \n");
            scanf("%d", &branch);
            printf("Enter your account number:\n");
            scanf("%d", &ac);
            printf("Enter your password (4 characters):\n");
            for (int x = 0; x < 4; x++) {
                p[x] = getchar();
                printf("*");
            }
            p[4] = '\0'; // Add null terminator to the password
            printf("\n");
            if (branch == 1) {
                searchf(head, second, ac, p);
            } else if (branch == 2) {
                searchf(second, third, ac, p);
            } else if (branch == 3) {
                searchf(third, NULL, ac, p);
            }
        }
        if (a == 3) {
            saveToFile(head);
            break;
        }
    }
    saveGlobalsToFile(); // Save global variables before exiting

    displaylinked(head); // Display the linked list of accounts

    freeLinkedList(head); // Free allocated memory for the linked list

    return 0;
}

