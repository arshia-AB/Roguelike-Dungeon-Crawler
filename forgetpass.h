#include <stdio.h>
#include <ncurses.h>
#include <string.h>
#include <stdbool.h>



#define DATA_FILE "user_data.txt"
#define MAX_INPUT 50
#define MAX_USERNAME_LENGTH 100
#define MAX_PASSWORD_LENGTH 100

// Function to check the username and password
bool check(const char *username, const char *password)
{
    clear();
    refresh();
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL)
    {
        mvprintw(6, 0, "Error: Could not open user data file.");
        return false;
    }

    char stored_username[MAX_INPUT];
    char stored_password[MAX_INPUT];
    char stored_email[MAX_INPUT];
    bool found = false;

    while (fscanf(file, "Username: %s\nPassword: %s\nEmail: %s\n", stored_username, stored_password, stored_email) == 3)
    {
        // Compare username and the first 3 characters of password

        if (strcmp(stored_username, username) == 0 && strncmp(stored_password, password, 3) == 0)
        {
            found = true;
            printw("Login successful!\n");
            printw("Username: %s\n", stored_username);
            printw("Password: %s\n", stored_password);
            break;
        }
    }

    if (strcmp(stored_username, username) != 0)
    {
        printw("Wrong username.\n");
        bool found = false;
    }
    if (strncmp(stored_password, password, 3) != 0)
    {
        printw("Wrong password.\n");
        bool found = false;
    }

    fclose(file);
    return found;
}

int forget_pass()
{
    clear();
    refresh();
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    
    initscr();
    raw();
    
    curs_set(1); 

  
    printw("Enter username: ");
    refresh();
    getstr(username);

    
    printw("Enter password (first 3 characters): ");
    refresh();
    getnstr(password, 3); 

   

    
    if (check(username, password))
    {
        attron(A_BLINK);
        curs_set(0);
        noecho();
        printw("Press any key to continue");
        refresh();
        getch();

        attroff(A_BLINK);
        menu2();
    }
    else
    {
        attron(A_BLINK);
        curs_set(0);
        printw("Press any key to exit");
        refresh();
        getch();
        attroff(A_BLINK);
    }

   
    curs_set(0);
    noecho();
    endwin();

    return 0;
}
