#include <ncurses.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include "forgetpass.h"

// #include "game.h"
#define MAX_INPUT 50
#define DATA_FILE "user_data.txt"
#define MAX_USERS 100 

#ifndef SIGN_IN
#define SIGN_IN
extern char usernames[MAX_USERS][MAX_INPUT];
int num_users = 0;

bool validate_credentials(const char *username, const char *password)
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

    while (fscanf(file, "Username: %s\nPassword: %s\nEmail: %s\n", stored_username, stored_password, stored_email) == 3)
    {
        if (num_users < MAX_USERS)
        {
            clear();
            refresh();
            strcpy(usernames[num_users], stored_username);
            // mvprintw(10 + num_users, 0, "Just Stored: %s", usernames[num_users]);
            refresh();
            //    getch();
            num_users++;
        }
        if (strcmp(stored_username, username) == 0 && strcmp(stored_password, password) == 0)
        {
            strcpy(usernames[69], stored_username);

            fclose(file);
            return true; 
        }
    }

    fclose(file);
    return false; 
}

int start_signin()
{
    extern char username[MAX_INPUT], password[MAX_INPUT];

    initscr(); 
    cbreak();
    echo();
    int height = 20;                   
    int width = 70;                  
    int starty = (LINES - height) / 2; 
    int startx = (COLS - width) / 2;  
    WINDOW *win = newwin(height, width, starty, startx);

    mvprintw(0, 0, "Username: ");
    refresh();
    getnstr(username, MAX_INPUT); 

    mvprintw(1, 0, "Password: ");
    refresh();
    getnstr(password, MAX_INPUT); 

    if (validate_credentials(username, password))
    {
        mvprintw(3, 0, "Login successful! Welcome, %s!", username);
        // wgetch(win); // Wait for user input to start the game
        getch(); 
        clear();

        refresh();
        // start_game();
        menu2();
    }
    else
    {
        mvprintw(3, 0, "Invalid username or password");
        mvprintw(4, 0, "Press f for recovering password");

        int a = getch(); 
        if (a == 'f')
        {
            forget_pass();
        }

        clear();

        refresh();
    }
    noecho();
    refresh();
    endwin(); 
    return 0;
}
#endif
