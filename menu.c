#include <ncurses.h>
#include <stdlib.h>
#include "signup2.h"
#include "signin.h"
#include "locale.h"
#ifndef MENU_C
#define MENU_C

char username[50], password[50];
char usernames[100][50];

// توابع مربوط به منو
void print_menu1(WINDOW *menu_win, int highlight, char **choices, int n_choices);

int main()
{
    setlocale(LC_ALL, "");

    // music();
    // player_start();
    initscr(); // شروع ncurses
    clear();
    noecho();
    curs_set(0);
    cbreak(); // برای دریافت ورودی فوری

    int rows, cols;               // ابعاد صفحه
    getmaxyx(stdscr, rows, cols); // گرفتن ابعاد صفحه نمایش

    // مشخصات منو
    int menu_width = 30;
    int menu_height = 10;
    int startx = (cols - menu_width) / 2;  // محاسبه موقعیت افقی
    int starty = (rows - menu_height) / 2; // محاسبه موقعیت عمودی

    // گزینه‌های منو
    char *choices[] = {
        "Sign up",
        "sign in",
        "guest",
        "Exit",
    };
    int n_choices = sizeof(choices) / sizeof(char *);
    int highlight = 1;
    int choice = 0;
    int c;

    // ایجاد پنجره برای منو
    WINDOW *menu_win = newwin(menu_height, menu_width, starty, startx);
    keypad(menu_win, TRUE); // فعال کردن کلیدهای ویژه

    // حلقه اصلی منو
    while (1)
    {
        box(menu_win, 0, 0); // کشیدن کادر دور منو
        print_menu1(menu_win, highlight, choices, n_choices);
        c = wgetch(menu_win);

        switch (c)
        {
        case KEY_UP:
            if (highlight == 1)
                highlight = n_choices;
            else
                highlight--;
            break;
        case KEY_DOWN:
            if (highlight == n_choices)
                highlight = 1;
            else
                highlight++;
            break;
        case 10: // Enter key
            choice = highlight;
            break;
        default:
            break;
        }

        if (choice == 1)
        {
            clear();
            refresh();
            start_signup();
        }
        if (choice == 2)
        {
            clear();
            refresh();
            start_signin();
        }
        if (choice == 3)
        {
            clear();
            refresh();
            // start_game();
            char usernames[69] = "guest";
            if (menu2() == 5)
            {
                clear();
                refresh();
                endwin(); // خروج از حالت ncurses
                return 0;
            }
        }
        if (choice != 0)
        { // کاربر گزینه‌ای را انتخاب کرده است
            mvprintw(rows - 2, 0, "You chose option %d: %s", choice, choices[choice - 1]);
            refresh();
            if (choice == 4) // اگر Exit انتخاب شد
                break;
            choice = 0; // ریست کردن انتخاب
        }
    }

    endwin(); // خروج از حالت ncurses
    return 0;
}

// چاپ منو
void print_menu1(WINDOW *menu_win, int highlight, char **choices, int n_choices)
{
    int x = 2, y = 2;
    for (int i = 0; i < n_choices; ++i)
    {
        if (highlight == i + 1)
        {
            wattron(menu_win, A_REVERSE); // فعال‌سازی حالت برجسته
            mvwprintw(menu_win, y, x, "%s", choices[i]);
            wattroff(menu_win, A_REVERSE); // غیرفعال‌سازی حالت برجسته
        }
        else
        {
            mvwprintw(menu_win, y, x, "%s", choices[i]);
        }
        y++;
    }
    wrefresh(menu_win);
}
#endif