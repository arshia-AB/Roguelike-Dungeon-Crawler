#include <ncurses.h>
#include <stdlib.h>
// #include "signup2.h"
// #include "signin.h"
#ifndef GAME_H
#define GAME_H
int daggercount;
int wandcount;
int arrowcount;
int swordcount;
int gun;
int electuarycount;
int electuary2count;
int electuaryuse;
int electuary2use;
int electuary3use;
int click;
int foodfasedused;
int foodalaused;
int foodjadoused;

int foodfasedcount;
int foodalacount;
int foodjadocount;
int electuary3count;
int damagezarib;
void print_menu(WINDOW *menu_win, int highlight, char **choices, int n_choices);

int menu2();
// توابع مربوط به منو

int menugame()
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
        "Music",
        "Food",
        "Electuery",
        "Weapons",
        "Resume game",
        "Save and exit"};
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
        if (choice == 2)
        {
            clear();
            refresh();
            attron(A_HORIZONTAL | COLOR_PAIR(1));
            mvprintw(2, startx - 10, "1.ala 🥗 %d", foodalacount);
            mvprintw(2, startx + 10, "2.magic 🍕 %d", foodjadocount);

            int food = getch();
            move(2, 0);
            clrtoeol();
            if (food == '1')
            {
                if (foodalacount > 0)
                {
                    damagezarib = 2;
                    foodalaused = 1;
                    foodalacount--;
                    mvprintw(2, startx - 10, "🥗 ala food used you have %d ala food(s)", foodalacount);
                }
                else if (foodalacount == 0)
                {
                    mvprintw(2, startx - 10, "Not enough amount");
                }
            }
            else if (food == '2')
            {
                if (foodjadocount > 0)
                {

                    click = 0;
                    foodjadoused = 1;
                    electuary2use = 1;
                    foodjadocount--;
                    mvprintw(2, startx - 10, "🍕 magic food used you have %d magic food(s)", foodjadocount);
                }
                else if (foodjadocount == 0)
                {
                    mvprintw(2, startx - 10, "Not enough amount");
                }
            }

            else
            {
                mvprintw(2, startx + 10, "unvalid key");
            }
            attroff(A_HORIZONTAL | COLOR_PAIR(1));

            getch();
            clear();
            refresh();
        }
        if (choice == 3)
        {
            clear();
            refresh();
            attron(A_HORIZONTAL | COLOR_PAIR(2));
            mvprintw(2, startx - 15, "💊 Health : %d", electuarycount);

            mvprintw(2, startx, "🍷 Speed : %d", electuary2count);

            mvprintw(2, startx + 15, "🍹 Damage : %d", electuary3count);

            int a = getch();
            move(2, 0);
            clrtoeol();
            if (a == '1')
            {
                if (electuarycount > 0)
                {
                    click = 0;
                    electuarycount--;
                    electuaryuse = 1;
                    mvprintw(2, startx - 15, "1.you used health electuary now you have  %d health electuary", electuarycount);
                }
                else if (electuarycount == 0)
                {
                    mvprintw(2, startx, "Not enough amount ");
                }
            }
            else if (a == '2')
            {
                if (electuary2count > 0)
                {
                    click = 0;

                    electuary2count--;
                    electuary2use = 1;

                    mvprintw(2, startx, "2.you used Speed electuary now you have  %d speed electuary", electuary2count);
                }
                else
                {
                    mvprintw(2, startx, "Not enough amount ");
                }
            }
            else if (a == '3')
            {
                if (electuary3count > 0)
                {
                    click = 0;
                    damagezarib = 2;
                    electuary3count--;
                    electuary3use = 1;

                    mvprintw(2, startx + 15, "3.you used damage electuary now you have  %d damage electuary", electuary3count);
                }
                else
                {
                    mvprintw(2, startx, "Not enough amount ");
                }
            }
            else
            {
                mvprintw(2, startx + 10, "unvalid key");
            }
            attroff(A_HORIZONTAL | COLOR_PAIR(2));

            refresh();
            getch();
            move(2, 0);
            clrtoeol();
        }
        if (choice == 4)
        {
            clear();
            refresh();
            attron(A_HORIZONTAL | COLOR_PAIR(2));

            mvprintw(2, startx - 50, "1.MACE 𓌈");
            mvprintw(4, startx - 50, "you have one by default");
            mvprintw(2, startx - 15, "2.Dagger 🔪");
            mvprintw(4, startx - 15, "Dagger count:%d", daggercount);

            mvprintw(2, startx + 5, "3.Magic wand 🪄");
            mvprintw(4, startx + 5, "Magic wand count:%d", wandcount);
            mvprintw(2, startx + 30, "4.Normal Arrow ➳");
            mvprintw(4, startx + 30, "Normal Arrow count:%d", arrowcount);

            mvprintw(2, startx + 65, "5.Sword 🗡️");
            if (swordcount == 1024)
            {
                mvprintw(4, startx + 65, "you have Sword ");
            }
            else
            {
                mvprintw(4, startx + 65, "you dont have Sword ");
            }

            int a = getch();
            // move(2, 0);
            // clrtoeol();
            if (a == '1')
            {
                clear();
                refresh();
                gun = 0;
                mvprintw(2, startx - 50, "1.MACE");
                mvprintw(4, startx - 50, "you have one by default");

                //     attroff(COLOR_PAIR(2));
            }
            else if (a == '2')
            {
                //     attron(COLOR_PAIR(2));
                clear();
                refresh();
                gun = 1;
                mvprintw(2, startx - 15, "2.Dagger 🔪");
                mvprintw(4, startx - 15, "Dagger count:%d", daggercount);
            }
            else if (a == '3')
            {
                clear();
                refresh();
                mvprintw(2, startx + 5, "3.Magic wand 🪄");
                mvprintw(4, startx + 5, "Magic wand count:%d", wandcount);
                gun = 2;
                //     attroff(COLOR_PAIR(2));
            }
            else if (a == '4')
            {
                clear();
                refresh();
                mvprintw(2, startx + 30, "4.Normal Arrow ➳");
                mvprintw(4, startx + 30, "Normal Arrow count:%d", arrowcount);
                gun = 3;
            }
            else if (a == '5')
            {
                clear();
                refresh();
                gun = 4;

                mvprintw(2, startx + 65, "5.Sword 🗡️");
                if (swordcount == 1024)
                {
                    mvprintw(4, startx + 65, "you have Sword ");
                }
                else
                {
                    mvprintw(4, startx + 65, "you dont have Sword ");
                }
            }

            else
            {
                clear();
                refresh();
                mvprintw(2, startx + 10, "unvalid key");
            }
            attroff(A_HORIZONTAL | COLOR_PAIR(2));

            getch();
            clear();
            refresh();
            // move(2, 0);
            // clrtoeol();
        }
        if (choice != 0)
        { // کاربر گزینه‌ای را انتخاب کرده است
            mvprintw(rows - 2, 0, "You chose option %d: %s", choice, choices[choice - 1]);
            refresh();
            if (choice == 5)
            { // اگر Exit انتخاب شد
                return 0;
                choice = 0;
            }

            if (choice == 6)
            { // اگر Exit انتخاب شد
                choice = 0;
                return 5;
            }
            choice = 0;
        }
    }

    endwin();
    // return 0;
}

#endif

// // چاپ منو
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
