#include <ncurses.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <regex.h>

#include "menu2.h"
#ifndef SIGNUP_H
#define SIGNUP_H
char username[50], password[50];
// char usernames[100][50];

#define MAX_INPUT 50
#define DATA_FILE "user_data.txt"
char asami[100][100];

// تابع بررسی ایمیل
bool is_valid_email(const char *email)
{
    const char *email_regex = "^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$";
    regex_t regex;
    int reti;
    reti = regcomp(&regex, email_regex, REG_EXTENDED);
    if (reti)
        return false;
    reti = regexec(&regex, email, 0, NULL, 0);
    regfree(&regex);
    return reti == 0;
}
void fileusernames(const char *filename, char asami[][MAX_LENGTH], int *count)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        perror("خطا در باز کردن فایل");
        return;
    }

    char line[256];
    *count = 0;

    while (fgets(line, sizeof(line), file) && *count < 50)
    {
        if (strstr(line, "Username:") == line)
        {
            sscanf(line, "Username: %s", asami[*count]);
            (*count)++;
        }
    }

    fclose(file);
}
// تابع تولید رمز عبور رندوم
void generate_random_password(char *password, int length)
{
    const char *charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*";
    int charset_size = strlen(charset);
    srand(time(NULL));
    for (int i = 0; i < length; i++)
    {
        password[i] = charset[rand() % charset_size];
    }
    password[length] = '\0';
}

// تابع برای دریافت ورودی از کاربر
void get_input(WINDOW *win, int starty, int startx, char *label, char *input, bool is_password)
{
    mvwprintw(win, starty, startx, "%s: ", label);
    wrefresh(win);

    int ch, i = 0;
    while ((ch = wgetch(win)) != '\n')
    {
        if (ch == 27)
        { // اگر کلید Escape فشار داده شد
            werase(win);
            // box(win, 0, 0);
            // mvwprintw(win, 3, 2, "Exiting..."); // نمایش پیام خروج
            wrefresh(win);
            // wgetch(win); // منتظر می‌مانیم تا کاربر دکمه‌ای فشار دهد
            delwin(win);
            noecho();
            refresh();
            endwin();
            exit(0); // خروج از برنامه
        }

        if (ch == KEY_BACKSPACE || ch == 127)
        { // Handle backspace
            if (i > 0)
            {
                i--;
                mvwprintw(win, starty, startx + strlen(label) + 2 + i, " ");
                wmove(win, starty, startx + strlen(label) + 2 + i);
            }
        }
        else if (i < MAX_INPUT - 1)
        {
            input[i++] = ch;
            if (is_password)
            {
                mvwprintw(win, starty, startx + strlen(label) + 2 + i - 1, "*");
            }
            else
            {
                mvwprintw(win, starty, startx + strlen(label) + 2 + i - 1, "%c", ch);
            }
        }
        wrefresh(win);
    }
    input[i] = '\0'; // Null-terminate the string
}
int password_shart(const char *password)
{
    int valid = 0;
    int len = strlen(password);

    if (len > 7)
    {
        valid++;
    }
    for (int i = 0; i < len; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            valid++;
            break;
        }
    }
    for (int i = 0; i < len; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            valid++;
            break;
        }
    }
    for (int i = 0; i < len; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            valid++;
            break;
        }
    }
    return valid == 4;
}

// تابع برای بررسی تکراری بودن ایمیل یا نام کاربری
int is_duplicate(const char *username, const char *email)
{
    // FILE *file = fopen(DATA_FILE, "r");
    // if (!file)
    //     return false;
    // char line[256], existing_username[MAX_INPUT], existing_email[MAX_INPUT];
    // while (fgets(line, sizeof(line), file))
    // {
    //     if (strstr(line, "Username: ") == line)
    //     {
    //         sscanf(line, "Username: %49s", existing_username);
    //         if (strcasecmp(existing_username, username) == 0)
    //         {
    //             fclose(file);
    //             return 1;
    //         }
    //     }
    //     else if (strstr(line, "Email: ") == line)
    //     {
    //         sscanf(line, "Email: %49s", existing_email);
    //         if (strcasecmp(existing_email, email) == 0)
    //         {
    //             fclose(file);
    //             return 1;
    //         }
    //     }
    // }
    // fclose(file);
    for (size_t i = 0; i < 100; i++)
    {
        if (strcmp(username, asami[i]) == 0)
        {
            return 15;
        }
    }

    return 0;
}

// تابع ذخیره‌سازی داده‌ها در فایل
void save_to_file(const char *username, const char *password, const char *email)
{
    FILE *file = fopen(DATA_FILE, "a");
    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }
    fprintf(file, "Username: %s\nPassword: %s\nEmail: %s\n\n", username, password, email);
    fclose(file);
}

// تابع اصلی
int start_signup()
{
    // char username[MAX_INPUT];
    // char password[MAX_INPUT];
    char email[MAX_INPUT];

    initscr();
    cbreak();
    echo();
    keypad(stdscr, TRUE);
    int count = 0;
    int height = 20;
    int width = 70;
    int starty = (LINES - height) / 2;
    int startx = (COLS - width) / 2;

    WINDOW *win = newwin(height, width, starty, startx);
    box(win, 0, 0);
    mvwprintw(win, 0, (width - 20) / 2, " User Information ");
    wrefresh(win);
    // دریافت نام کاربری
    get_input(win, 2, 2, "Username", username, false);
    strcpy(usernames[69], username);
    FILE *file = fopen(DATA_FILE, "r");

    rewind(file);
    fileusernames("user_data.txt", asami, &count);

    for (size_t i = 0; i < count; i++)
    {

        if (strcmp(usernames[69], asami[i]) == 0)
        {
            werase(win);
            box(win, 0, 0);
            mvwprintw(win, 3, 2, "Error: Username or Email already exists!");
            mvwprintw(win, 5, 2, "Press any key to exit...");
            wgetch(win);
            werase(win);
            wrefresh(win);
            // getch();
            delwin(win);
            endwin();
            return 0; // Exit with error
        }
    }
    // clear();
    // refresh();
    // for (size_t i = 0; i < count; i++)
    // {

    //     mvprintw(i + 5, 10, "%s", asami[i]);
    // }
    // mvprintw(30, 10, "11111%s1111", usernames[69]);
    // getch();

    // دریافت رمز عبور
    while (true)
    {
        noecho();
        mvwprintw(win, 4, 2, "1. Enter password manually");
        mvwprintw(win, 5, 2, "2. Generate random password");
        mvwprintw(win, 6, 2, "Choose an option (1/2): ");
        wrefresh(win);
        int choice = wgetch(win);

        if (choice == 27)
        { // Escape key
            werase(win);
            // box(win, 0, 0);
            // mvwprintw(win, 3, 2, "Exiting...");
            wrefresh(win);
            // wgetch(win); // wait for key press
            delwin(win);
            noecho();
            refresh();
            endwin();
            return 0; // Exit the program
        }

        if (choice == '1')
        {
            mvwprintw(win, 8, 2, "Password:                              ");
            wrefresh(win);
            get_input(win, 8, 2, "Password", password, false);
            wmove(win, 7, 2);
            wclrtoeol(win);
            wrefresh(win);
            if (password_shart(password))
            {

                wmove(win, 9, 2);
                wclrtoeol(win);
                wrefresh(win);
                break;
            }
            else
            {
                mvwprintw(win, 9, 2, "Error: Password must be 7+ chars, include upper, lower, digit.");
                wrefresh(win);
            }
        }
        else if (choice == '2')
        {
            generate_random_password(password, 12);
            mvwprintw(win, 9, 2, "                                                                      ");
            mvwprintw(win, 8, 2, "Generated Password: %s", password);
            wmove(win, 7, 2);
            wclrtoeol(win);
            wrefresh(win);
            break;
        }
        else
        {
            mvwprintw(win, 7, 2, "Invalid choice. Please choose 1 or 2.");
            wrefresh(win);
        }
    }

    // دریافت ایمیل
    while (true)
    {
        mvwprintw(win, 10, 2, "Email:                                ");
        wrefresh(win);

        get_input(win, 10, 2, "Email", email, false);

        if (is_valid_email(email) == 1)
        {
            mvwprintw(win, 7, 2, "                                       ");
            wrefresh(win);
            break;
        }
        else
        {
            mvwprintw(win, 11, 2, "Error: Invalid email format! Use xxx@y.zzz");
            wrefresh(win);
        }
    }

    save_to_file(username, password, email);

    werase(win);
    box(win, 0, 0);
    mvwprintw(win, 3, 2, "Information saved !");
    mvwprintw(win, 5, 2, "Check 'user_data.txt' for saved data.");
    wrefresh(win);

    wgetch(win);
    delwin(win);
    // start_game();
    menu2();
    noecho();
    refresh();
    endwin();

    return 0;
}
#endif