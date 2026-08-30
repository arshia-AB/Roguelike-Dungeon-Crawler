#include <ncurses.h>
#include <stdlib.h>
// #include "signup2.h"
// #include "signin.h"
#include "music.h"


#ifndef SETTING_H
#define SETTING_H
extern int rang;
extern int difficulty;


// توابع مربوط به منو
extern void print_menu(WINDOW *menu_win, int highlight, char **choices, int n_choices);

int setting()
{
    // music();
    // player_start();
    initscr(); 
    clear();
    noecho();
    curs_set(0);
    cbreak(); 
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

    int rows, cols;              
    getmaxyx(stdscr, rows, cols); 

   
    int menu_width = 30;
    int menu_height = 10;
    int startx = (cols - menu_width) / 2;  
    int starty = (rows - menu_height) / 2; 

   
    char *choices[] = {
        "LEVEL",
        "COLOR OF HERO",
        "MUSIC",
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
            attron(A_HORIZONTAL);
            mvprintw(2, startx - 10, "1.easy");
            mvprintw(2, startx, "2.medium");

            mvprintw(2, startx + 10, "3.hard");

            attroff(A_HORIZONTAL);

            difficulty = getch();
            move(2, 0);
            clrtoeol();
            if (difficulty == '1')
            {
                difficulty = 1;
                attron(COLOR_PAIR(2));
                mvprintw(2, startx - 10, "easy");
                attroff(COLOR_PAIR(2));
            }
            else if (difficulty == '2')
            {
                difficulty = 2;
                attron(COLOR_PAIR(2));

                mvprintw(2, startx, "medium");
                attroff(COLOR_PAIR(2));
            }
            else if (difficulty == '3')
            {
                difficulty = 5;
                attron(COLOR_PAIR(2));

                mvprintw(2, startx + 10, "hard");
                attroff(COLOR_PAIR(2));
            }
            else
            {
                mvprintw(2, startx + 10, "unvalid key");
            }
            refresh();
            getch();
            move(2, 0);
            clrtoeol();
            // char * choice ={"Easy","Medium","Hard"};
        }
        if (choice == 2)
        {
            clear();
            refresh();
            attron(A_HORIZONTAL);
            mvprintw(2, startx - 10, "1.red");
            mvprintw(2, startx, "2.green");

            mvprintw(2, startx + 10, "3.yellow");

            attroff(A_HORIZONTAL);

            rang = getch();
            move(2, 0);
            clrtoeol();
            if (rang == '1')
            {
                rang = 1;
                attron(COLOR_PAIR(1));
                mvprintw(2, startx - 10, "red");

                attroff(COLOR_PAIR(1));
            }
            else if (rang == '2')
            {
                rang = 2;

                attron(COLOR_PAIR(2));

                mvprintw(2, startx, "green");
                attroff(COLOR_PAIR(2));
            }
            else if (rang == '3')
            {
                rang = 3;

                attron(COLOR_PAIR(3));

                mvprintw(2, startx + 10, "yellow");

                attroff(COLOR_PAIR(3));
            }
            else
            {
                mvprintw(2, startx + 10, "unvalid key");
            }
            refresh();
            getch();
            move(2, 0);
            clrtoeol();
        }
        if (choice == 3)
        {
            clear();
            refresh();
            attron(A_HORIZONTAL);
            mvprintw(2, startx - 15, "1. music1");
            mvprintw(2, startx, "2. music2");

            mvprintw(2, startx + 15, "3. no music");

            attroff(A_HORIZONTAL);

            int a = getch();
            move(2, 0);
            clrtoeol();
            if (a == '1')
            {
                attron(COLOR_PAIR(2));
                mvprintw(2, startx - 15, "music1");
                attroff(COLOR_PAIR(2));
                play_music("music.mp3");
            }
            else if (a == '2')
            {
                attron(COLOR_PAIR(2));

                mvprintw(2, startx, "music2");
                attroff(COLOR_PAIR(2));
                play_music("music2.mp3");
            }
            else if (a == '3')
            {
                attron(COLOR_PAIR(2));

                mvprintw(2, startx + 15, "no music");
                attroff(COLOR_PAIR(2));
                Mix_CloseAudio();
                // SDL_Quit();
            }
            else
            {
                mvprintw(2, startx + 10, "unvalid key");
            }
            refresh();
            getch();
            move(2, 0);
            clrtoeol();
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

    endwin();
    return 0;
}

// چاپ منو
void print_menu(WINDOW *menu_win, int highlight, char **choices, int n_choices)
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
