#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>
#include <sys/stat.h>

#define MAX_USERS 100 
#define MAX_LENGTH 50 
#ifndef SCORE_H
#define SCORE_H
char usernames[100][50];

typedef struct
{
    char username[MAX_LENGTH];
    int gold;
    int score;
    int timeplayed;
    int gameplayed;
} PlayerData;


void extract_usernames(const char *filename, char usernames[][MAX_LENGTH], int *count)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        perror("خطا در باز کردن فایل");
        return;
    }

    char line[256];
    *count = 0;

    while (fgets(line, sizeof(line), file) && *count < MAX_USERS)
    {
        if (strstr(line, "Username:") == line)
        {
            sscanf(line, "Username: %s", usernames[*count]);
            (*count)++;
        }
    }

    fclose(file);
}


int read_player_data(const char *filename, PlayerData *player)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        return 0; 
    }

    char line[256];

    while (fgets(line, sizeof(line), file))
    {
        if (strstr(line, "Gold:") == line)
        {
            sscanf(line, "Gold: %d", &player->gold);
        }
        else if (strstr(line, "Score:") == line)
        {
            sscanf(line, "Score: %d", &player->score);
        }
        else if (strstr(line, "timeplayed:") == line)
        {
            sscanf(line, "timeplayed: %d", &player->timeplayed);
        }
        else if (strstr(line, "gameplayed:") == line)
        {
            sscanf(line, "gameplayed: %d", &player->gameplayed);
        }
    }

    fclose(file);
    return 1; 
}


int compare_scores(const void *a, const void *b)
{
    return ((PlayerData *)b)->score - ((PlayerData *)a)->score;
}

int scoreboard()
{
    char usernames[MAX_USERS][MAX_LENGTH];
    PlayerData players[MAX_USERS];
    int count = 0;

    // راه‌اندازی ncurses
    initscr();
    cbreak();
    noecho();
    start_color();
    scrollok(stdin, TRUE);
 
    init_pair(1, COLOR_RED, COLOR_BLACK);  
    init_pair(2, COLOR_GREEN, COLOR_BLACK); 
    init_pair(3, COLOR_BLUE, COLOR_BLACK);  
    init_pair(4, COLOR_WHITE, COLOR_BLACK); 

   
    extract_usernames("user_data.txt", usernames, &count);

    int validCount = 0; 

   
    for (int i = 0; i < count; i++)
    {
        char filename[MAX_LENGTH + 4];
        sprintf(filename, "%sp.txt", usernames[i]); 

        strcpy(players[validCount].username, usernames[i]); 

       
        if (read_player_data(filename, &players[validCount]))
        {
            validCount++;
        }
    }

    
    qsort(players, validCount, sizeof(PlayerData), compare_scores);

   
    mvprintw(0, 80, "📊 scoreboard 📊\n");

    for (int i = 0; i < validCount; i++)
    {
      
        int color_pair = 4; 
        if (i == 0)
        {
            color_pair = 1; 
        }
        else if (i == 1)
        {
            color_pair = 2; 
        }
        else if (i == 2)
        {
            color_pair = 3; 
        }

      

       
        attron(COLOR_PAIR(1));

        mvprintw(2, 130, "king 🥇");
        attroff(COLOR_PAIR(1));
        attron(COLOR_PAIR(2));

        mvprintw(5, 130, "goat🥈");
        attroff(COLOR_PAIR(2));
        attron(COLOR_PAIR(3));

        mvprintw(8, 130, "legend🥉");
        attroff(COLOR_PAIR(3));
        attron(COLOR_PAIR(color_pair));

        mvprintw(3 * i + 2, 0, "👤 %d username %s", i + 1, players[i].username);
        mvprintw(3 * i + 2, 25, "🏆  (Score): %d", players[i].score);
        mvprintw(3 * i + 2, 50, "💰  (Gold): %d", players[i].gold);
        mvprintw(3 * i + 2, 75, "⏳ (timeplayed): %d", players[i].timeplayed);
        mvprintw(3 * i + 2, 100, "🎮  (gameplayed): %d", players[i].gameplayed);

        
        attroff(COLOR_PAIR(color_pair));

        
        if (i < validCount - 1)
        {
            mvprintw(i + 6, 0, "\n");
        }
    }
    while (1)
    {
        int ch = getch(); 
        if (ch == 'q')
        { 
            break;
        }

       
        if (ch == KEY_DOWN)
        {
            wscrl(stdin, 1); 
        }
    
        if (ch == KEY_UP)
        {
            wscrl(stdin, -1); 
        }

        refresh(); 
    }
   
   clear();
    refresh();

    clear();
    refresh();
    endwin(); 

    return 0;
}
#endif