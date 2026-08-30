#include <ncurses.h>

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>
#include "menugame.h"
#ifndef setting_H
#define setting_H
int rang;
int difficulty = 1;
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
} Player;

void saveGame(Player player, House *houses[], int numberOfHouses)
{
    FILE *file;

    // ذخیره‌سازی وضعیت بازیکن
    file = fopen("game_state.txt", "w");
    if (file == NULL)
    {
        perror("Error opening file for saving player state");
        return;
    }
    fprintf(file, "%d %d\n", player.energy, player.health);
    fclose(file);

    // ذخیره‌سازی اطلاعات خانه‌ها
    file = fopen("houses.txt", "w");
    if (file == NULL)
    {
        perror("Error opening file for saving houses");
        return;
    }

    for (int i = 0; i < numberOfHouses; i++)
    {
        fprintf(file, "%d %d %d %d\n", houses[i]->position.x, houses[i]->position.y,
                houses[i]->width, houses[i]->height);
    }
    fclose(file);

    printf("Game saved successfully!\n");
}

void loadGame(Player *player, House *houses[], int *numberOfHouses, int maxWidth, int maxHeight)
{
    FILE *file;

    // بارگذاری وضعیت بازیکن
    file = fopen("game_state.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file for loading player state");
        return;
    }

    fscanf(file, "%d %d\n", &player->energy, &player->health);
    fclose(file);

    // بارگذاری اطلاعات خانه‌ها
    file = fopen("houses.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file for loading houses");
        return;
    }

    int i = 0;
    while (fscanf(file, "%d %d %d %d\n", &houses[i]->position.x, &houses[i]->position.y,
                  &houses[i]->width, &houses[i]->height) != EOF)
    {
        i++;
    }
    *numberOfHouses = i; // تعداد خانه‌ها را به‌روزرسانی می‌کنیم
    fclose(file);

    printf("Game loaded successfully!\n");
}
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
    attroff(A_BOLD);
}
// تابع برای بررسی تداخل خانه‌ها
int checkCollision(House *newHouse, House *houses[], int numHouses, int maxWidth, int maxHeight)
{
    for (int i = 0; i < numHouses; i++)
    {
        if (newHouse == houses[i])
            continue;
        if ((newHouse->position.x < houses[i]->position.x + houses[i]->width && newHouse->position.x + newHouse->width > houses[i]->position.x - 11 &&
             newHouse->position.y < houses[i]->position.y + houses[i]->height &&
             newHouse->position.y + newHouse->height > houses[i]->position.y) ||
            (newHouse->position.x > houses[i]->position.x && newHouse->position.x < houses[i]->position.x + houses[i]->width + 11) || (newHouse->position.y > houses[i]->position.y && newHouse->position.y < houses[i]->position.y + houses[i]->height + 3))
        {
            return 1;
        }
    }
    if (newHouse->position.x + newHouse->width > maxWidth - 3 || newHouse->position.y + newHouse->height > maxHeight - 3 || newHouse->position.x < 3 || newHouse->position.y < 3)
    {
        return 1;
    }
    return 0;
}

// تابع برای ایجاد خانه
House *createHouse(int maxWidth, int maxHeight, House *houses[], int numHouses)
{
    const int margin = 5; // فاصله از حاشیه صفحه
    House *newHouse = malloc(sizeof(House));

    // تنظیم ابعاد خانه
    newHouse->width = rand() % 12 + 17;
    newHouse->height = rand() % 7 + 5;

    // تنظیم موقعیت تصادفی با فاصله از حاشیه
    newHouse->position.x = margin + rand() % (maxWidth - newHouse->width - 2 * margin);
    newHouse->position.y = margin + rand() % (maxHeight - newHouse->height - 2 * margin);

    // چک کردن تداخل با خانه‌های قبلی
    while (checkCollision(newHouse, houses, numHouses, maxWidth, maxHeight))
    {
        newHouse->position.x = margin + rand() % (maxWidth - newHouse->width - 2 * margin);
        newHouse->position.y = margin + rand() % (maxHeight - newHouse->height - 2 * margin);
    }

    return newHouse;
}
int redolasthouse(House *houses[], int numHouses)
{
    int y = houses[numHouses - 1]->position.y;
    for (int x = houses[numHouses - 1]->position.x; x <= houses[numHouses - 1]->position.x + houses[numHouses - 1]->width; x++)
    {
        if (x == houses[numHouses - 1]->position.x && mvinch(y - 1, x) == ' ' == '#')
        {

            mvprintw(houses[numHouses - 1]->position.y, x, "+");
            mvprintw(houses[numHouses - 1]->position.y, x + 1, "+");
        }
        else if (x == houses[numHouses - 1]->position.x + houses[numHouses - 1]->width && mvinch(y - 1, x) == ' ' == '#')
        {

            mvprintw(houses[numHouses - 1]->position.y, x, "+");
            mvprintw(houses[numHouses - 1]->position.y, x - 1, "+");
        }
        else if (mvinch(y - 1, x) == ' ' == '#')
        {
            mvprintw(houses[numHouses - 1]->position.y, x, "+");
        }
        if (x == houses[numHouses - 1]->position.x && mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
        {

            mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
            mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x + 1, "+");
        }
        else if (x == houses[numHouses - 1]->position.x + houses[numHouses - 1]->width && mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
        {

            mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
            mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x - 1, "+");
        }
        else if (mvinch(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height + 1, x) == '#')
        {
            mvprintw(houses[numHouses - 1]->position.y + houses[numHouses - 1]->height - 1, x, "+");
        }
    }
}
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
void revealcorridor(Player *player,int corridor[1000][1000])
{
    if (corridor[player->position.y][player->position.x + 2] == 1)
    {
        mvprintw(player->position.y, player->position.x+2, "#");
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
int revealshode[8] = {0};
void drawHouse(Player *player, House *house, int i, int numhouses)
{
    int x, y;
    if (player->position.x < house->position.x + house->width && player->position.x >= house->position.x && player->position.y < house->position.y + house->height && player->position.y >= house->position.y)
    {
        house->show = 1;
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
    if (house->show == 1)
    {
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
}
void removeezafi(House *house)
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

    // رسم دیوارهای کناری و داخل خانه
}

// تابع برای اتصال خانه‌ها از طریق راهروها

int corridor[1000][1000];
void connectHouses(House *houses[], int numHouses)
{
    int i;
    for (i = 0; i < numHouses - 1; i++)
    {
        House *current = houses[i];
        House *next = houses[i + 1];

        // محاسبه مرکز دیواره‌های عمودی خانه‌ها
        int currentWallX = current->position.x + current->width - 1; // سمت راست داخل خانه
        int currentWallY = current->position.y + current->height / 2;

        int nextWallX = next->position.x; // سمت چپ داخل خانه
        int nextWallY = next->position.y + next->height / 2 - 1;
        // mvprintw(currentWallY, currentWallX, "+");
        // mvprintw(nextWallY, nextWallX, "+");
        // رسم راهرو افقی بین دیواره‌ها
        int x;
        for (x = (currentWallX < nextWallX ? currentWallX : nextWallX); x <= (currentWallX > nextWallX ? currentWallX : nextWallX); x++)
        {
            if (mvinch(currentWallY, x) == ' ') // فقط در فضای خالی رسم کن
            {
                mvprintw(currentWallY, x, "#");
                corridor[currentWallY][x] = 1;
            }
            if (mvinch(currentWallY, x) == '|' && x != (currentWallX > nextWallX ? currentWallX : nextWallX)) // برخورد با دیواره عمودی
            {
                mvprintw(currentWallY, x, "+");
            }
            if (mvinch(currentWallY, nextWallX) == '-') // برخورد با دیواره افقی
            {

                mvprintw(currentWallY, nextWallX + 1, "+");
                mvprintw(currentWallY, nextWallX - 1, "+");
                mvprintw(currentWallY, nextWallX, "+");
            }
        }

        // رسم راهرو عمودی بین دیواره‌ها
        int y;
        for (y = (currentWallY < nextWallY ? currentWallY : nextWallY); y <= (currentWallY > nextWallY ? currentWallY : nextWallY); y++)
        {
            if (mvinch(y, nextWallX) == ' ') // فقط در فضای خالی رسم کن
            {
                mvprintw(y, nextWallX, "#");
                corridor[y][nextWallX] = 1;
            }
            if (mvinch(y, nextWallX) == '-') // برخورد با دیواره افقی
            {
                if (mvinch(y, nextWallX - 1) == ' ' && mvinch(y, nextWallX + 1) == '-')
                {
                    mvprintw(y, nextWallX, "+");
                    mvprintw(y, nextWallX + 1, "+");
                }
                else if (mvinch(y, nextWallX + 1) == ' ' && mvinch(y, nextWallX - 1) == '-')
                {
                    mvprintw(y, nextWallX, "+");
                    mvprintw(y, nextWallX - 1, "+");
                }
                else if (mvinch(y, nextWallX + 1) == ' ' && (mvinch(y - 1, nextWallX) == '|'))
                {
                    mvprintw(y, nextWallX, "+");
                    mvprintw(y, nextWallX - 1, "+");
                }
                else
                {
                    mvprintw(y, nextWallX, "+");
                }
            }
            if (mvinch(nextWallY, currentWallX) == '-')
            {
                mvprintw(nextWallY, nextWallX, "+");
            }
        }
    }
}

// تابع برای رسم بازیکن
void drawPlayer(Player *player)
{

    attron(COLOR_PAIR(rang));

    mvprintw(player->position.y, player->position.x, "@");
    attroff(COLOR_PAIR(rang));
}
int fast = 1;
// تابع برای حرکت بازیکن
int foodcount = 0;
int goldcount = 0;

int use = 1;
extern int click = 1;

void movePlayer(Player *player, int ch, House *houses[], int numHouses)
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

    if (electuaryuse == 1)
    {

        player->health++;
    }
    if (click == 20)
    {
        electuaryuse = 0;
        electuary2use = 0;
        electuary3use = 0;
    }
    if (40 < click && player->health == 10 && player->energy <= 998)
    {
        player->energy += 3;
    }
    if (click > 100)
    {
        click = 0;
    }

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
        // ch = getch(); // دریافت کلید جهت بعد از f
    }
    if (ch == 'f' && fast)
    {
        fastMove = 1;
        ch = getch(); // دریافت کلید جهت بعد از f
    }

    else
    {
        if (player->health > 0)
        {

            // تعیین جهت حرکت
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

    // کاهش انرژی هنگام حرکت

    // حرکت سریع در یک جهت
    if (fastMove && (player->energy >= 5) && player->health)
    {
        player->energy -= 5;

        while (1)
        {
            // بررسی برخورد با دیوارها یا اشیاء

            char nextChar = mvinch(newY, newX);
            if (nextChar == '|' || nextChar == '-' || nextChar == '+' || nextChar == 'O' || nextChar == '=')
                // fastMove=0;
                break;

            // به‌روزرسانی موقعیت بازیکن
            player->position.x = newX;
            player->position.y = newY;

            // حرکت در همان جهت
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
        return; // پایان حرکت سریع
    }
    if (electuary2use == 1 && player->health > 0)
    {
        int x = 2;
        // ch = getch();
        while ((x--) != 0)
        {
            // بررسی برخورد با دیوارها یا اشیاء

            char nextChar = mvinch(newY, newX);
            if (nextChar == '|' || nextChar == '-' || nextChar == 'O' || nextChar == '=' || nextChar == ' ')
            {
                player->energy++;
                click--;
                break;
            }
            // fastMove=0;

            // به‌روزرسانی موقعیت بازیکن
            player->position.x = newX;
            player->position.y = newY;

            // حرکت در همان جهت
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
        return; // پایان حرکت سریع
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

        mvprintw(20, 40, "Game Over! You ran out of health.");
        mvprintw(23, 40, "your  golds: %d", goldcount);

        attroff(A_BOLD | COLOR_PAIR(1) | A_ITALIC);
        refresh();
        getch();  // صبر کردن برای نمایش پیام به مدت 3 ثانیه
        endwin(); // بازگرداندن تنظیمات ترمینال به حالت اولیه
        exit(0);  // خاتمه برنامه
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
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
            break;
        }
    }

    while (foodcount != 0 && player->health != 10)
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
            // getch(); // صبر برای نمایش پیام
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
                    electuary2[i][0] = -1; // غذا حذف می‌شود
                    electuary2[i][1] = -1;
                    break;
                }
            }
            electuary2count++;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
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
                    electuary3[i][0] = -1; // غذا حذف می‌شود
                    electuary3[i][1] = -1;
                    break;
                }
            }
            electuary3count++;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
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
            goldcount = goldcount + 5;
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
            goldcount = goldcount + 20;
            // mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
            // mvprintw(newY, newX, ".");
            // getch(); // صبر برای نمایش پیام
            player->position.x = newX;
            player->position.y = newY;
        }
    }
    /*food position*/
    if (newY == foodpositions[1][0] && newX == foodpositions[1][1] && player->health < 10 && use) // normall food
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
    if (newY == foodpositions[1][0] && newX == foodpositions[1][1] && player->health == 10 && use) // normall food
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
    else if (newY == foodpositions[5][0] && newX == foodpositions[5][1] && player->health == 10 && use) // normall food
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
    else if (newY == foodpositions[5][0] && newX == foodpositions[5][1] && player->health < 10 && use) // normall food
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
    if (nextChar == '#' || nextChar == '+')
    {
        player->position.x = newX;
        player->position.y = newY;
    }

    if (nextChar == '|' || nextChar == '-' || nextChar == ' ' || nextChar == 'O' || nextChar == '=')
    {
        click--;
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
        if (player->energy == 0 && player->health < 10)
        {
            player->health++;
        }
        return;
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
            return;
        }
    }
    // اجازه حرکت در راهروها

    // اگر هر دو انرژی و سلامت صفر شدند، بازی تمام شود
}

// تابع برای نمایش وضعیت انرژی و سلامت بازیکن
void drawStatus(Player *player, int maxHeight, int gun)
{
    attron(A_BOLD | COLOR_PAIR(2) | A_ITALIC);

    mvprintw(maxHeight - 3, 3, "Energy: %d", player->energy);
    mvprintw(maxHeight - 3, 20, "Health: %d", player->health);
    mvprintw(maxHeight - 3, 35, "normal Food: %d", foodcount);
    mvprintw(maxHeight - 3, 55, "gold: %d", goldcount);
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

int maxWidth, maxHeight;
int start_game()
{
    // تنظیم seed برای تولید اعداد تصادفی
    srand(time(NULL));
    int i, numberOfHouses = rand() % 3 + 6; // تعداد خانه‌ها بین 6 تا 8
    House *houses[50];                      // تغییر اندازه آرایه خانه‌ها

    Player player = {.energy = 1000, .health = 10};

    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_BLACK, COLOR_YELLOW);
    init_pair(5, COLOR_GREEN, COLOR_YELLOW);

    int random = rand();
    // مقداردهی اولیه ncurses
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    // دریافت اندازه صفحه
    getmaxyx(stdscr, maxHeight, maxWidth);

    // ایجاد خانه‌های تصادفی
    for (i = 0; i < numberOfHouses; i++)
    {
        houses[i] = createHouse(maxWidth, maxHeight, houses, i); // اصلاح پارامترها
    }

    // تعیین موقعیت اولیه بازیکن در داخل یک خانه
    House *initialHouse = houses[0];
    player.position.x = initialHouse->position.x + initialHouse->width / 2;
    player.position.y = initialHouse->position.y + initialHouse->height / 2;

    // رسم خانه‌ها
    clear();
    for (i = 0; i < numberOfHouses; i++)
    {
        drawHouse(&player, houses[i], i, numberOfHouses);
    }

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
    }
    for (i = 0; i < numberOfHouses; i++)
    {

        drawgold(houses[i], i);

        trap(houses[i], i);

        drawsotoon(houses[i], i);

        drawpanjere(houses[i], i);
        drawdagger(houses[i], i, random);

        drawwand(houses[i], i, random);
        drawfood(houses[i], i, random);

        drawelectuary(houses[i], i, random);

        drawarrow(houses[i], i, random);

        drawsword(houses[i], i, random);
    }

    // اتصال خانه‌ها با راهرو
    connectHouses(houses, numberOfHouses);
    // رسم بازیکن و وضعیت
    drawPlayer(&player);
    int alaki = 1010101;
    drawStatus(&player, maxHeight, alaki);
    drawBorder(maxWidth, maxHeight);
    for (i = 0; i < numberOfHouses; i++)
    {
        removeezafi(houses[i]);
    }
    for (i = 0; i < numberOfHouses; i++)
    {
        lasthouse(houses[i]);
    }
    refresh();
    extern int gun;
    while (1)
    {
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
        if (ch == 'm')
        {
            clear();
            refresh();
            for (i = 0; i < numberOfHouses; i++)
            {
                revealmap(&player, houses[i], i, numberOfHouses);

                drawgold(houses[i], i);

                trap(houses[i], i);

                drawsotoon(houses[i], i);

                drawpanjere(houses[i], i);
                drawdagger(houses[i], i, random);

                drawwand(houses[i], i, random);
                drawfood(houses[i], i, random);

                drawelectuary(houses[i], i, random);

                drawarrow(houses[i], i, random);

                drawsword(houses[i], i, random);
            }
            connectHouses(houses, numberOfHouses);

            int a = getch();
            if (a != 'm')
            {
                for (i = 0; i < numberOfHouses; i++)
                {
                    revealmap(&player, houses[i], i, numberOfHouses);
                    drawgold(houses[i], i);

                    trap(houses[i], i);

                    drawsotoon(houses[i], i);

                    drawpanjere(houses[i], i);
                    drawdagger(houses[i], i, random);

                    drawwand(houses[i], i, random);
                    drawfood(houses[i], i, random);

                    drawelectuary(houses[i], i, random);

                    drawarrow(houses[i], i, random);

                    drawsword(houses[i], i, random);
                }
                connectHouses(houses, numberOfHouses);

                int a = getch();
            }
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

        // if (ch == 's')
        // { // ذخیره‌سازی با کلید 's'
        //     saveGame(player, houses, numberOfHouses);
        // }
        // if (ch == 'l')
        // { // بارگذاری با کلید 'l'
        //     loadGame(&player, houses, &numberOfHouses, maxWidth, maxHeight);
        // }
        movePlayer(&player, ch, houses, numberOfHouses);
        clear();
        if (ch == '0' && gun == 404)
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
        for (i = 0; i < numberOfHouses; i++)
        {
            drawHouse(&player, houses[i], i, numberOfHouses);
        }

        for (i = 0; i < numberOfHouses; i++)
        {
            if (houses[i]->show == 1)
            {

                drawfood(houses[i], i, random);

                trap(houses[i], i);

                drawsotoon(houses[i], i);

                drawpanjere(houses[i], i);

                drawgold(houses[i], i);

                drawelectuary(houses[i], i, random);

                drawdagger(houses[i], i, random);

                drawwand(houses[i], i, random);

                drawarrow(houses[i], i, random);

                drawsword(houses[i], i, random);
            }
        }
        connectHouses(houses, numberOfHouses);
        redolasthouse(houses, numberOfHouses);
        for (i = 0; i < numberOfHouses; i++)
        {
            lasthouse(houses[i]);
        }
        revealcorridor(&player,corridor);
        drawPlayer(&player);
        drawBorder(maxWidth, maxHeight);
        alert(meghdar_alert, &player);
        drawStatus(&player, maxHeight, gun);
        for (i = 0; i < numberOfHouses; i++)
        {
            removeezafi(houses[i]);
        }

        mvprintw(3, 4, "👻");

        refresh();
    }

    endwin();
    return 0;
}
#endif
