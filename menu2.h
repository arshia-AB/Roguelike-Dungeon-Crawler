#include <ncurses.h>
#include <stdlib.h>
// #include "signup2.h"
// #include "signin.h"

#include "scoreboard.h"

#include "setting.h"

#include "game.h"

#include <stdio.h>
#ifndef MENU2_H
#define MENU2_H

// توابع مربوط به منو
extern void print_menu(WINDOW *menu_win, int highlight, char **choices, int n_choices);

extern int menu2()
{
    // music();
    // player_start();
    initscr(); 
    clear();
    noecho();
    curs_set(0);
    cbreak(); 
    refresh();
    int rows, cols;               
    getmaxyx(stdscr, rows, cols); 

    // مشخصات منو
    int menu_width = 30;
    int menu_height = 10;
    int startx = (cols - menu_width) / 2;  
    int starty = (rows - menu_height) / 2; 

    char *choices[] = {
        "create new game",
        "resume",
        "score board",
        "setting",
        "Exit",
    };
    int n_choices = sizeof(choices) / sizeof(char *);
    int highlight = 1;
    int choice = 0;
    int c;

    WINDOW *menu_win = newwin(menu_height, menu_width, starty, startx);
    keypad(menu_win, TRUE);

    while (1)
    {
        box(menu_win, 0, 0);
        print_menu(menu_win, highlight, choices, n_choices);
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
            // new game
            if (start_game(0) == 14)
            {
                return 5;
            }
        }
        if (choice == 2)
        {
            clear();
            refresh();
            break;
            // resume
        }
        if (choice == 3)
        {
            clear();
            refresh();
            scoreboard();
            // score board
        }
        if (choice == 4)
        {
            clear();
            refresh();
            setting();
            // setting
        }
        if (choice != 0)
        { 
            mvprintw(rows - 2, 0, "You chose option %d: %s", choice, choices[choice - 1]);
            refresh();
            if (choice == 5)
            {    
                ; 

                return 5;
            }
            else
            {

                choice = 0; 
            }

            
        }
    }

    endwin(); // خروج از حالت ncurses
    return 0;
}
#endif
// چاپ منو
// void print_menu(WINDOW *menu_win, int highlight, char **choices, int n_choices)
// {
//     int x = 2, y = 2;
//     for (int i = 0; i < n_choices; ++i)
//     {
//         if (highlight == i + 1)
//         {
//             wattron(menu_win, A_REVERSE); // فعال‌سازی حالت برجسته
//             mvwprintw(menu_win, y, x, "%s", choices[i]);
//             wattroff(menu_win, A_REVERSE); // غیرفعال‌سازی حالت برجسته
//         }
//         else
//         {
//             mvwprintw(menu_win, y, x, "%s", choices[i]);
//         }
//         y++;
//     }
//     wrefresh(menu_win);
// }
