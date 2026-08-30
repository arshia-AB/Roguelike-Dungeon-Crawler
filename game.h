#include <ncurses.h>

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>
#include "menugame.h"
#include <string.h>
#include <sys/stat.h>
#define FOLDER_NAME "players"
int start_game(int a);
#ifndef setting_H
#define setting_H

int rang;
int difficulty = 1;
char usernames[100][50];
char username[50], password[50];
int tabaghe = 1;

typedef struct
{
    int x, y;
} Position;

typedef struct
{
    Position position;
    int width, height;
    int show;
} House;

typedef struct
{
    Position position;
    int energy;
    int health;
    int gold;
    int score;
    int finished;
    char name[50];
} Player;
void createFolderIfNotExists()
{
    struct stat st = {0};
    if (stat(FOLDER_NAME, &st) == -1)
    {
        mkdir(FOLDER_NAME, 0777); 
    }
}
int calculateTimeSinceLogin(int firstLoginTime)
{

    time_t now = time(NULL);                       
    double seconds = difftime(now, firstLoginTime); 

    int days = seconds / (60 * 60 * 24);
    int hours = ((int)seconds % (60 * 60 * 24)) / (60 * 60);
    int minutes = ((int)seconds % (60 * 60)) / 60;
    int secs = (int)seconds % 60;

    return secs;
}
void savePlayerText(Player *player, int a, char *username, time_t firstlogin)
{
    FILE *file = fopen("players.txt", "a"); 
    if (file == NULL)
    {
        perror("خطا در باز کردن فایل!");
        return;
    }
    fprintf(file, "%s %d %d %d %d\n", username, player->score, player->gold, player->health, calculateTimeSinceLogin(firstlogin));

    fclose(file);
}
int gold;
int score;
int timeplayed;
int finished;

void loadPlayer(Player *player)
{
    char filename[60];
    sprintf(filename, "%sp.txt", usernames[69]);

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        
        player->gold = 0;
        player->score = 0;
        return;
    }

    fscanf(file, "Gold: %d\nScore: %d\ntimeplayed: %d\ngameplayed: %d\n", &gold, &score, &timeplayed, &finished);
    fclose(file);
}


void savePlayer(Player *player, time_t firstlogin)
{
    char filename[60];
    sprintf(filename, "%sp.txt", usernames[69]);

    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("خطا در ذخیره اطلاعات!\n");
        return;
    }
    fscanf(file, "Gold: %d\nScore: %d", &gold, &score);

    fprintf(file, "Gold: %d\nScore: %d\ntimeplayed: %d\ngameplayed: %d\n", player->gold + gold, player->score + score, calculateTimeSinceLogin(firstlogin) + timeplayed, player->finished + finished);
    fclose(file);
}

// void saveGame(Player player, House *houses[], int numberOfHouses)
// {
//     FILE *file;

//     // ذخیره‌سازی وضعیت بازیکن
//     file = fopen("game_state.txt", "w");
//     if (file == NULL)
//     {
//         perror("Error opening file for saving player state");
//         return;
//     }
//     fprintf(file, "%d %d\n", player.energy, player.health);
//     fclose(file);

//     // ذخیره‌سازی اطلاعات خانه‌ها
//     file = fopen("houses.txt", "w");
//     if (file == NULL)
//     {
//         perror("Error opening file for saving houses");
//         return;
//     }

//     for (int i = 0; i < numberOfHouses; i++)
//     {
//         fprintf(file, "%d %d %d %d\n", houses[i]->position.x, houses[i]->position.y,
//                 houses[i]->width, houses[i]->height);
//     }
//     fclose(file);

//     printf("Game saved successfully!\n");
// }

// void loadGame(Player *player, House *houses[], int *numberOfHouses, int maxWidth, int maxHeight)
// {
//     FILE *file;

//     // بارگذاری وضعیت بازیکن
//     file = fopen("game_state.txt", "r");
//     if (file == NULL)
//     {
//         perror("Error opening file for loading player state");
//         return;
//     }

//     fscanf(file, "%d %d\n", &player->energy, &player->health);
//     fclose(file);

//     // بارگذاری اطلاعات خانه‌ها
//     file = fopen("houses.txt", "r");
//     if (file == NULL)
//     {
//         perror("Error opening file for loading houses");
//         return;
//     }

//     int i = 0;
//     while (fscanf(file, "%d %d %d %d\n", &houses[i]->position.x, &houses[i]->position.y,
//                   &houses[i]->width, &houses[i]->height) != EOF)
//     {
//         i++;
//     }
//     *numberOfHouses = i; // تعداد خانه‌ها را به‌روزرسانی می‌کنیم
//     fclose(file);

//     printf("Game loaded successfully!\n");
// }
void drawBorder(int maxWidth, int maxHeight)
{
    int x, y;

    for (x = 0; x < maxWidth; x++)
    {
        mvprintw(0, x, "$");
    }

    for (x = 0; x < maxWidth; x++)
    {
        mvprintw(maxHeight - 1, x, "$");
    }

    // رسم سمت چپ و راست صفحه
    for (y = 1; y < maxHeight - 1; y++)
    {
        mvprintw(y, 0, "$");
        mvprintw(y, maxWidth - 1, "$");
    }
}
int sotoonposition[50][2];
void drawsotoon(House *house, int isotoon)
{
    attron(A_BOLD | COLOR_PAIR(4));

    sotoonposition[isotoon][0] = house->position.y + (house->height / 4);
    sotoonposition[isotoon][1] = house->position.x + (house->width / 3) + 2;

    mvaddch(sotoonposition[isotoon][0], sotoonposition[isotoon][1], 'O');
    attroff(A_BOLD | COLOR_PAIR(4));
}
int rapleposition[50][2];

void drawraple(House *house, int iraple)
{
    if (iraple == 2 && tabaghe <= 3)
    {

        attron(A_BOLD | COLOR_PAIR(2));

        rapleposition[iraple][0] = house->position.y + (house->height - 3);
        rapleposition[iraple][1] = house->position.x + (house->width) - 1;

        mvaddch(rapleposition[iraple][0], rapleposition[iraple][1], '<');
        attroff(A_BOLD | COLOR_PAIR(2));
    }
}
int panjereposition[50][2];
void drawpanjere(House *house, int ipanjere)
{
    if (ipanjere % 4 == 0)
    {
        attron(A_BOLD | COLOR_PAIR(3));

        panjereposition[ipanjere][0] = house->position.y + (house->height) - 1;
        panjereposition[ipanjere][1] = house->position.x + house->width - 4;

        mvaddch(panjereposition[ipanjere][0], panjereposition[ipanjere][1], '=');
        attroff(A_BOLD | COLOR_PAIR(3));
    }
    // else if (ipanjere % 3 == 1)
    // {
    //     attron(A_BOLD | COLOR_PAIR(3));

    //     panjereposition[ipanjere][0] = house->position.y + (house->height / 4);
    //     panjereposition[ipanjere][1] = house->position.x;

    //     mvaddch(panjereposition[ipanjere][0], panjereposition[ipanjere][1], '=');
    //     attroff(A_BOLD | COLOR_PAIR(3));
    // }
    // else if (ipanjere % 3 == 2)
    // {
    //     attron(A_BOLD | COLOR_PAIR(3));

    //     panjereposition[ipanjere][0] = house->position.y + (house->height) - 2;
    //     panjereposition[ipanjere][1] = house->position.x;

    //     mvaddch(panjereposition[ipanjere][0], panjereposition[ipanjere][1], '=');
    //     attroff(A_BOLD | COLOR_PAIR(3));
    // }
}

int meghdar_alert;

int alert(int a, Player *player)
{
    attron(A_BOLD);
    if (a == 1)
    {
        mvprintw(2, 12, "You ate food! Health increased to %d. 🍔", player->health);
    }
    if (a == 2)
    {
        mvprintw(2, 12, "You touched a trap! Health decreased to %d. 🪤", player->health);
    }
    if (a == 3)
    {
        mvprintw(2, 12, "your energy is low you cant run till your energy reach at least 5 🪫");
    }
    if (a == 4)
    {
        mvprintw(2, 12, "you achieve gold 🪙");
    }
    if (a == 5)
    {
        mvprintw(2, 12, "you achieve black gold 💰");
    }
    if (a == 6)
    {
        mvprintw(2, 12, "you have daggers now 🔪");
    }
    if (a == 7)
    {
        mvprintw(2, 12, "you have magic wands now 🪄");
    }
    if (a == 8)
    {
        mvprintw(2, 12, "you have normal arrows  now ➳");
    }
    if (a == 9)
    {
        mvprintw(2, 12, "you have swords now 🗡️");
    }
    if (a == 10)
    {
        mvprintw(2, 12, "you have electuary for health now 💊");
    }
    if (a == 11)
    {
        mvprintw(2, 12, "you have electuary for speed now 🍷");
    }
    if (a == 12)
    {
        mvprintw(2, 12, "you have electuary for damage now 🍹");
    }
    if (a == 13)
    {
        attron(COLOR_PAIR(1));
        mvprintw(2, 12, "you ate fased food  :(");
        attron(COLOR_PAIR(1));
    }
    if (a == 14)
    {
        mvprintw(2, 12, "you ate ala food 🥗");
    }
    if (a == 15)
    {
        mvprintw(2, 12, "you ate magic food 🍕");
    }
    if (a == 16)
    {
        mvprintw(2, 12, "your health is full you saved food 🍔");
    }
    if (a == 17)
    {
        attron(COLOR_PAIR(2));
        mvprintw(3, 12, "Deamon dead");
        attron(COLOR_PAIR(2));
    }
    if (a == 18)
    {
        attron(COLOR_PAIR(1));
        mvprintw(2, 12, "player damaged by deamon monster , health decresed!");
        attron(COLOR_PAIR(1));
    }
    if (a == 19)
    {
        mvprintw(4, 12, "Deamon health decreased to  by mace!");
    }
    if (a == 20)
    {
        attron(COLOR_PAIR(2));
        mvprintw(3, 12, "Fire Breathing Monster dead");
        attron(COLOR_PAIR(2));
    }
    if (a == 21)
    {
        attron(COLOR_PAIR(1));
        mvprintw(2, 12, "player damaged by Fire Breathing Monster , health decresed!");
        attron(COLOR_PAIR(1));
    }
    if (a == 22)
    {
        attron(COLOR_PAIR(2));
        mvprintw(3, 12, "Giant  dead");
        attron(COLOR_PAIR(2));
    }
    if (a == 23)
    {
        attron(COLOR_PAIR(1));
        mvprintw(2, 12, "player damaged by giant , health decresed!");
        attron(COLOR_PAIR(1));
    }
    if (a == 24)
    {
        attron(COLOR_PAIR(2));
        mvprintw(3, 12, "Snake dead");
        attron(COLOR_PAIR(2));
    }
    if (a == 25)
    {
        attron(COLOR_PAIR(2));
        mvprintw(3, 12, "Snake dead");
        attron(COLOR_PAIR(2));
    }
    if (a == 26)
    {
        attron(COLOR_PAIR(1));
        mvprintw(2, 12, "player damaged by Snake , health decresed!");
        attron(COLOR_PAIR(1));
    }
    if (a == 27)
    {
        attron(COLOR_PAIR(2));
        mvprintw(3, 12, "Undeed dead");
        attron(COLOR_PAIR(2));
    }
    if (a == 28)
    {
        attron(COLOR_PAIR(1));
        mvprintw(2, 12, "player damaged by Undeed , health decresed!");
        attron(COLOR_PAIR(1));
    }
    if (a == 29)
    {
        mvprintw(2, 12, "New room revealed!");
    }

    attroff(A_BOLD);
}
int meghdar_alert2;
int deamonhealth = 5;
int firebreathehealth = 10;
int gianthealth = 15;
int snakehealth = 20;
int undeedhealth = 30;
int alert2(int a)
{
    attron(A_ITALIC);
    if (a == 1)
    {
        mvprintw(4, 12, "Deamon health decreased to %d!", deamonhealth);
    }
    if (a == 2)
    {
        mvprintw(4, 12, "Fire Breathing Monster health decreased to %d!", firebreathehealth);
    }
    if (a == 3)
    {
        mvprintw(4, 12, "Giant health decreased to %d!", gianthealth);
    }
    if (a == 4)
    {
        mvprintw(4, 12, "Snake health decreased to %d!", snakehealth);
    }
    if (a == 5)
    {
        mvprintw(4, 12, "Undeed health decreased to %d!", undeedhealth);
    }
    attroff(A_ITALIC);
}
int checkCollision(House *newHouse, House *houses[], int numHouses, int maxWidth, int maxHeight)
{
    for (int i = 0; i < numHouses; i++)
    {
        if (newHouse == houses[i])
            continue;
        if (newHouse->position.x < houses[i]->position.x + houses[i]->width &&
            newHouse->position.x + newHouse->width > houses[i]->position.x &&
            newHouse->position.y < houses[i]->position.y + houses[i]->height &&
            newHouse->position.y + newHouse->height > houses[i]->position.y)
        {
            return 1;
        }
    }
    if (newHouse->position.x + newHouse->width >= maxWidth ||
        newHouse->position.y + newHouse->height >= maxHeight ||
        newHouse->position.x <= 0 || newHouse->position.y <= 0)
    {
        return 1;
    }
    return 0;
}

House *createHouse(int maxWidth, int maxHeight, House *houses[], int numHouses)
{
    const int margin = 5;
    House *newHouse = malloc(sizeof(House));
    if (!newHouse)
        return NULL;

    newHouse->width = rand() % 12 + 17;
    newHouse->height = rand() % 7 + 5;

    int maxAttempts = 1000, attempts = 0;
    do
    {
        newHouse->position.x = margin + rand() % (maxWidth - newHouse->width - 2 * margin);
        newHouse->position.y = margin + rand() % (maxHeight - newHouse->height - 2 * margin);
        attempts++;
        if (attempts > maxAttempts)
        {
            free(newHouse);
            return NULL;
        }
    } while (checkCollision(newHouse, houses, numHouses, maxWidth, maxHeight));

    return newHouse;
}

void redolasthouse(House *houses[], int numHouses)
{
    int y = houses[numHouses - 1]->position.y;
    for (int x = houses[numHouses - 1]->position.x; x <= houses[numHouses - 1]->position.x + houses[numHouses - 1]->width; x++)
    {
        if (mvinch(y - 1, x) == ' ' || mvinch(y - 1, x) == '#')
        {
            mvprintw(y, x, "+");
            break;
        }
        if (mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
        {
            mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
        }
    }
}
// تابع برای بررسی تداخل خانه‌ها
// int checkCollision(House *newHouse, House *houses[], int numHouses, int maxWidth, int maxHeight)
// {
//     for (int i = 0; i < numHouses; i++)
//     {
//         if (newHouse == houses[i])
//             continue;
//         if ((newHouse->position.x < houses[i]->position.x + houses[i]->width && newHouse->position.x + newHouse->width > houses[i]->position.x - 11 &&
//              newHouse->position.y < houses[i]->position.y + houses[i]->height &&
//              newHouse->position.y + newHouse->height > houses[i]->position.y) ||
//             (newHouse->position.x > houses[i]->position.x && newHouse->position.x < houses[i]->position.x + houses[i]->width + 11) || (newHouse->position.y > houses[i]->position.y && newHouse->position.y < houses[i]->position.y + houses[i]->height + 3))
//         {
//             return 1;
//         }
//     }
//     if (newHouse->position.x + newHouse->width > maxWidth - 3 || newHouse->position.y + newHouse->height > maxHeight - 3 || newHouse->position.x < 3 || newHouse->position.y < 3)
//     {
//         return 1;
//     }
//     return 0;
// }

// // تابع برای ایجاد خانه
// House *createHouse(int maxWidth, int maxHeight, House *houses[], int numHouses)
// {
//     const int margin = 5; // فاصله از حاشیه صفحه
//     House *newHouse = malloc(sizeof(House));

//     // تنظیم ابعاد خانه
//     newHouse->width = rand() % 12 + 17;
//     newHouse->height = rand() % 7 + 5;

//     // تنظیم موقعیت تصادفی با فاصله از حاشیه
//     newHouse->position.x = margin + rand() % (maxWidth - newHouse->width - 2 * margin);
//     newHouse->position.y = margin + rand() % (maxHeight - newHouse->height - 2 * margin);

//     // چک کردن تداخل با خانه‌های قبلی
//     while (checkCollision(newHouse, houses, numHouses, maxWidth, maxHeight))
//     {
//         newHouse->position.x = margin + rand() % (maxWidth - newHouse->width - 2 * margin);
//         newHouse->position.y = margin + rand() % (maxHeight - newHouse->height - 2 * margin);
//     }

//     return newHouse;
// }
// int redolasthouse(House *houses[], int numHouses)
// {
//     int y = houses[numHouses - 1]->position.y;
//     for (int x = houses[numHouses - 1]->position.x; x <= houses[numHouses - 1]->position.x + houses[numHouses - 1]->width; x++)
//     {
//         if (x == houses[numHouses - 1]->position.x && mvinch(y - 1, x) == ' ' == '#')
//         {

//             mvprintw(houses[numHouses - 1]->position.y, x, "+");
//             mvprintw(houses[numHouses - 1]->position.y, x + 1, "+");
//         }
//         else if (x == houses[numHouses - 1]->position.x + houses[numHouses - 1]->width && mvinch(y - 1, x) == ' ' == '#')
//         {

//             mvprintw(houses[numHouses - 1]->position.y, x, "+");
//             mvprintw(houses[numHouses - 1]->position.y, x - 1, "+");
//         }
//         else if (mvinch(y - 1, x) == ' ' == '#')
//         {
//             mvprintw(houses[numHouses - 1]->position.y, x, "+");
//         }
//         if (x == houses[numHouses - 1]->position.x && mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
//         {

//             mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
//             mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x + 1, "+");
//         }
//         else if (x == houses[numHouses - 1]->position.x + houses[numHouses - 1]->width && mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
//         {

//             mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
//             mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x - 1, "+");
//         }
//         else if (mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
//         {
//             mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
//         }
//     }
// }
int tirlivechap;
int drawtirlivechap(Player *player)
{
    for (size_t j = 0; j < 6; j++)
    {
        mvprintw(player->position.y, player->position.x - j, "<");
        refresh();

        napms(60);
        mvprintw(player->position.y, player->position.x - j, " "); // پاک کردن رد تیر
    }
    tirlivechap = 0;
}
int tirliverast;
int drawtirliverast(Player *player)
{
    for (size_t j = 0; j < 6; j++)
    {
        mvprintw(player->position.y, player->position.x + j, ">");
        refresh();

        napms(60);
        mvprintw(player->position.y, player->position.x + j, " "); // پاک کردن رد تیر
    }
    tirliverast = 0;
}
int tirlivepaeen;
int drawtirlivepaeen(Player *player)
{
    for (size_t j = 0; j < 6; j++)
    {
        refresh();
        mvprintw(player->position.y + j, player->position.x, "↓");

        napms(60);
        mvprintw(player->position.y + j, player->position.x, " "); // پاک کردن رد تیر
    }
    tirlivepaeen = 0;
}
int tirlivebala;
int drawtirlivebala(Player *player)
{
    for (size_t j = 0; j < 6; j++)
    {
        mvprintw(player->position.y - j, player->position.x, "↑");
        refresh();

        napms(60);
        mvprintw(player->position.y - j, player->position.x, " "); // پاک کردن رد تیر
    }
    tirlivebala = 0;
}
/*monsters*/
char monsterposition[1000][1000];
int hayoolapositions[50][2];
int hayoolapositionscopy[50][2];
int mvhayoola = 0;

void drawmonster(House *house, int imonster, int rand) // 4
{
    if (imonster == 0)
    {

        if ((hayoolapositions[imonster][0] == -1) && (hayoolapositions[imonster][1] == -1))
        {
            mvaddch(hayoolapositionscopy[imonster][0], hayoolapositionscopy[imonster][1], '.');
        }
        else
        {
            if (mvhayoola == 0)
            {

                monsterposition[house->position.y + (house->height) / (rand % 2 + 1) - 2][house->position.x + rand % (house->width - 1) + 1] = 'D';
                hayoolapositions[imonster][0] = house->position.y + (house->height) / (rand % 2 + 1) - 2;
                hayoolapositions[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
                hayoolapositionscopy[imonster][0] = house->position.y + (house->height) / (rand % 2 + 1) - 2;
                hayoolapositionscopy[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
            }
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(hayoolapositions[imonster][0], hayoolapositions[imonster][1], "D"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
    if (imonster == 1)
    {

        if ((hayoolapositions[imonster][0] == -1) && (hayoolapositions[imonster][1] == -1))
        {
            mvaddch(hayoolapositionscopy[imonster][0], hayoolapositionscopy[imonster][1], '.');
        }
        else
        {
            if (mvhayoola == 0)
            {

                monsterposition[house->position.y + (house->height) - 2][house->position.x + rand % (house->width - 1) + 1] = 'F';
                hayoolapositions[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositions[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
                hayoolapositionscopy[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositionscopy[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
            }
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(hayoolapositions[imonster][0], hayoolapositions[imonster][1], "F"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
    if (imonster == 2)
    {

        if ((hayoolapositions[imonster][0] == -1) && (hayoolapositions[imonster][1] == -1))
        {
            mvaddch(hayoolapositionscopy[imonster][0], hayoolapositionscopy[imonster][1], '.');
        }
        else
        {
            monsterposition[house->position.y + (house->height) - 2][house->position.x + rand % (house->width - 1) + 1] = 'G';
            if (mvhayoola == 0)
            {

                hayoolapositions[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositions[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
                hayoolapositionscopy[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositionscopy[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
            }
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(hayoolapositions[imonster][0], hayoolapositions[imonster][1], "G"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
    if (imonster == 3)
    {

        if ((hayoolapositions[imonster][0] == -1) && (hayoolapositions[imonster][1] == -1))
        {
            mvaddch(hayoolapositionscopy[imonster][0], hayoolapositionscopy[imonster][1], '.');
        }
        else
        {
            if (mvhayoola == 0)
            {

                monsterposition[house->position.y + (house->height) - 2][house->position.x + rand % (house->width - 1) + 1] = 'S';
                hayoolapositions[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositions[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
                hayoolapositionscopy[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositionscopy[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
            }
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(hayoolapositions[imonster][0], hayoolapositions[imonster][1], "S"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
    if (imonster == 4)
    {

        if ((hayoolapositions[imonster][0] == -1) && (hayoolapositions[imonster][1] == -1))
        {
            mvaddch(hayoolapositionscopy[imonster][0], hayoolapositionscopy[imonster][1], '.');
        }
        else
        {
            if (mvhayoola == 0)
            {

                monsterposition[house->position.y + (house->height) - 2][house->position.x + rand % (house->width - 1) + 1] = 'U';
                hayoolapositions[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositions[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
                hayoolapositionscopy[imonster][0] = house->position.y + (house->height) - 2;
                hayoolapositionscopy[imonster][1] = house->position.x + rand % (house->width - 1) + 1;
            }
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(hayoolapositions[imonster][0], hayoolapositions[imonster][1], "U"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
}
int daggeroftade[1000][2];
int wandoftade[1000][2];
int arrowoftade[1000][2];

int k = 0;
int W = 0;
int ar = 0;

void drawdaggeroftade(int daggeroftade[][2])
{
    for (size_t i = 0; i < k; i++)
    {

        mvprintw(daggeroftade[i][0], daggeroftade[i][1], "🔪");
    }
}
void drawandoftade(int wandoftade[][2])
{
    for (size_t i = 0; i < W; i++)
    {

        mvprintw(wandoftade[i][0], wandoftade[i][1], "🪄");
    }
}
void drawarrowoftade(int arrowoftade[][2])
{
    for (size_t i = 0; i < ar; i++)
    {

        mvprintw(arrowoftade[i][0], arrowoftade[i][1], "➳");
    }
}
/*food o ina*/
int foodpositions[50][2];
int foodpositionscopy[50][2];

extern int foodfasedcount;
extern int foodalacount;
extern int foodjadocount;
extern int foodfasedused;
extern int foodalaused;
extern int foodjadoused;

int ifood;
void drawfood(House *house, int ifood, int rand)
{
    if (ifood % 4 == 1)
    {

        if ((foodpositions[ifood][0] == -1) && (foodpositions[ifood][1] == -1))
        {
            mvaddch(foodpositionscopy[ifood][0], foodpositionscopy[ifood][1], '.');
        }
        else
        {
            foodpositions[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositions[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            foodpositionscopy[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositionscopy[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            // ifood++;
            mvprintw(foodpositions[ifood][0], foodpositions[ifood][1], "🍔"); // mamooli
        }
    }
    if (ifood % 8 == 2)
    {

        if ((foodpositions[ifood][0] == -1) && (foodpositions[ifood][1] == -1))
        {
            mvaddch(foodpositionscopy[ifood][0], foodpositionscopy[ifood][1], '.');
        }
        else
        {
            foodpositions[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositions[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            foodpositionscopy[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositionscopy[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            // ifood++;
            mvprintw(foodpositions[ifood][0], foodpositions[ifood][1], "🍔"); // fased
        }
    }
    if (ifood % 8 == 3)
    {

        if ((foodpositions[ifood][0] == -1) && (foodpositions[ifood][1] == -1))
        {
            mvaddch(foodpositionscopy[ifood][0], foodpositionscopy[ifood][1], '.');
        }
        else
        {
            foodpositions[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositions[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            foodpositionscopy[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositionscopy[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            // ifood++;
            mvprintw(foodpositions[ifood][0], foodpositions[ifood][1], "🥗"); // ala
        }
    }
    if (ifood % 8 == 4)
    {

        if ((foodpositions[ifood][0] == -1) && (foodpositions[ifood][1] == -1))
        {
            mvaddch(foodpositionscopy[ifood][0], foodpositionscopy[ifood][1], '.');
        }
        else
        {
            foodpositions[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositions[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            foodpositionscopy[ifood][0] = house->position.y + (house->height - 3) + rand % 2;
            foodpositionscopy[ifood][1] = house->position.x + (house->width - 4) - rand % 2;
            // ifood++;
            mvprintw(foodpositions[ifood][0], foodpositions[ifood][1], "🍕"); // magic
        }
    }
}

int goldposition[50][2];
int goldpositioncopy[50][2];
int Goldposition[50][2];
int Goldpositioncopy[50][2];
int igold;
void drawgold(House *house, int igold)
{
    if ((goldposition[igold][0] == -1) && (goldposition[igold][1] == -1))
    {
        mvaddch(goldpositioncopy[igold][0], goldpositioncopy[igold][1], '.');
    }
    else
    {
        goldposition[igold][0] = house->position.y + (house->height / 4);
        goldposition[igold][1] = house->position.x + (house->width - 4);
        goldpositioncopy[igold][0] = house->position.y + (house->height / 4);
        goldpositioncopy[igold][1] = house->position.x + (house->width - 4);
        // ifood++;
        attron(COLOR_PAIR(3));
        mvprintw(goldposition[igold][0], goldposition[igold][1], "🪙"); //\U0001F354 emojy for food
        attroff(COLOR_PAIR(3));
    }
    if ((igold + 1) % 5 == 0)
    {

        if (Goldposition[igold][0] == -1 && Goldposition[igold][1] == -1)
        {
            mvaddch(Goldpositioncopy[igold][0], Goldpositioncopy[igold][1], '.');
        }

        else

        {
            attron(COLOR_PAIR(5));

            Goldposition[igold][0] = house->position.y + (house->height / 2);
            Goldposition[igold][1] = house->position.x + (house->width / 2);
            Goldpositioncopy[igold][0] = house->position.y + (house->height / 2);
            Goldpositioncopy[igold][1] = house->position.x + (house->width / 2);
            // ifood++;
            mvprintw(Goldposition[igold][0], Goldposition[igold][1], "💰");
            attroff(COLOR_PAIR(5));
        }
    }
}
/*for electuary*/
int electuary[50][2]; /*HEALTH*/
int electuarycopy[50][2];
int electuary2[50][2]; /*SPEED*/
int electuary2copy[50][2];
int electuary3[50][2]; /*DAMAGE*/
int electuary3copy[50][2];
int i;
extern int electuarycount;
extern int electuary2count;
extern int electuary3count;
extern int electuaryuse;
extern int electuary2use;
extern int electuary3use;
extern int damagezarib = 1;

void drawelectuary(House *house, int i, int rand)
{

    if (i % 6 == 2)
    {
        if ((electuary[i][0] == -1) && (electuary[i][1] == -1))
        {
            mvaddch(electuarycopy[i][0], electuarycopy[i][1], '.');
        }
        else
        {
            electuary[i][0] = house->position.y + (house->height / 6);
            electuary[i][1] = house->position.x + (house->width - 5) + rand % 2;
            electuarycopy[i][0] = house->position.y + (house->height / 6);
            electuarycopy[i][1] = house->position.x + (house->width - 5) + rand % 2;
            // ifood++;

            mvprintw(electuary[i][0], electuary[i][1], "💊"); //\U0001F364 emojy for food
        }
    }
    if ((i) % 6 == 1)
    {

        if (electuary2[i][0] == -1 && electuary2[i][1] == -1)
        {
            mvaddch(electuary2copy[i][0], electuary2copy[i][1], '.');
        }

        else

        {

            electuary2[i][0] = house->position.y + (house->height / 3) + rand % 3;
            electuary2[i][1] = house->position.x + (house->width / 4) + rand % 2 + 1;
            electuary2copy[i][0] = house->position.y + (house->height / 3) + rand % 3;
            electuary2copy[i][1] = house->position.x + (house->width / 4) + rand % 2 + 1;
            // ifood++;
            mvprintw(electuary2[i][0], electuary2[i][1], "🍷");
        }
    }
    if ((i) % 6 == 4)
    {

        if (electuary3[i][0] == -1 && electuary3[i][1] == -1)
        {
            mvaddch(electuary3copy[i][0], electuary3copy[i][1], '.');
        }

        else

        {

            electuary3[i][0] = house->position.y + (house->height / 2) - 1;
            electuary3[i][1] = house->position.x + (house->width / 4) + 1;
            electuary3copy[i][0] = house->position.y + (house->height / 2) - 1;
            electuary3copy[i][1] = house->position.x + (house->width / 4) + 1;
            // ifood++;
            mvprintw(electuary3[i][0], electuary3[i][1], "🍹");
        }
    }
}
/*for weapons*/
int daggerposition[50][2];
int daggerpositioncopy[50][2];
extern int daggercount;
int weaponnumber;
void drawdagger(House *house, int igun, int rand) // weapon number : 1
{
    if (igun == 3)
    {

        if ((daggerposition[igun][0] == -1) && (daggerposition[igun][1] == -1))
        {
            mvaddch(daggerpositioncopy[igun][0], daggerpositioncopy[igun][1], '.');
        }
        else
        {

            daggerposition[igun][0] = house->position.y + (house->height) - rand % 3 - 2;
            daggerposition[igun][1] = house->position.x + (house->width) / 2 - rand % 3 - 1;
            daggerpositioncopy[igun][0] = house->position.y + (house->height) - rand % 3 - 2;
            daggerpositioncopy[igun][1] = house->position.x + (house->width) / 2 - rand % 3 - 1;
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(daggerposition[igun][0], daggerposition[igun][1], "🔪"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
}
int Wandpositions[50][2];
int Wandpositioncopy[50][2];
extern int wandcount;
void drawwand(House *house, int igwand, int rand) // 2
{
    if (igwand == 2)
    {

        if ((Wandpositions[igwand][0] == -1) && (Wandpositions[igwand][1] == -1))
        {
            mvaddch(Wandpositioncopy[igwand][0], Wandpositioncopy[igwand][1], '.');
        }
        else
        {

            Wandpositions[igwand][0] = house->position.y + rand % (house->height - 2) + 1;
            Wandpositions[igwand][1] = house->position.x + rand % (house->width - 2) + 1;
            Wandpositioncopy[igwand][0] = house->position.y + rand % (house->height - 2) + 1;
            Wandpositioncopy[igwand][1] = house->position.x + rand % (house->width - 2) + 1;
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(Wandpositions[igwand][0], Wandpositions[igwand][1], "🪄"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
}
int arrowpositions[50][2];
int arrowpositioncopy[50][2];
extern int arrowcount;
void drawarrow(House *house, int iarrow, int rand) // 3
{
    if ((arrowpositions[iarrow][0] == -1) && (arrowpositions[iarrow][1] == -1))
    {
        mvaddch(arrowpositioncopy[iarrow][0], arrowpositioncopy[iarrow][1], '.');
    }
    else
    {

        arrowpositions[iarrow][0] = house->position.y + (house->height) / (rand % 3 + 2);
        arrowpositions[iarrow][1] = house->position.x + rand % (house->width - 4) + 1;
        arrowpositioncopy[iarrow][0] = house->position.y + (house->height) / (rand % 3 + 2);
        arrowpositioncopy[iarrow][1] = house->position.x + rand % (house->width - 4) + 1;
        // ifood++;
        attron(COLOR_PAIR(3));
        mvprintw(arrowpositions[iarrow][0], arrowpositions[iarrow][1], "➳"); //\U0001F354 emojy for food
        attroff(COLOR_PAIR(3));
    }
}
int swordpositions[50][2];
int swordpositioncopy[50][2];
extern int swordcount;
void drawsword(House *house, int iarrow, int rand) // 4
{
    if (iarrow == 5)
    {

        if ((swordpositions[iarrow][0] == -1) && (swordpositions[iarrow][1] == -1))
        {
            mvaddch(swordpositioncopy[iarrow][0], swordpositioncopy[iarrow][1], '.');
        }
        else
        {

            swordpositions[iarrow][0] = house->position.y + (house->height) / (rand % 5 + 2);
            swordpositions[iarrow][1] = house->position.x + rand % (house->width - 4) + 3;
            swordpositioncopy[iarrow][0] = house->position.y + (house->height) / (rand % 5 + 2);
            swordpositioncopy[iarrow][1] = house->position.x + rand % (house->width - 4) + 3;
            // ifood++;
            attron(COLOR_PAIR(3));
            mvprintw(swordpositions[iarrow][0], swordpositions[iarrow][1], "🗡️"); //\U0001F354 emojy for food
            attroff(COLOR_PAIR(3));
        }
    }
}

int trapposition[50][2];
int trappositioncopy[50][2];

void trap(House *house, int itrap)
{
    if (trapposition[itrap][0] == -1 && trapposition[itrap][1] == -1)
    {
        mvaddch(trappositioncopy[itrap][0], trappositioncopy[itrap][1], 'T');
    }
    else
    {
        trapposition[itrap][0] = house->position.y + (house->height / 2);
        trapposition[itrap][1] = house->position.x + (house->width - 3);
        trappositioncopy[itrap][0] = house->position.y + (house->height / 2);
        trappositioncopy[itrap][1] = house->position.x + (house->width - 3);

        mvaddch(trapposition[itrap][0], trapposition[itrap][1], '.');
    }
}
void removefood(int y, int x)
{

    mvaddch(y, x, '.');
}
// تابع برای رسم خانه
void revealcorridor(Player *player, int corridor[1000][1000])
{
    if (corridor[player->position.y][player->position.x + 1] == 1)
    {
        mvprintw(player->position.y, player->position.x + 1, "#");
        corridor[player->position.y][player->position.x + 1] = 10;
    }
    if (corridor[player->position.y][player->position.x - 1] == 1)
    {
        mvprintw(player->position.y, player->position.x - 1, "#");
        corridor[player->position.y][player->position.x - 1] = 10;
    }
    if (corridor[player->position.y + 1][player->position.x] == 1)
    {
        mvprintw(player->position.y + 1, player->position.x, "#");
        corridor[player->position.y + 1][player->position.x] = 10;
    }
    if (corridor[player->position.y - 1][player->position.x] == 1)
    {
        mvprintw(player->position.y - 1, player->position.x + 1, "#");
        corridor[player->position.y - 1][player->position.x] = 10;
    }
    for (size_t i = 0; i < 1000; i++)
    {
        for (size_t j = 0; j < 1000; j++)
        {
            if (corridor[i][j] == 10)
            {
                mvprintw(i, j, "#");
            }
        }
    }
}
void revealmap(Player *player, House *house, int i, int numhouses)
{
    int x, y;

    // رسم دیوارهای بالا و پایین
    for (x = house->position.x; x < house->position.x + house->width; x++)
    {

        mvprintw(house->position.y, x, "-");                     // بالا
        mvprintw(house->position.y + house->height - 1, x, "-"); // پایین
    }

    // رسم دیوارهای کناری و داخل خانه
    for (y = house->position.y + 1; y < house->position.y + house->height - 1; y++)
    {
        mvprintw(y, house->position.x, "|");                    // چپ
        mvprintw(y, house->position.x + house->width - 1, "|"); // راست
        for (x = house->position.x + 1; x < house->position.x + house->width - 1; x++)
        {
            // if (x != (house->position.x + (house->width - 2) || y != (house->position.y + (house->height / 3))))

            mvprintw(y, x, "."); // داخل خانه}
        }
        // mvaddch(house->position.y + (house->height / 2), house->position.x + (house->width - 3), 'T');
    }
}
char map[1000][1000];
// void drawroomganj( House *house,int i){
//     if (tabaghe==4 && i==0)
//     {
//         mvprintw(house->position.y+1,house->position.x+1,);
//     }

// }
void drawHouse(Player *player, House *house, int i, int numhouses, int door[1000][1000], int tabaghe)
{
    int x, y;
    if (tabaghe == 4 && i == 0)
    {
        attron(COLOR_PAIR(3));
    }
    if (player->position.x < house->position.x + house->width && player->position.x >= house->position.x && player->position.y < house->position.y + house->height && player->position.y >= house->position.y)
    {
        house->show = 1;
        meghdar_alert = 29;
        for (x = house->position.x; x < house->position.x + house->width; x++)
        {

            mvprintw(house->position.y, x, "-");                     // بالا
            mvprintw(house->position.y + house->height - 1, x, "-"); // پایین
            map[house->position.y][house->height - 1] = '-';
            map[house->position.y][x] = '-';
        }

        // رسم دیوارهای کناری و داخل خانه
        for (y = house->position.y + 1; y < house->position.y + house->height - 1; y++)
        {
            mvprintw(y, house->position.x, "|");                    // چپ
            mvprintw(y, house->position.x + house->width - 1, "|"); // راست
            map[y][house->position.x] = '|';
            map[y][house->position.x + house->width - 1] = '|';

            for (x = house->position.x + 1; x < house->position.x + house->width - 1; x++)
            {
                // if (x != (house->position.x + (house->width - 2) || y != (house->position.y + (house->height / 3))))
                map[y][x] = '.';
                mvprintw(y, x, "."); // داخل خانه}
            }
            // mvaddch(house->position.y + (house->height / 2), house->position.x + (house->width - 3), 'T');
        }
        if (tabaghe == 4 && i == 0)
        {
            mvprintw(house->position.y + 2, house->position.x + 1, "*");
        }

        for (size_t i = 0; i < house->height; i++)
        {
            for (size_t j = 0; j < house->width; j++)
            {
                if (door[i][j] == 1)
                {
                    mvprintw(i, j, "+");
                    map[i][j] = '+';
                }
            }
        }
    }

    if (house->show == 1)
    {
        for (x = house->position.x; x < house->position.x + house->width; x++)
        {

            mvprintw(house->position.y, x, "-");                     // بالا
            mvprintw(house->position.y + house->height - 1, x, "-"); // پایین
            map[house->position.y][x] = '-';
            map[house->position.y + house->height - 1][x] = '-';
        }

        // رسم دیوارهای کناری و داخل خانه
        for (y = house->position.y + 1; y < house->position.y + house->height - 1; y++)
        {
            mvprintw(y, house->position.x, "|");                    // چپ
            mvprintw(y, house->position.x + house->width - 1, "|"); // راست
            map[y][house->position.x] = '|';
            map[y + house->height - 1][house->position.x + house->width - 1] = '|';

            for (x = house->position.x + 1; x < house->position.x + house->width - 1; x++)
            {
                // if (x != (house->position.x + (house->width - 2) || y != (house->position.y + (house->height / 3))))
                map[y][x] = '.';
                mvprintw(y, x, "."); // داخل خانه}
            }
            // mvaddch(house->position.y + (house->height / 2), house->position.x + (house->width - 3), 'T');
        }
        if (tabaghe == 4 && i == 0)
        {
            mvprintw(house->position.y + 2, house->position.x + 1, "*");
        }
        for (size_t i = 0; i < 1000; i++)
        {
            for (size_t j = 0; j < 1000; j++)
            {
                if (door[i][j] == 1)
                {
                    mvprintw(i, j, "+");
                    map[i][j];
                }
            }
        }
    }
    attroff(COLOR_PAIR(3));
}
void removeezafi(House *house, int door[1000][1000])
{
    int x, y;

    // رسم دیوارهای بالا و پایین
    for (x = house->position.x; x <= house->position.x + house->width; x++)
    {

        for (y = house->position.y; y <= house->position.y + house->height; y++)
        {
            if (mvinch(y, x) == '+')
            {
                // mvprintw(3, 3, "1");
                if (mvinch(y + 1, x) == '|' && mvinch(y - 1, x) == '|' && mvinch(y, x + 1) == '.' && mvinch(y, x - 1) == ' ')
                {
                    // mvaddch(y, x, '|');
                    mvprintw(y, x, "|");
                }
                if (mvinch(y + 1, x) == '|' && mvinch(y - 1, x) != '|' && mvinch(y, x + 1) == ' ' && mvinch(y, x - 1) == '.')
                {
                    // mvaddch(y, x, '|');
                    mvprintw(y, x, "|");
                }
            }
        }
    }
    for (size_t i = 0; i < 1000; i++)
    {
        for (size_t j = 0; j < 1000; j++)
        {
            if (door[i][j] == 1)
            {
                door[i][j] = 0;
            }
        }
    }

    // رسم دیوارهای کناری و داخل خانه
}
void lasthouse(House *house)
{
    int x, y;

    // رسم دیوارهای بالا و پایین
    for (x = house->position.x; x <= house->position.x + house->width; x++)
    {

        for (y = house->position.y; y <= house->position.y + house->height; y++)
        {
            if (mvinch(y, x) == '|')
            {
                // mvprintw(3, 3, "1");
                if (mvinch(y, x - 1) == '#')
                {
                    // mvaddch(y, x, '|');
                    mvprintw(y, x, "+");
                }
                if (mvinch(y, x + 1) == '#')
                {
                    // mvaddch(y, x, '|');
                    mvprintw(y, x, "+");
                    break;
                }
            }
            else if (mvinch(y, x) == '-')
            {
                // mvprintw(3, 3, "1");
                if (mvinch(y, x - 1) == '#')
                {
                    // mvaddch(y, x, '|');
                    mvprintw(y, x, "+");
                }
                if (mvinch(y, x + 1) == '#')
                {
                    // mvaddch(y, x, '|');
                    mvprintw(y, x, "+");
                    break;
                }
            }
        }
    }

   
}



int corridor[1000][1000];
int door[1000][1000];
void connectHouses(House *houses[], int numHouses)
{
    int i;
    for (i = 0; i < numHouses - 1; i++)
    {
        House *current = houses[i];
        House *next = houses[i + 1];

        
        int currentWallX = current->position.x + current->width - 1; 
        int currentWallY = current->position.y + current->height / 2;

        int nextWallX = next->position.x; 
        int nextWallY = next->position.y + next->height / 2 - 1;
        // mvprintw(currentWallY, currentWallX, "+");
        // mvprintw(nextWallY, nextWallX, "+");
        
        int x;
        for (x = (currentWallX < nextWallX ? currentWallX : nextWallX); x <= (currentWallX > nextWallX ? currentWallX : nextWallX); x++)
        {
            if (mvinch(currentWallY, x) == ' ') 
            {
                mvprintw(currentWallY, x, "#");
                corridor[currentWallY][x] = 1;
            }
            if (mvinch(currentWallY, x) == '|' && x != (currentWallX > nextWallX ? currentWallX : nextWallX)) 
            {
                mvprintw(currentWallY, x, "+");
                door[currentWallY][x] = 1;
            }
            if (mvinch(currentWallY, nextWallX) == '-')
            {

                mvprintw(currentWallY, nextWallX + 1, "+");
                mvprintw(currentWallY, nextWallX - 1, "+");
                mvprintw(currentWallY, nextWallX, "+");
                corridor[currentWallY][nextWallX] = 1;
                corridor[currentWallY][nextWallX + 1] = 1;
                corridor[currentWallY][nextWallX - 1] = 1;
            }
        }

       
        int y;
        for (y = (currentWallY < nextWallY ? currentWallY : nextWallY); y <= (currentWallY > nextWallY ? currentWallY : nextWallY); y++)
        {
            if (mvinch(y, nextWallX) == ' ') 
            {
                mvprintw(y, nextWallX, "#");
                corridor[y][nextWallX] = 1;
            }
            if (mvinch(y, nextWallX) == '-') 
            {
                if (mvinch(y, nextWallX - 1) == ' ' && mvinch(y, nextWallX + 1) == '-')
                {
                    mvprintw(y, nextWallX, "+");
                    mvprintw(y, nextWallX + 1, "+");
                    door[y][nextWallX] = 1;
                    door[y][nextWallX + 1] = 1;
                }
                else if (mvinch(y, nextWallX + 1) == ' ' && mvinch(y, nextWallX - 1) == '-')
                {
                    mvprintw(y, nextWallX, "+");
                    mvprintw(y, nextWallX - 1, "+");
                    door[y][nextWallX] = 1;
                    door[y][nextWallX - 1] = 1;
                }
                else if (mvinch(y, nextWallX + 1) == ' ' && (mvinch(y - 1, nextWallX) == '|'))
                {
                    mvprintw(y, nextWallX, "+");
                    mvprintw(y, nextWallX - 1, "+");
                    door[y][nextWallX] = 1;
                    door[y][nextWallX - 1] = 1;
                }
                else
                {
                    mvprintw(y, nextWallX, "+");
                    door[y][nextWallX] = 1;
                }
            }
            if (mvinch(nextWallY, currentWallX) == '-')
            {
                mvprintw(nextWallY, nextWallX, "+");
                door[nextWallY][nextWallX] = 1;
            }
        }
    }
}


void drawPlayer(Player *player)
{

    attron(COLOR_PAIR(rang));
    mvprintw(player->position.y, player->position.x, "@");
    attroff(COLOR_PAIR(rang));
}
int fast = 1;

int foodcount = 0;
// int goldcount = 0;

int use = 1;
extern int click = 1;
int clicksefr = 0;
int movePlayer(Player *player, int ch, House *houses[], int numHouses)
{

    click++;

    int newX = player->position.x;
    int newY = player->position.y;
    int fastMove = 0;

    if (foodjadoused == 1)
    {
        player->health = 100;
        foodjadoused = 0;
    }
    if (foodalaused == 1)
    {
        player->health = 100;
        foodalaused = 0;
    }

    if (electuaryuse == 1 && player->health <= 95)
    {

        player->health += 5;
    }
    if (click == 20)
    {
        electuaryuse = 0;
        electuary2use = 0;
        electuary3use = 0;
        damagezarib = 1;
    }
    if (40 < click && player->health == 100 && player->energy <= 985)
    {
        player->energy += 16;
    }
    if (click > 100)
    {
        click = 0;
        clicksefr++;
    }
    // if (clicksefr==2)
    // {
    //     /* code */
    // }

    if (player->energy >= 5)
    {
        fast = 1;
    }
    if (ch == 'f' && fast == 0)
    {
        fast = 0;
        meghdar_alert = 3;
        // mvprintw(2, 12, "your energy is low you cant run till your energy reach at least 5");
        // getch();
    }
    // تشخیص حرکت سریع با کلید f
    if (ch == 'g')
    {
        use = 1 - use;
        // ch = getch(); 
    }
    if (ch == 'f' && fast)
    {
        fastMove = 1;
        ch = getch(); 
    }

    else
    {
        if (player->health > 0)
        {

           
            if (ch == 'w')
            {
                newY--;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }

            else if (ch == 's')
            {
                newY++;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }

            else if (ch == 'a')
            {
                newX--;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }
            else if (ch == 'd')
            {
                newX++;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }
            else if (ch == 'q')
            {
                {
                    newY--;

                    newX--;
                    if (player->energy)
                    {
                        player->energy -= difficulty;
                    }
                    else
                    {
                        player->health -= difficulty;
                    }
                }
            }
            else if (ch == 'e')
            {
                newY--;

                newX++;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }
            else if (ch == 'x')
            {
                newX++;
                newY++;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }
            else if (ch == 'z')
            {
                newX--;
                newY++;
                if (player->energy)
                {
                    player->energy -= difficulty;
                }
                else
                {
                    player->health -= difficulty;
                }
            }
        }
    }

   

    
    if (fastMove && (player->energy >= 5) && player->health)
    {
        player->energy -= 5;

        while (1)
        {
           
            char nextChar = mvinch(newY, newX);
            if (nextChar == '|' || nextChar == '-' || nextChar == ' ' || nextChar == 'O' || nextChar == '=' || nextChar == 'D' || nextChar == 'F' || nextChar == 'G' || nextChar == 'S' || nextChar == 'U' || nextChar == '<')
                // fastMove=0;
                break;

         
            player->position.x = newX;
            player->position.y = newY;

          
            if (ch == 'w')
                newY--;
            else if (ch == 's')
                newY++;
            else if (ch == 'a')
                newX--;
            else if (ch == 'd')
                newX++;
            else if (ch == 'q')
            {
                newY--;
                newX--;
            }
            else if (ch == 'e')
            {
                newY--;
                newX++;
            }
            else if (ch == 'x')
            {
                newX++;
                newY++;
            }
            else if (ch == 'z')
            {
                newX--;
                newY++;
            }
        }
        return 157; 
    }
    if (electuary2use == 1 && player->health > 0)
    {
        int x = 2;
        // ch = getch();
        while ((x--) != 0)
        {
        

            char nextChar = mvinch(newY, newX);
            if (nextChar == '|' || nextChar == '-' || nextChar == ' ' || nextChar == 'O' || nextChar == '=' || nextChar == 'D' || nextChar == 'F' || nextChar == 'G' || nextChar == 'S' || nextChar == 'U' | nextChar == '<')
            {
                player->energy++;
                click--;
                break;
            }
            // fastMove=0;

          
            player->position.x = newX;
            player->position.y = newY;

           
            if (ch == 'w')
                newY--;
            else if (ch == 's')
                newY++;
            else if (ch == 'a')
                newX--;
            else if (ch == 'd')
                newX++;
            else if (ch == 'q')
            {
                newY--;
                newX--;
            }
            else if (ch == 'e')
            {
                newY--;
                newX++;
            }
            else if (ch == 'x')
            {
                newX++;
                newY++;
            }
            else if (ch == 'z')
            {
                newX--;
                newY++;
            }
        }
        return 157; 
    }
    if (fastMove == 1 && player->energy < 5)
    {
        fast = 0;
        meghdar_alert = 3;

        // mvprintw(2, 12, "your energy is low you cant run till your energy reach at least 5");
        // getch();
    }
    refresh();
    if (player->health <= 0)
    {
        clear();
        attron(A_BOLD | COLOR_PAIR(1) | A_ITALIC);
        player->finished = 1;
        mvprintw(20, 40, "Game Over! You ran out of health.");
        mvprintw(23, 40, "your  golds: %d", player->gold);
        mvprintw(25, 40, "your  score: %d", player->score);

        attroff(A_BOLD | COLOR_PAIR(1) | A_ITALIC);
        refresh();
        getch();

        clear();
        refresh();

        return 0;
    }
    char nextChar = mvinch(newY, newX);

    for (int i = 0; i < numHouses; i++)
    {
        if (newY == trappositioncopy[i][0] && newX == trappositioncopy[i][1]) // برخورد با T
        {
            trapposition[i][0] = -1;
            trapposition[i][1] = -1;
            player->health--;
            meghdar_alert = 2;

            // mvprintw(2, 12, "You touched a trap! Health decreased to %d.", player->health);
            // mvprintw(newY, newX, ".");
            player->position.x = newX;
            player->position.y = newY;
            break;
        }
    }

    while (foodcount != 0 && player->health != 100)
    {
        player->health++;
        foodcount--;
    }
    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == electuary[i][0] && newX == electuary[i][1] && use) // health
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (electuary[i][0] == newY && electuary[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 10;

                    // getch();
                    electuary[i][0] = -1; // غذا حذف می‌شود
                    electuary[i][1] = -1;
                    break;
                }
            }
            electuarycount++;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            player->position.x = newX;
            player->position.y = newY;
        }
        if (newY == electuary2[i][0] && newX == electuary2[i][1] && use) // speed
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (electuary2[i][0] == newY && electuary2[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 11;

                    // getch();
                    electuary2[i][0] = -1; 
                    electuary2[i][1] = -1;
                    break;
                }
            }
            electuary2count++;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            player->position.x = newX;
            player->position.y = newY;
        }
        if (newY == electuary3[i][0] && newX == electuary3[i][1] && use) // damage
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (electuary3[i][0] == newY && electuary3[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 12;

                    // getch();
                    electuary3[i][0] = -1; 
                    electuary3[i][1] = -1;
                    break;
                }
            }
            electuary3count++;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            player->position.x = newX;
            player->position.y = newY;
        }
    }

    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == swordpositions[i][0] && newX == swordpositions[i][1] && use) // برخورد با T
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (swordpositions[i][0] == newY && swordpositions[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 9;

                    // getch();
                    swordpositions[i][0] = -1; // غذا حذف می‌شود
                    swordpositions[i][1] = -1;
                    break;
                }
            }
            swordcount = 1024;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == arrowpositions[i][0] && newX == arrowpositions[i][1] && use) // برخورد با T
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (arrowpositions[i][0] == newY && arrowpositions[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 8;

                    // getch();
                    arrowpositions[i][0] = -1; // غذا حذف می‌شود
                    arrowpositions[i][1] = -1;
                    break;
                }
            }
            arrowcount = arrowcount + 20;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == Wandpositions[i][0] && newX == Wandpositions[i][1] && use) // برخورد با T
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (Wandpositions[i][0] == newY && Wandpositions[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 7;

                    // getch();
                    Wandpositions[i][0] = -1; // غذا حذف می‌شود
                    Wandpositions[i][1] = -1;
                    break;
                }
            }
            wandcount = wandcount + 8;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == daggerposition[i][0] && newX == daggerposition[i][1] && use) // برخورد با T
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (daggerposition[i][0] == newY && daggerposition[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 6;

                    // getch();
                    daggerposition[i][0] = -1; // غذا حذف می‌شود
                    daggerposition[i][1] = -1;
                    break;
                }
            }
            daggercount = daggercount + 10;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == goldposition[i][0] && newX == goldposition[i][1] && use) // برخورد با T
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (goldposition[i][0] == newY && goldposition[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 4;

                    // getch();
                    goldposition[i][0] = -1; // غذا حذف می‌شود
                    goldposition[i][1] = -1;
                    break;
                }
            }
            player->gold = player->gold + 5;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    for (size_t i = 0; i < numHouses; i++)
    {

        if (newY == Goldposition[i][0] && newX == Goldposition[i][1] && use) // برخورد با T
        {

            for (int i = 0; i < numHouses; i++)
            {
                if (Goldposition[i][0] == newY && Goldposition[i][1] == newX)
                {
                    // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                    meghdar_alert = 5;

                    // getch();
                    Goldposition[i][0] = -1; // غذا حذف می‌شود
                    Goldposition[i][1] = -1;
                    break;
                }
            }
            player->gold = player->gold + 20;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    /*food position*/
    if (newY == foodpositions[1][0] && newX == foodpositions[1][1] && player->health < 100 && use) // normall food
    {

        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        meghdar_alert = 1;

        // getch();
        foodpositions[1][0] = -1; // غذا حذف می‌شود
        foodpositions[1][1] = -1;

        player->health++;

        // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
        // mvprintw(newY, newX, ".");
        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    if (newY == foodpositions[1][0] && newX == foodpositions[1][1] && player->health == 100 && use) // normall food
    {

        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        meghdar_alert = 16;

        // getch();
        foodpositions[1][0] = -1; // غذا حذف می‌شود
        foodpositions[1][1] = -1;

        if (foodcount < 5)
        {
            foodcount++;
        }

        // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
        // mvprintw(newY, newX, ".");
        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    else if (newY == foodpositions[5][0] && newX == foodpositions[5][1] && player->health == 100 && use) // normall food
    {

        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        meghdar_alert = 16;

        // getch();
        foodpositions[5][0] = -1; // غذا حذف می‌شود
        foodpositions[5][1] = -1;

        if (foodcount < 5)
        {
            foodcount++;
        }

        // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
        // mvprintw(newY, newX, ".");
        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    else if (newY == foodpositions[5][0] && newX == foodpositions[5][1] && player->health < 100 && use) // normall food
    {

        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        meghdar_alert = 1;

        // getch();
        foodpositions[5][0] = -1; // غذا حذف می‌شود
        foodpositions[5][1] = -1;

        player->health++;

        // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
        // mvprintw(newY, newX, ".");
        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    else if (newY == foodpositions[2][0] && newX == foodpositions[2][1] && use) // برخورد با T
    {

        meghdar_alert = 13;
        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        // getch();

        foodpositions[2][0] = -1; // غذا حذف می‌شود
        foodpositions[2][1] = -1;

        player->health--;

        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    else if (newY == foodpositions[3][0] && newX == foodpositions[3][1] && use) // ala
    {

        meghdar_alert = 14;
        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        // getch();

        foodpositions[3][0] = -1; // غذا حذف می‌شود
        foodpositions[3][1] = -1;

        foodalacount++;

        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    else if (newY == foodpositions[4][0] && newX == foodpositions[4][1] && use) // magic
    {

        meghdar_alert = 15;
        // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
        // getch();

        foodpositions[4][0] = -1; // غذا حذف می‌شود
        foodpositions[4][1] = -1;
        foodjadocount++;

        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    // weapon hay oftade
    for (size_t i = 0; i < k; i++)
    {

        if (newY == daggeroftade[i][0] && newX == daggeroftade[i][1])
        {
            daggercount++;
            daggeroftade[i][0] = -1;
            daggeroftade[i][1] = -1;
        }
    }
    for (size_t i = 0; i < W; i++)
    {

        if (newY == wandoftade[i][0] && newX == wandoftade[i][1])
        {
            wandcount++;
            wandoftade[i][0] = -1;
            wandoftade[i][1] = -1;
        }
    }
    for (size_t i = 0; i < ar; i++)
    {

        if (newY == arrowoftade[i][0] && newX == arrowoftade[i][1])
        {
            arrowcount++;
            arrowoftade[i][0] = -1;
            arrowoftade[i][1] = -1;
        }
    }
    if (newY == houses[0]->position.y + 2 && newX == houses[0]->position.x + 1 && tabaghe == 4)
    {
        clear();
        attron(A_BOLD | COLOR_PAIR(2) | A_ITALIC);
        player->finished = 1;
        mvprintw(20, 40, "you won :)");
        mvprintw(23, 40, "your  golds: %d", player->gold);
        mvprintw(25, 40, "your  score: %d", player->score);

        attroff(A_BOLD | COLOR_PAIR(2) | A_ITALIC);
        refresh();
        getch();
        Mix_CloseAudio();

        clear();
        refresh();

        return 0;
    }

    if (nextChar == '#' || nextChar == '+')
    {
        player->position.x = newX;
        player->position.y = newY;
    }

    if (nextChar == '|' || nextChar == '-' || nextChar == ' ' || nextChar == 'O' || nextChar == '=' || nextChar == 'D' || nextChar == 'F' || nextChar == 'G' || nextChar == 'S' || nextChar == 'U' | nextChar == '<')
    {
        click--;
        for (size_t i = 0; i < numHouses; i++)
        {
            if (player->position.x < houses[i]->position.x + houses[i]->width && player->position.x > houses[i]->position.x && nextChar == '=')
            {
                houses[i]->show = 1;
            }
        }
        if (nextChar == '<')
        {
            tabaghe++;
            if (start_game(1) == 0)
            {
                return 0;
            }
        }

        if (electuaryuse == 1)
        {
            player->health--;
        }
        if (electuary2use == 1)
        {
            click--;
        }

        if (player->energy != 0)
            player->energy++;
        if (player->energy == 0 && player->health < 100)
        {
            player->health++;
        }
        return 157;
    }

    // حرکت معمولی در صورت عدم فشار f
    for (int i = 0; i < numHouses; i++)
    {
        House *house = houses[i];
        if (newX >= house->position.x + 1 && newX < house->position.x + house->width - 1 &&
            newY >= house->position.y + 1 && newY < house->position.y + house->height - 1)
        {
            player->position.x = newX;
            player->position.y = newY;
            return 157;
        }
    }
    // اجازه حرکت در راهروها

    // اگر هر دو انرژی و سلامت صفر شدند، بازی تمام شود
}

// تابع برای نمایش وضعیت انرژی و سلامت بازیکن
void drawStatus(Player *player, int maxHeight, int gun, int monsterscore)
{
    player->score = 2 * player->gold + monsterscore;
    attron(A_BOLD | COLOR_PAIR(2) | A_ITALIC);

    mvprintw(maxHeight - 3, 3, "Energy: %d", player->energy);
    mvprintw(maxHeight - 3, 20, "Health: %d", player->health);
    mvprintw(maxHeight - 3, 35, "normal Food: %d", foodcount);
    mvprintw(maxHeight - 3, 55, "gold: %d", player->gold);
    mvprintw(maxHeight - 4, 55, "score: %d", player->score);
    mvprintw(maxHeight - 4, 3, "floor: %d", tabaghe);

    if (gun == 0)
    {
        mvprintw(maxHeight - 3, 70, "Weapon : Mace");
    }
    if (gun == 1)
    {
        mvprintw(maxHeight - 3, 70, "Weapon : Dagger %d", daggercount);
    }
    if (gun == 2)
    {
        mvprintw(maxHeight - 3, 70, "Weapon :Magic wand %d", wandcount);
    }
    if (gun == 3)
    {
        mvprintw(maxHeight - 3, 70, "Weapon : Normal arrow %d", arrowcount);
    }
    if (gun == 4)
    {
        if (swordcount == 1024)
        {
            mvprintw(maxHeight - 3, 70, "Weapon : Sword ");
        }
        else
        {
            mvprintw(maxHeight - 3, 70, "Weapon : Sword is not available");
        }
    }

    attroff(A_BOLD | COLOR_PAIR(2) | A_ITALIC);
}
int monsterscore;

void damageofmonster(Player *player, int ch)
{
    for (size_t i = player->position.y - 1; i < player->position.y + 2; i++)
    {
        for (size_t j = player->position.x - 1; j < player->position.x + 2; j++)
        {
            if (monsterposition[i][j] == 'D' && gun == 4 && ch == 32 && swordcount == 1024)
            {
                player->energy -= 5;

                deamonhealth -= 10 * damagezarib;
                if (deamonhealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 17; // deamon dead
                    monsterposition[i][j] = '.';
                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    monsterscore += 20;
                }
                else
                {
                    meghdar_alert2 = 1; // deamon health
                }
            }
            if (monsterposition[i][j] == 'D' && gun == 0 && ch == 32)
            {
                player->energy -= 5;
                deamonhealth -= 5 * damagezarib;
                if (deamonhealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 17;
                    monsterposition[i][j] = '.';
                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    monsterscore += 20;
                }
                else
                {
                    meghdar_alert2 = 1;
                }
            }
            if (monsterposition[i][j] == 'D')
            {

                player->health--;
                meghdar_alert = 18; // player damaged
            }
            if (monsterposition[i][j] == 'F' && gun == 4 && ch == 32 && swordcount == 1024)
            {
                player->energy -= 10;

                firebreathehealth -= 10 * damagezarib;
                if (firebreathehealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 20; // firebreathe dead
                    monsterposition[i][j] = '.';
                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                    monsterscore += 40;
                }
                else
                {
                    meghdar_alert2 = 2; // firebreathe health
                }
            }
            if (monsterposition[i][j] == 'F' && gun == 0 && ch == 32)
            {
                player->energy -= 10;

                firebreathehealth -= 5 * damagezarib;
                if (firebreathehealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 20;
                    monsterposition[i][j] = '.';
                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                    monsterscore += 40;
                }
                else
                {
                    meghdar_alert2 = 2;
                }
            }
            if (monsterposition[i][j] == 'F')
            {

                player->health -= 2;
                meghdar_alert = 21; // player damaged
            }
            if (hayoolapositions[2][0] == i && hayoolapositions[2][1] == j && gun == 4 && ch == 32 && swordcount == 1024) // giant
            {
                player->energy -= 15;

                gianthealth -= 10 * damagezarib;
                if (gianthealth <= 0)
                {

                    meghdar_alert = 22; // giant dead
                    monsterposition[i][j] = '.';
                    hayoolapositions[2][0] = -1;
                    hayoolapositions[2][1] = -1;
                    monsterscore += 60;
                }
                else
                {
                    meghdar_alert2 = 3; // giant health
                }
            }
            if (hayoolapositions[2][0] == i && hayoolapositions[2][1] == j && gun == 0 && ch == 32) // giant

            {
                player->energy -= 15;

                gianthealth -= 5 * damagezarib;
                if (gianthealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 22;
                    monsterposition[i][j] = '.';
                    hayoolapositions[2][0] = -1;
                    hayoolapositions[2][1] = -1;
                    monsterscore += 60;
                }
                else
                {
                    meghdar_alert2 = 3;
                }
            }
            if (hayoolapositions[2][0] == i && hayoolapositions[2][1] == j) // giant

            {

                player->health -= 3;
                meghdar_alert = 23; // player damaged
            }
            if (hayoolapositions[3][0] == i && hayoolapositions[3][1] == j && gun == 4 && ch == 32 && swordcount == 1024) // giant
            {
                player->energy -= 20;

                snakehealth -= 10 * damagezarib;
                if (snakehealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 24; // snake dead
                    monsterposition[i][j] = '.';
                    hayoolapositions[3][0] = -1;
                    hayoolapositions[3][1] = -1;
                    monsterscore += 80;
                }
                else
                {
                    meghdar_alert2 = 4; // snake health
                }
            }
            if (hayoolapositions[3][0] == i && hayoolapositions[3][1] == j && gun == 0 && ch == 32)
            {
                player->energy -= 20;

                snakehealth -= 10 * damagezarib;
                if (snakehealth <= 0)
                {
                    click = 0;

                    meghdar_alert = 24;
                    monsterposition[i][j] = '.';
                    hayoolapositions[3][0] = -1;
                    hayoolapositions[3][1] = -1;
                    monsterscore += 80;
                }
                else
                {
                    meghdar_alert2 = 4;
                }
            }
            if (hayoolapositions[3][0] == i && hayoolapositions[3][1] == j)
            {

                player->health -= 4;
                meghdar_alert = 26; // player damaged
            }
            if (hayoolapositions[4][0] == i && hayoolapositions[4][1] == j && gun == 4 && ch == 32 && swordcount == 1024) // undeed
            {
                player->energy -= 25;

                undeedhealth -= 10 * damagezarib;
                if (undeedhealth <= 0)
                {

                    meghdar_alert = 27; // undeed dead
                    monsterposition[i][j] = '.';
                    hayoolapositions[4][0] = -1;
                    hayoolapositions[4][1] = -1;
                    monsterscore += 100;
                }
                else
                {
                    meghdar_alert2 = 5; // undeed health
                }
            }
            if (hayoolapositions[4][0] == i && hayoolapositions[4][1] == j && gun == 0 && ch == 32)
            {
                player->energy -= 10;

                undeedhealth -= 5 * damagezarib;
                if (undeedhealth <= 0)
                {
                    meghdar_alert = 27;
                    monsterposition[i][j] = '.';
                    hayoolapositions[4][0] = -1;
                    hayoolapositions[4][1] = -1;
                    monsterscore += 100;
                }
                else
                {
                    meghdar_alert2 = 5;
                }
            }
            if (hayoolapositions[4][0] == i && hayoolapositions[4][1] == j)
            {

                player->health -= 5;
                meghdar_alert = 28; // player damaged
            }
        }
    }

    // typedef struct
    // {
    //     int x, y;
    // } tir;
    // tir dagger;
    // dagger.x = player->position.x;
    // dagger.y = player->position.y;
    if (ch == 32 && gun == 1 && daggercount > 0)
    {
        int daggershooted = 0;
        int c = getch();
        daggercount--;
        for (size_t i = 0; i < 6; i++)
        {

            switch (c)
            {

            case KEY_LEFT:
                tirlivechap = 1;

                if (gun == 1 && ch == 32 && monsterposition[player->position.y][player->position.x - i] == 'D') // dagger
                {

                    monsterposition[player->position.y][player->position.x - i] = '.';
                    meghdar_alert = 17;
                    daggershooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 1 && ch == 32 && monsterposition[player->position.y][player->position.x - i] == 'F') // dagger
                {

                    monsterposition[player->position.y][player->position.x - i] = '.';
                    meghdar_alert = 20;
                    daggershooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[2][0] == player->position.y && hayoolapositions[2][1] == player->position.x - i) // dagger
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    gianthealth -= 12 * damagezarib;
                    if (gianthealth <= 0)
                    {
                        monsterscore += 60;

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[3][0] == player->position.y && hayoolapositions[3][1] == player->position.x - i) // dagger
                {
                    daggershooted = 1;
                    player->energy -= 20;

                    snakehealth -= 12 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // snake dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // snake health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[4][0] == player->position.y && hayoolapositions[4][1] == player->position.x - i) // dagger
                {
                    daggershooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 12 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // undeed dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // undeed health
                    }
                    break;
                }
                else if (gun == 1 && ch == 32 && map[player->position.y][player->position.x - i] == '|' && daggershooted == 0)
                {
                    daggershooted = 1;

                    daggeroftade[k][0] = player->position.y;
                    daggeroftade[k][1] = player->position.x - i + 1;
                    k++;
                }
                else if (i == 5 && daggershooted == 0)
                {
                    daggeroftade[k][0] = player->position.y;
                    daggeroftade[k][1] = player->position.x - 5;
                    k++;
                }

                break;
            case KEY_RIGHT:
                tirliverast = 1;

                if (gun == 1 && ch == 32 && monsterposition[player->position.y][player->position.x + i] == 'D')
                {
                    monsterposition[player->position.y][player->position.x + i] = '.';
                    meghdar_alert = 17;
                    daggershooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 1 && ch == 32 && monsterposition[player->position.y][player->position.x + i] == 'F')
                {
                    monsterposition[player->position.y][player->position.x + i] = '.';
                    meghdar_alert = 20;
                    daggershooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[2][0] == player->position.y && hayoolapositions[2][1] == player->position.x + i)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    gianthealth -= 12 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[3][0] == player->position.y && hayoolapositions[3][1] == player->position.x + i)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    snakehealth -= 12 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // giant health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[4][0] == player->position.y && hayoolapositions[4][1] == player->position.x + i)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    undeedhealth -= 12 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // giant health
                    }
                    break;
                }
                else if (gun == 1 && ch == 32 && map[player->position.y][player->position.x + i] == '|' && daggershooted == 0)
                {
                    daggershooted = 1;

                    daggeroftade[k][0] = player->position.y;
                    daggeroftade[k][1] = player->position.x + i - 1;
                    k++;
                }
                else if (i == 5 && daggershooted == 0)
                {
                    daggeroftade[k][0] = player->position.y;
                    daggeroftade[k][1] = player->position.x + 5;
                    k++;
                }

                break;

            case KEY_UP:
            tirlivebala=1;

                if (gun == 1 && ch == 32 && monsterposition[player->position.y - i][player->position.x] == 'D')
                {
                    monsterposition[player->position.y - i][player->position.x] = '.';
                    meghdar_alert = 17;
                    daggershooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 1 && ch == 32 && monsterposition[player->position.y - i][player->position.x] == 'F')
                {
                    monsterposition[player->position.y - i][player->position.x] = '.';
                    meghdar_alert = 20;
                    daggershooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[2][0] == player->position.y - i && hayoolapositions[2][1] == player->position.x)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    gianthealth -= 12 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[3][0] == player->position.y - i && hayoolapositions[3][1] == player->position.x)
                {
                    daggershooted = 1;
                    player->energy -= 20;

                    snakehealth -= 12 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // giant health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[4][0] == player->position.y - i && hayoolapositions[4][1] == player->position.x)
                {
                    daggershooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 12 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // giant health
                    }
                    break;
                }
                else if (gun == 1 && ch == 32 && map[player->position.y - i][player->position.x] == '-' && daggershooted == 0)
                {
                    daggershooted = 1;

                    daggeroftade[k][0] = player->position.y - i + 1;
                    daggeroftade[k][1] = player->position.x;
                    k++;
                }
                else if (i == 5 && daggershooted == 0)
                {
                    daggeroftade[k][0] = player->position.y - 5;
                    daggeroftade[k][1] = player->position.x;
                    k++;
                }

                break;

            case KEY_DOWN:
                tirlivepaeen = 1;

                if (gun == 1 && ch == 32 && monsterposition[player->position.y + i][player->position.x] == 'D')
                {
                    monsterposition[player->position.y + i][player->position.x] = '.';
                    meghdar_alert = 17;
                    daggershooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 1 && ch == 32 && monsterposition[player->position.y + i][player->position.x] == 'F')
                {
                    monsterposition[player->position.y + i][player->position.x] = '.';
                    meghdar_alert = 20;
                    daggershooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[2][0] == player->position.y + i && hayoolapositions[2][1] == player->position.x)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    gianthealth -= 12 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[3][0] == player->position.y + i && hayoolapositions[3][1] == player->position.x)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    snakehealth -= 12 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // snake dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // snake health
                    }
                    break;
                }
                if (gun == 1 && ch == 32 && hayoolapositions[4][0] == player->position.y + i && hayoolapositions[4][1] == player->position.x)
                {
                    daggershooted = 1;
                    player->energy -= 15;

                    undeedhealth -= 12 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                else if (gun == 1 && ch == 32 && map[player->position.y + i][player->position.x] == '-' && daggershooted == 0)
                {
                    daggershooted = 1;

                    daggeroftade[k][0] = player->position.y + i - 1;
                    daggeroftade[k][1] = player->position.x;
                    k++;
                }
                else if (i == 5 && daggershooted == 0)
                {
                    daggeroftade[k][0] = player->position.y + 5;
                    daggeroftade[k][1] = player->position.x;
                    k++;
                }

                break;
                // default:
                //     break;
            }
        }
    }

    if (ch == 32 && gun == 2 && wandcount > 0)
    {
        int wandshooted = 0;
        int c = getch();
        wandcount--;
        for (size_t i = 0; i < 11; i++)
        {

            switch (c)
            {

            case KEY_LEFT:
                tirlivechap = 1;

                if (gun == 2 && ch == 32 && monsterposition[player->position.y][player->position.x - i] == 'D') // dagger
                {
                    monsterposition[player->position.y][player->position.x - i] = '.';
                    meghdar_alert = 17;
                    wandshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 2 && ch == 32 && monsterposition[player->position.y][player->position.x - i] == 'F') // dagger
                {
                    monsterposition[player->position.y][player->position.x - i] = '.';
                    meghdar_alert = 20;
                    wandshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[2][0] == player->position.y && hayoolapositions[2][1] == player->position.x - i) // dagger
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 15 * damagezarib;
                    if (gianthealth <= 0)
                    {
                        monsterscore += 60;

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[3][0] == player->position.y && hayoolapositions[3][1] == player->position.x - i) // dagger
                {
                    wandshooted = 1;
                    player->energy -= 20;

                    snakehealth -= 15 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // snake dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // snake health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[4][0] == player->position.y && hayoolapositions[4][1] == player->position.x - i) // dagger
                {
                    wandshooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 15 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // undeed dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // undeed health
                    }
                    break;
                }
                else if (gun == 2 && ch == 32 && map[player->position.y][player->position.x - i] == '|' && wandshooted == 0)
                {
                    wandshooted = 1;

                    wandoftade[W][0] = player->position.y;
                    wandoftade[W][1] = player->position.x - i + 1;
                    W++;
                }
                else if (i == 10 && wandshooted == 0)
                {
                    wandoftade[W][0] = player->position.y;
                    wandoftade[W][1] = player->position.x - 10;
                    W++;
                }

                break;
            case KEY_RIGHT:
                tirliverast = 1;

                if (gun == 2 && ch == 32 && monsterposition[player->position.y][player->position.x + i] == 'D')
                {
                    monsterposition[player->position.y][player->position.x + i] = '.';
                    meghdar_alert = 17;
                    wandshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 2 && ch == 32 && monsterposition[player->position.y][player->position.x + i] == 'F')
                {
                    monsterposition[player->position.y][player->position.x + i] = '.';
                    meghdar_alert = 20;
                    wandshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[2][0] == player->position.y && hayoolapositions[2][1] == player->position.x + i)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 15 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[3][0] == player->position.y && hayoolapositions[3][1] == player->position.x + i)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    snakehealth -= 15 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // giant health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[4][0] == player->position.y && hayoolapositions[4][1] == player->position.x + i)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    undeedhealth -= 15 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // giant health
                    }
                    break;
                }
                else if (gun == 2 && ch == 32 && map[player->position.y][player->position.x + i] == '|' && wandshooted == 0)
                {
                    wandshooted = 1;

                    wandoftade[W][0] = player->position.y;
                    wandoftade[W][1] = player->position.x + i - 1;
                    W++;
                }
                else if (i == 10 && wandshooted == 0)
                {
                    wandoftade[W][0] = player->position.y;
                    wandoftade[W][1] = player->position.x + 10;
                    W++;
                }

                break;

            case KEY_UP:
            tirlivebala=1;

                if (gun == 2 && ch == 32 && monsterposition[player->position.y - i][player->position.x] == 'D')
                {
                    monsterposition[player->position.y - i][player->position.x] = '.';
                    meghdar_alert = 17;
                    wandshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 2 && ch == 32 && monsterposition[player->position.y - i][player->position.x] == 'F')
                {
                    monsterposition[player->position.y - i][player->position.x] = '.';
                    meghdar_alert = 20;
                    wandshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[2][0] == player->position.y - i && hayoolapositions[2][1] == player->position.x)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 15 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[3][0] == player->position.y - i && hayoolapositions[3][1] == player->position.x)
                {
                    wandshooted = 1;
                    player->energy -= 20;

                    snakehealth -= 15 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // giant health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[4][0] == player->position.y - i && hayoolapositions[4][1] == player->position.x)
                {
                    wandshooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 15 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // giant health
                    }
                    break;
                }
                else if (gun == 2 && ch == 32 && map[player->position.y - i][player->position.x] == '-' && wandshooted == 0)
                {
                    wandshooted = 1;

                    wandoftade[W][0] = player->position.y - i + 1;
                    wandoftade[W][1] = player->position.x;
                    W++;
                }
                else if (i == 10 && wandshooted == 0)
                {
                    wandoftade[W][0] = player->position.y - 10;
                    wandoftade[W][1] = player->position.x;
                    W++;
                }

                break;

            case KEY_DOWN:
                tirlivepaeen = 1;

                if (gun == 2 && ch == 32 && monsterposition[player->position.y + i][player->position.x] == 'D')
                {
                    monsterposition[player->position.y + i][player->position.x] = '.';
                    meghdar_alert = 17;
                    wandshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 2 && ch == 32 && monsterposition[player->position.y + i][player->position.x] == 'F')
                {
                    monsterposition[player->position.y + i][player->position.x] = '.';
                    meghdar_alert = 20;
                    wandshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[2][0] == player->position.y + i && hayoolapositions[2][1] == player->position.x)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 15 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[3][0] == player->position.y + i && hayoolapositions[3][1] == player->position.x)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    snakehealth -= 15 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // snake dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // snake health
                    }
                    break;
                }
                if (gun == 2 && ch == 32 && hayoolapositions[4][0] == player->position.y + i && hayoolapositions[4][1] == player->position.x)
                {
                    wandshooted = 1;
                    player->energy -= 15;

                    undeedhealth -= 15 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                else if (gun == 2 && ch == 32 && map[player->position.y + i][player->position.x] == '-' && wandshooted == 0)
                {
                    wandshooted = 1;

                    wandoftade[W][0] = player->position.y + i - 1;
                    wandoftade[W][1] = player->position.x;
                    W++;
                }
                else if (i == 10 && wandshooted == 0)
                {
                    wandoftade[W][0] = player->position.y + 10;
                    wandoftade[W][1] = player->position.x;
                    W++;
                }

                break;
            default:
                break;
            }
        }
    }

    if (ch == 32 && gun == 3 && arrowcount > 0)
    {
        int arrowshooted = 0;
        int c = getch();
        arrowcount--;
        for (size_t i = 0; i < 6; i++)
        {

            switch (c)
            {

            case KEY_LEFT:
                tirlivechap = 1;

                if (gun == 3 && ch == 32 && monsterposition[player->position.y][player->position.x - i] == 'D') // dagger
                {
                    monsterposition[player->position.y][player->position.x - i] = '.';
                    meghdar_alert = 17;
                    arrowshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 3 && ch == 32 && monsterposition[player->position.y][player->position.x - i] == 'F') // dagger
                {
                    arrowshooted = 1;
                    player->energy -= 10;

                    firebreathehealth -= 5 * damagezarib;
                    if (firebreathehealth <= 0)
                    {
                        monsterscore += 40;

                        meghdar_alert = 20; // giant dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[1][0] = -1;
                        hayoolapositions[1][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 2; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[2][0] == player->position.y && hayoolapositions[2][1] == player->position.x - i) // dagger
                {
                    arrowshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 5 * damagezarib;
                    if (gianthealth <= 0)
                    {
                        monsterscore += 60;

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[3][0] == player->position.y && hayoolapositions[3][1] == player->position.x - i) // dagger
                {
                    arrowshooted = 1;
                    player->energy -= 20;

                    snakehealth -= 5 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // snake dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // snake health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[4][0] == player->position.y && hayoolapositions[4][1] == player->position.x - i) // dagger
                {
                    arrowshooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 5 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // undeed dead
                        monsterposition[player->position.y][player->position.x - i] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // undeed health
                    }
                    break;
                }
                else if (gun == 3 && ch == 32 && map[player->position.y][player->position.x - i] == '|' && arrowshooted == 0)
                {
                    arrowshooted = 1;

                    arrowoftade[ar][0] = player->position.y;
                    arrowoftade[ar][1] = player->position.x - i + 1;
                    ar++;
                }
                else if (i == 5 && arrowshooted == 0)
                {
                    arrowoftade[ar][0] = player->position.y;
                    arrowoftade[ar][1] = player->position.x - 5;
                    ar++;
                }

                break;
            case KEY_RIGHT:
                tirliverast = 1;

                if (gun == 3 && ch == 32 && monsterposition[player->position.y][player->position.x + i] == 'D')
                {
                    monsterposition[player->position.y][player->position.x + i] = '.';
                    meghdar_alert = 17;
                    arrowshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 3 && ch == 32 && monsterposition[player->position.y][player->position.x + i] == 'F')
                {
                    monsterposition[player->position.y][player->position.x + i] = '.';
                    meghdar_alert = 20;
                    arrowshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[2][0] == player->position.y && hayoolapositions[2][1] == player->position.x + i)
                {
                    arrowshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 5 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[3][0] == player->position.y && hayoolapositions[3][1] == player->position.x + i)
                {
                    arrowshooted = 1;
                    player->energy -= 20;

                    snakehealth -= 5 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[4][0] == player->position.y && hayoolapositions[4][1] == player->position.x + i)
                {
                    arrowshooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 5 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y][player->position.x + i] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // giant health
                    }
                    break;
                }
                else if (gun == 3 && ch == 32 && map[player->position.y][player->position.x + i] == '|' && arrowshooted == 0)
                {
                    arrowshooted = 1;

                    arrowoftade[ar][0] = player->position.y;
                    arrowoftade[ar][1] = player->position.x + i - 1;
                    ar++;
                }
                else if (i == 5 && arrowshooted == 0)
                {
                    arrowoftade[ar][0] = player->position.y;
                    arrowoftade[ar][1] = player->position.x + 5;
                    ar++;
                }

                break;

            case KEY_UP:
            tirlivebala=1;

                if (gun == 3 && ch == 32 && monsterposition[player->position.y - i][player->position.x] == 'D')
                {
                    monsterposition[player->position.y - i][player->position.x] = '.';
                    meghdar_alert = 17;
                    arrowshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 3 && ch == 32 && monsterposition[player->position.y - i][player->position.x] == 'F')
                {
                    monsterposition[player->position.y - i][player->position.x] = '.';
                    meghdar_alert = 20;
                    arrowshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[2][0] == player->position.y - i && hayoolapositions[2][1] == player->position.x)
                {
                    arrowshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 15 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[3][0] == player->position.y - i && hayoolapositions[3][1] == player->position.x)
                {
                    arrowshooted = 1;
                    player->energy -= 20;

                    snakehealth -= 5 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[4][0] == player->position.y - i && hayoolapositions[4][1] == player->position.x)
                {
                    arrowshooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 5 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y - i][player->position.x] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 5; // giant health
                    }
                    break;
                }
                else if (gun == 3 && ch == 32 && map[player->position.y - i][player->position.x] == '-' && arrowshooted == 0)
                {
                    arrowshooted = 1;

                    arrowoftade[ar][0] = player->position.y - i + 1;
                    arrowoftade[ar][1] = player->position.x;
                    ar++;
                }
                else if (i == 5 && arrowshooted == 0)
                {
                    arrowoftade[ar][0] = player->position.y - 5;
                    arrowoftade[ar][1] = player->position.x;
                    ar++;
                }

                break;

            case KEY_DOWN:
                tirlivepaeen = 1;

                if (gun == 3 && ch == 32 && monsterposition[player->position.y + i][player->position.x] == 'D')
                {
                    monsterposition[player->position.y + i][player->position.x] = '.';
                    meghdar_alert = 17;
                    arrowshooted = 1;
                    monsterscore += 20;

                    hayoolapositions[0][0] = -1;
                    hayoolapositions[0][1] = -1;
                    break;
                }
                if (gun == 3 && ch == 32 && monsterposition[player->position.y + i][player->position.x] == 'F')
                {
                    monsterposition[player->position.y + i][player->position.x] = '.';
                    meghdar_alert = 20;
                    arrowshooted = 1;
                    monsterscore += 40;

                    hayoolapositions[1][0] = -1;
                    hayoolapositions[1][1] = -1;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[2][0] == player->position.y + i && hayoolapositions[2][1] == player->position.x)
                {
                    arrowshooted = 1;
                    player->energy -= 15;

                    gianthealth -= 5 * damagezarib;
                    if (gianthealth <= 0)
                    {

                        meghdar_alert = 22; // giant dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[2][0] = -1;
                        hayoolapositions[2][1] = -1;
                        monsterscore += 60;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[3][0] == player->position.y + i && hayoolapositions[3][1] == player->position.x)
                {
                    arrowshooted = 1;
                    player->energy -= 20;

                    snakehealth -= 5 * damagezarib;
                    if (snakehealth <= 0)
                    {

                        meghdar_alert = 24; // snake dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[3][0] = -1;
                        hayoolapositions[3][1] = -1;
                        monsterscore += 80;
                    }
                    else
                    {
                        meghdar_alert2 = 4; // snake health
                    }
                    break;
                }
                if (gun == 3 && ch == 32 && hayoolapositions[4][0] == player->position.y + i && hayoolapositions[4][1] == player->position.x)
                {
                    arrowshooted = 1;
                    player->energy -= 25;

                    undeedhealth -= 5 * damagezarib;
                    if (undeedhealth <= 0)
                    {

                        meghdar_alert = 27; // giant dead
                        monsterposition[player->position.y + i][player->position.x] = '.';
                        hayoolapositions[4][0] = -1;
                        hayoolapositions[4][1] = -1;
                        monsterscore += 100;
                    }
                    else
                    {
                        meghdar_alert2 = 3; // giant health
                    }
                    break;
                }
                else if (gun == 3 && ch == 32 && map[player->position.y + i][player->position.x] == '-' && arrowshooted == 0)
                {
                    arrowshooted = 1;

                    arrowoftade[ar][0] = player->position.y + i - 1;
                    arrowoftade[ar][1] = player->position.x;
                    ar++;
                }
                else if (i == 5 && arrowshooted == 0)
                {
                    arrowoftade[ar][0] = player->position.y + 5;
                    arrowoftade[ar][1] = player->position.x;
                    ar++;
                }

                break;
            default:
                break;
            }
        }
    }
}

int giantghadam = 0;

int undeedghadam = 0;

void movegiant(House *house, Player *Player)
{

    if (hayoolapositions[2][0] + 1 < Player->position.y && house->show == 1 && giantghadam < 6)
    {
        // if (hayoolapositions[2][0] + 1 < house[2].position.y + house[2].height - 1)
        {
            hayoolapositions[2][0]++;
            giantghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[2][0] - 1 > Player->position.y && house->show == 1 && giantghadam < 6)
    {
        // if (hayoolapositions[2][0] - 1 > house[2].position.y)
        {
            hayoolapositions[2][0]--;
            giantghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[2][1] + 1 < Player->position.x && house->show == 1 && giantghadam < 6)
    {
        // if (hayoolapositions[2][1] + 1 < house[2].position.x + house[2].width - 1)
        {
            hayoolapositions[2][1]++;
            giantghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[2][1] - 1 > Player->position.x && house->show == 1 && giantghadam < 6)
    {
        // if (hayoolapositions[2][1] - 1 > house[2].position.x)
        {
            hayoolapositions[2][1]--;
            giantghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }
}
void movesnake(House *house, Player *Player)
{
    if (hayoolapositions[3][0] + 1 < Player->position.y && house->show == 1 && snakehealth > 0)
    {
        // if (hayoolapositions[3][0] + 1 < house[2].position.y + house[2].height - 1)
        {
            hayoolapositions[3][0]++;

            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[3][0] - 1 > Player->position.y && house->show == 1 && snakehealth > 0)
    {
        // if (hayoolapositions[3][0] - 1 > house[2].position.y)
        {
            hayoolapositions[3][0]--;

            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[3][1] + 1 < Player->position.x && house->show == 1 && snakehealth > 0)
    {
        // if (hayoolapositions[3][1] + 1 < house[2].position.x + house[2].width - 1)
        {
            hayoolapositions[3][1]++;

            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[3][1] - 1 > Player->position.x && house->show == 1 && snakehealth > 0)
    {
        // if (hayoolapositions[3][1] - 1 > house[2].position.x)
        {
            hayoolapositions[3][1]--;

            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }
}
void moveundeed(House *house, Player *Player)
{
    if (hayoolapositions[4][0] + 1 < Player->position.y && house->show == 1 && undeedghadam < 6)
    {
        // if (hayoolapositions[4][0] + 1 < house[2].position.y + house[2].height - 1)
        {
            hayoolapositions[4][0]++;
            undeedghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[4][0] - 1 > Player->position.y && house->show == 1 && undeedghadam < 6)
    {
        // if (hayoolapositions[4][0] - 1 > house[2].position.y)
        {
            hayoolapositions[4][0]--;
            undeedghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[4][1] + 1 < Player->position.x && house->show == 1 && undeedghadam < 6)
    {
        // if (hayoolapositions[4][1] + 1 < house[2].position.x + house[2].width - 1)
        {
            hayoolapositions[4][1]++;
            undeedghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }

    if (hayoolapositions[4][1] - 1 > Player->position.x && house->show == 1 && undeedghadam < 6)
    {
        // if (hayoolapositions[4][1] - 1 > house[2].position.x)
        {
            hayoolapositions[4][1]--;
            undeedghadam++;
            mvhayoola = 1; // ke position avaliash ro chap nakone
        }
    }
}
// int ganj(Player *player)
// {

//     int newX = 52;
//     int newY = 12;
//     while (1)
//     {
//         attron(COLOR_PAIR(rang));
//         for (size_t i = 10; i < 30; i++)
//         {
//             for (size_t j = 50; j < 85; j++)
//             {
//                 mvprintw(i, j, ".");
//             }
//         }
//         mvprintw(newY, newX, "@");
//         int ch = getch();

//         if (player->health > 0)
//         {

//             // تعیین جهت حرکت
//             if (ch == 'w')
//             {
//                 newY--;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }

//             else if (ch == 's')
//             {
//                 newY++;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }

//             else if (ch == 'a')
//             {
//                 newX--;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }
//             else if (ch == 'd')
//             {
//                 newX++;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }
//             else if (ch == 'q')
//             {
//                 {
//                     newY--;

//                     newX--;
//                     if (player->energy)
//                     {
//                         player->energy -= difficulty;
//                     }
//                     else
//                     {
//                         player->health -= difficulty;
//                     }
//                 }
//             }
//             else if (ch == 'e')
//             {
//                 newY--;

//                 newX++;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }
//             else if (ch == 'x')
//             {
//                 newX++;
//                 newY++;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }
//             else if (ch == 'z')
//             {
//                 newX--;
//                 newY++;
//                 if (player->energy)
//                 {
//                     player->energy -= difficulty;
//                 }
//                 else
//                 {
//                     player->health -= difficulty;
//                 }
//             }
//         }
//         attroff(COLOR_PAIR(rang));
//         if (ch == 'Q')
//             return 0;
//     }
// }
int checkm()
{
    char m = getch();
    if (m == 'm')
    {
        return 0;
    }
    else
    {
        return checkm();
    }
}
int checkv()
{
    char v = getch();
    if (v == 'V')
    {
        return 0;
    }
    else
    {
        return checkv();
    }
}

int maxWidth, maxHeight;
Player player = {.energy = 1000, .health = 100};

int start_game(int a)
{
    loadPlayer(&player);

    srand(time(NULL));
    int i, numberOfHouses = rand() % 3 + 6; // تعداد خانه‌ها بین 6 تا 8
    House *houses[50];                      // تغییر اندازه آرایه خانه‌ها
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_BLACK, COLOR_YELLOW);
    init_pair(5, COLOR_GREEN, COLOR_YELLOW);
    const char *filename = "player_data.txt";
    int random = rand();
    initscr();
    clear();
    refresh();
    noecho();

    if (a == 0)
    {
        // Player player = {.energy = 1000, .health = 100,.gold=0,.score=0};
        Player *p1 = &player;
        p1->gold = 0;
        p1->score = 0;
        p1->health = 100;
        p1->energy = 1000;
        daggercount = 0;
        wandcount = 0;
        arrowcount = 0;

        tabaghe = 1;
    }

    curs_set(FALSE);
    keypad(stdscr, TRUE);
    time_t firstlogin = time(NULL); 

    // دریافت اندازه صفحه
    getmaxyx(stdscr, maxHeight, maxWidth);

    // ایجاد خانه‌های تصادفی
    for (i = 0; i < numberOfHouses; i++)
    {
        houses[i] = createHouse(maxWidth, maxHeight, houses, i); 
    }

    // تعیین موقعیت اولیه بازیکن در داخل یک خانه
    if (tabaghe == 1)
    {
        House *initialHouse = houses[0];
        player.position.x = initialHouse->position.x + initialHouse->width / 2;
        player.position.y = initialHouse->position.y + initialHouse->height / 2;
    }
    else if (tabaghe <= 4)
    {
        clear();
        refresh();
        House *initialHouse = houses[5];

        player.position.x = initialHouse->position.x + initialHouse->width - 1;
        player.position.y = initialHouse->position.y + initialHouse->height - 3;
    }
    else
    {
        clear();
        mvprintw(20, 30, "you won :)");
        mvprintw(22, 30, "score: %d", player.score);
        mvprintw(23, 30, "gold :%d", player.gold);
        getch();
        clear();
        refresh();
        return 0;
    }

    // رسم خانه‌ها
    clear();
    for (i = 0; i < numberOfHouses; i++)
    {
        drawHouse(&player, houses[i], i, numberOfHouses, door, tabaghe);
    }
    // ba sakht new game item ha bargardan
    for (i = 0; i < numberOfHouses; i++)
    {
        foodpositions[i][0] = 0;
        foodpositions[i][1] = 0;
        goldposition[i][0] = 0;
        goldposition[i][1] = 0;
        daggerposition[i][0] = 0;
        daggerposition[i][1] = 0;
        swordpositions[i][0] = 0;
        swordpositions[i][1] = 0;
        electuary2[i][0] = 0;
        electuary2[i][1] = 0;
        electuary3[i][0] = 0;
        electuary3[i][1] = 0;
        electuary[i][0] = 0;
        electuary[i][1] = 0;
        trapposition[i][0] = 0;
        trapposition[i][1] = 0;
        Wandpositions[i][0] = 0;
        Wandpositions[i][1] = 0;
        Goldposition[i][0] = 0;
        Goldposition[i][1] = 0;
        arrowpositions[i][0] = 0;
        arrowpositions[i][1] = 0;
        hayoolapositions[i][0] = 0;
        hayoolapositions[i][1] = 0;
    }
    mvhayoola = 0;
    giantghadam = 0;
    undeedghadam = 0;
    snakehealth = 20;
    deamonhealth = 5;
    firebreathehealth = 10;
    undeedhealth = 30;
    for (size_t i = 0; i < 1000; i++)
    {
        for (size_t j = 0; j < 2; j++)
        {
            daggeroftade[i][j] = 0;
        }
    }

    for (size_t i = 0; i < 1000; i++)
    {

        for (size_t j = 0; j < 1000; j++)
        {
            corridor[i][j] = 0;
        }
    }

    // for (i = 0; i < numberOfHouses; i++)
    // {

    //     drawgold(houses[i], i);

    //     trap(houses[i], i);

    //     drawsotoon(houses[i], i);

    //     drawraple(houses[i], i);
    //     drawpanjere(houses[i], i);
    //     drawdagger(houses[i], i, random);

    //     drawwand(houses[i], i, random);
    //     drawfood(houses[i], i, random);

    //     drawelectuary(houses[i], i, random);

    //     drawarrow(houses[i], i, random);

    //     drawsword(houses[i], i, random);
    // }

    // اتصال خانه‌ها با راهرو
    // connectHouses(houses, numberOfHouses);
    // رسم بازیکن و وضعیت
    drawPlayer(&player);
    int alaki = 1010101;
    drawStatus(&player, maxHeight, alaki, monsterscore);
    drawBorder(maxWidth, maxHeight);
    for (i = 0; i < numberOfHouses; i++)
    {
        removeezafi(houses[i], door);
    }
    for (i = 0; i < numberOfHouses; i++)
    {
        lasthouse(houses[i]);
    }
    // moshakhas shodan rahroo peymoode shode
    revealcorridor(&player, corridor);
    int musicplay = 1;

    refresh();
    extern int gun;
    while (1)
    {
        meghdar_alert2 = 0;

        meghdar_alert = 0;
        int ch = getch();

        if (ch == 'Q')
        {
            clear();
            refresh();
            if (menu2() == 5)
            {

                return 14;
            }
        }
        // if (ch == 'G')
        // {
        //     clear();
        //     refresh();
        //     ganj(&player);
        // }

        if (ch == 'm')
        {
            // clear();
            // refresh();
            for (i = 0; i < numberOfHouses; i++)
            {
                revealmap(&player, houses[i], i, numberOfHouses);

                drawgold(houses[i], i);

                trap(houses[i], i);
                drawmonster(houses[i], i, random);

                drawsotoon(houses[i], i);

                drawraple(houses[i], i);
                drawpanjere(houses[i], i);
                drawdagger(houses[i], i, random);

                drawwand(houses[i], i, random);
                drawfood(houses[i], i, random);

                drawelectuary(houses[i], i, random);

                drawarrow(houses[i], i, random);

                drawsword(houses[i], i, random);
                removeezafi(houses[i], door);
            }
            connectHouses(houses, numberOfHouses);

            if (checkm() == 0)
                ;
        }
        if (ch == 'V')
        {
            clear();
            refresh();
            Player *p2 = &player;
            mvprintw(4, 4, "player score : %d", p2->score + score);
            mvprintw(5, 4, "player golds : %d", p2->gold + gold);
            mvprintw(6, 4, "player gameplayed : %d", p2->finished + finished);
            mvprintw(7, 4, "player name : %s", usernames[69]);
            mvprintw(8, 4, "player timeplayed : %d", calculateTimeSinceLogin(firstlogin) + timeplayed);

            if (checkv() == 0)
                ;
        }

        if (ch == 'i')
        {
            clear();
            refresh();
            if (menugame() == 5)
            {
                clear();
                refresh();
                break;
            }
        }
        if (ch == 'N')
        {
            clear();
            refresh();
            if (start_game(0) == 0)
            {
                return 0;
            }
        }
        if (ch == 'A')
        {
            player.position.x -= 2;
        }
        if (ch == 'D')
        {
            player.position.x += 2;
        }
        if (ch == 'E')
        {
            player.position.x += 2;
            player.position.y -= 2;
        }
        if (ch == 'B')
        {
            clear();
            refresh();
            tabaghe--;
            House *house = houses[2];
            player.position.x = house[2].position.x + (house[2].width - 1);
            player.position.y = house[2].position.y + (house[2].height - 3);

            return 1;
        }
        House *house = houses[0];

        if (tabaghe == 4 && house->show == 1 && musicplay == 1)
        {
            play_music("music2.mp3");
            musicplay = 0;
        }
        // if (ch == 32)
        {
        }

        // if (ch == 's')
        // { // ذخیره‌سازی با کلید 's'
        //     saveGame(player, houses, numberOfHouses);
        // }
        // if (ch == 'l')
        // { // بارگذاری با کلید 'l'
        //     loadGame(&player, houses, &numberOfHouses, maxWidth, maxHeight);
        // }
        if (movePlayer(&player, ch, houses, numberOfHouses) == 0)
        {
            savePlayer(&player, firstlogin);
            return 0;
        }
        // usleep(300000);
        // refresh();

        damageofmonster(&player, ch);
        clear();

        if (ch == '0' && gun == 404) // Mace
        {
            gun = 0;
            // mvprintw(maxHeight - 3, 55, "Weapon:%s %d", "Dagger", daggercount);
        }
        if (ch == '1' & gun == 404)
        {
            gun = 1;
            // mvprintw(maxHeight - 3, 55, "Weapon:%s %d", "Dagger", daggercount);
        }
        if (ch == '2' && gun == 404)
        {
            gun = 2;

            // mvprintw(maxHeight - 3, 55, "Weapon :Magic wand %d", wandcount);
        }
        if (ch == '3' & gun == 404)
        {
            gun = 3;

            // mvprintw(maxHeight - 3, 55, "Weapon : Normal arrow %d", arrowcount);
        }
        if (ch == '4' && gun == 404)
        {
            gun = 4;

            // if (swordcount == 1024)
            // {
            //     mvprintw(maxHeight - 3, 55, "Weapon : Sword ");
            // }
            // else
            // {
            //     mvprintw(maxHeight - 3, 55, "Weapon : Sword is not available");
            // }
        }
        if (ch == 'W')
        {
            gun = 404;
            // mvprintw(maxHeight - 3, 55, "Weapon:%s %d", "Dagger", daggercount);
        }
        attron(A_BOLD | COLOR_PAIR(1));

        mvprintw(1, maxWidth - strlen("Press 'Q' to quit.") - 3, " Press 'Q' to quit.");
        mvprintw(2, maxWidth - strlen("Press 'i' to open menu.") - 3, " Press 'i' to open menu.");
        attroff(A_BOLD | COLOR_PAIR(1));

        // connectHouses(houses, numberOfHouses);

        redolasthouse(houses, numberOfHouses);
        for (i = 0; i < numberOfHouses; i++)
        {
            lasthouse(houses[i]);
        }

        drawBorder(maxWidth, maxHeight);
        alert(meghdar_alert, &player);
        alert2(meghdar_alert2);

        drawStatus(&player, maxHeight, gun, monsterscore);

        for (i = 0; i < numberOfHouses; i++)
        {
            drawHouse(&player, houses[i], i, numberOfHouses, door, tabaghe);
        }
        revealcorridor(&player, corridor);
        movegiant(houses[2], &player);
        movesnake(houses[3], &player);
        moveundeed(houses[4], &player);

        for (i = 0; i < numberOfHouses; i++)
        {
            if (houses[i]->show == 1)
            {
                // revealmap(&player, houses[i], i, numberOfHouses);
                drawgold(houses[i], i);

                trap(houses[i], i);
                drawmonster(houses[i], i, random);
                drawsotoon(houses[i], i);

                drawpanjere(houses[i], i);
                drawraple(houses[i], i);
                drawdagger(houses[i], i, random);

                drawwand(houses[i], i, random);
                drawfood(houses[i], i, random);

                drawelectuary(houses[i], i, random);

                drawarrow(houses[i], i, random);

                drawsword(houses[i], i, random);
            }
        }
        if (tirlivechap == 1)
        {

            drawtirlivechap(&player);
        }
        if (tirliverast == 1)
        {

            drawtirliverast(&player);
        }
        if (tirlivepaeen == 1)
        {

            drawtirlivepaeen(&player);
        }
        if (tirlivebala == 1)
        {

            drawtirlivebala(&player);
        }

        drawdaggeroftade(daggeroftade);
        drawandoftade(wandoftade);
        drawarrowoftade(arrowoftade);

        drawPlayer(&player);

        mvprintw(2, 3, "👻");
        // for (i = 0; i < numberOfHouses; i++)
        // {
        //     removeezafi(houses[i], door);
        // }
        refresh();
        savePlayerText(&player, monsterscore, username, firstlogin);
        savePlayer(&player, firstlogin);
    }

    endwin();
    return 0;
}

#endif
