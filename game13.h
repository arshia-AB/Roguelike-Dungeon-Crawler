#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#ifndef setting_H
#define setting_H
// #include "setting.h"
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
} House;

typedef struct
{
    Position position;
    int energy;
    int health;
} Player;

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

// تابع برای بررسی تداخل خانه‌ها
int checkCollision(House *newHouse, House *houses[], int numHouses, int maxWidth, int maxHeight)
{
    int i;
    for (i = 0; i < numHouses; i++)
    {
        if (newHouse == houses[i]) // خود خانه را چک نکن
            continue;

        // بررسی تداخل موقعیت‌ها
        if (newHouse->position.x <= houses[i]->position.x + houses[i]->width &&
            newHouse->position.x + newHouse->width >= houses[i]->position.x &&
            newHouse->position.y <= houses[i]->position.y + houses[i]->height &&
            newHouse->position.y + newHouse->height >= houses[i]->position.y)
        {
            return 1; // تداخل وجود دارد
        }
        else if (houses[i]->position.x + houses[i]->width >= maxWidth ||
                 houses[i]->position.y + houses[i]->height >= maxHeight)
        {
            return 1; // خانه‌ها از صفحه خارج می‌شوند
        }
    }
    return 0; // هیچ تداخلی وجود ندارد
}

// تابع برای ایجاد خانه
House *createHouse(int maxWidth, int maxHeight, House *houses[], int numHouses)
{
    const int margin = 5; // فاصله از حاشیه صفحه
    House *newHouse = malloc(sizeof(House));

    // تنظیم ابعاد خانه
    newHouse->width = rand() % 18 + 6;  // عرض خانه بین 6 تا 23
    newHouse->height = rand() % 12 + 6; // ارتفاع خانه بین 6 تا 17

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
int foodPositions[50][2];
int foodPositionscopy[50][2];

int ifood;
void drawfood(House *house, int ifood)
{
    if ((foodPositions[ifood][0] == -1) && (foodPositions[ifood][1] == -1))
    {
        mvaddch(foodPositionscopy[ifood][0], foodPositionscopy[ifood][1], '.');
    }
    else
    {
        foodPositions[ifood][0] = house->position.y + (house->height / 3);
        foodPositions[ifood][1] = house->position.x + (house->width - 2);
        foodPositionscopy[ifood][0] = house->position.y + (house->height / 3);
        foodPositionscopy[ifood][1] = house->position.x + (house->width - 2);
        // ifood++;
        mvaddch(foodPositions[ifood][0], foodPositions[ifood][1], 'F');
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
void drawHouse(House *house)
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
            {

                mvprintw(y, x, "."); // داخل خانه}
            }
        }
        // mvaddch(house->position.y + (house->height / 2), house->position.x + (house->width - 3), 'T');
    }
}

// تابع برای اتصال خانه‌ها از طریق راهروها
void connectHouses(House *houses[], int numHouses)
{
    int i;
    for (i = 0; i < numHouses - 1; i++)
    {
        House *current = houses[i];
        House *next = houses[i + 1];

        // محاسبه مرکز دیواره‌های عمودی خانه‌ها
        int currentWallX = current->position.x + current->width; // سمت راست داخل خانه
        int currentWallY = current->position.y + current->height / 2;

        int nextWallX = next->position.x; // سمت چپ داخل خانه
        int nextWallY = next->position.y + next->height / 2;
        mvprintw(currentWallY, currentWallX, "+");
        mvprintw(nextWallY, nextWallX, "+");
        // رسم راهرو افقی بین دیواره‌ها
        int x;
        for (x = currentWallX; x != nextWallX + (nextWallX > currentWallX ? (-1) : (+1)); x = x + (nextWallX > currentWallX ? (+1) : (-1)))
        {
            if (mvinch(currentWallY, x) == ' ') // فقط در فضای خالی رسم کن
            {
                mvprintw(currentWallY, x, "#");
            }
            if (mvinch(currentWallY, x) == '|') // برخورد با دیواره عمودی
            {
                mvprintw(currentWallY, x, "+");
            }
        }

        // رسم راهرو عمودی بین دیواره‌ها
        int y;
        for (y = currentWallY; y != nextWallY; y = y + (nextWallY > currentWallY ? (+1) : (-1)))
        {
            if (mvinch(y, nextWallX) == ' ') // فقط در فضای خالی رسم کن
            {
                mvprintw(y, nextWallX, "#");
            }
            if (mvinch(y, nextWallX) == '-') // برخورد با دیواره افقی
            {

                mvprintw(y, nextWallX, "+");
            }
        }
        if (currentWallX < nextWallX)
        {
            mvprintw(y, x + 1, "+");
        }
        else
        {
            mvprintw(y, x - 1, "+");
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
void movePlayer(Player *player, int ch, House *houses[], int numHouses)
{

    int newX = player->position.x;
    int newY = player->position.y;
    int fastMove = 0;
    if (player->energy >= 5)
    {
        fast = 1;
    }
    if (ch == 'f' && fast == 0)
    {
        fast = 0;
        mvprintw(2, 12, "your energy is low you cant run till your energy reach at least 5");
        getch();
    }
    // تشخیص حرکت سریع با کلید f
    if (ch == 'f' && fast)
    {
        fastMove = 1;
        ch = getch(); // دریافت کلید جهت بعد از f
    }
    else
    {
        if (player->health)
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
            if (nextChar == '|' || nextChar == '-' || nextChar == '+')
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
    if (fastMove == 1 && player->energy < 5)
    {
        fast = 0;
        mvprintw(2, 12, "your energy is low you cant run till your energy reach at least 5");
        getch();
    }
    refresh();
    if (player->health <= 0)
    {
        clear();
        attron(A_BOLD | COLOR_PAIR(1) | A_ITALIC);

        mvprintw(20, 40, "Game Over! You ran out of energy and health.");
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
            mvprintw(2, 12, "You touched a trap! Health decreased to %d.", player->health);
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
    if (nextChar == 'F' && player->health < 10) // برخورد با T
    {
        nextChar = '.';

        for (int i = 0; i < numHouses; i++)
        {
            if (foodPositions[i][0] == newY && foodPositions[i][1] == newX)
            {
                // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                // getch();
                foodPositions[i][0] = -1; // غذا حذف می‌شود
                foodPositions[i][1] = -1;
                break;
            }
        }
        player->health++;
        mvprintw(2, 12, "You touched a FOOD! Health increasec to %d.", player->health);
        mvprintw(newY, newX, ".");
        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    else if (nextChar == 'F' && player->health == 10) // برخورد با T
    {
        nextChar = '.';

        for (int i = 0; i < numHouses; i++)
        {
            if (foodPositions[i][0] == newY && foodPositions[i][1] == newX)
            {
                // mvprintw(2, 12, "You ate food! Health increased to %d.", player->health);
                // getch();

                foodPositions[i][0] = -1; // غذا حذف می‌شود
                foodPositions[i][1] = -1;
                break;
            }
        }
        if (foodcount < 5)
        {
            foodcount++;
        }

        mvprintw(newY, newX, ".");
        // getch(); // صبر برای نمایش پیام
        player->position.x = newX;
        player->position.y = newY;
    }
    if (nextChar == '#' || nextChar == '+')
    {
        player->position.x = newX;
        player->position.y = newY;
    }
    if (nextChar == '|' || nextChar == '-')
    {
        if (player->energy != 0)
            player->energy++;
        if (player->energy == 0 && player->health < 10)
        {
            player->health++;
        }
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
void drawStatus(Player *player, int maxHeight)
{
    attron(A_BOLD | COLOR_PAIR(2) | A_ITALIC);

    mvprintw(maxHeight - 3, 3, "Energy: %d", player->energy);
    mvprintw(maxHeight - 3, 20, "Health: %d", player->health);
    mvprintw(maxHeight - 3, 35, "Food: %d", foodcount);

    attroff(A_BOLD | COLOR_PAIR(2) | A_ITALIC);
}

int start_game()
{
    // تنظیم seed برای تولید اعداد تصادفی
    srand(time(NULL));
    int i, numberOfHouses = rand() % 3 + 6; // تعداد خانه‌ها بین 6 تا 8
    int maxWidth, maxHeight;
    House *houses[50];                               // تغییر اندازه آرایه خانه‌ها
    Player player = {.energy = 11000, .health = 10}; // مقداردهی اولیه انرژی و سلامت
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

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
        drawHouse(houses[i]);
    }
    for (i = 0; i < numberOfHouses; i++)
    {
        drawfood(houses[i], i);
    }
    for (i = 0; i < numberOfHouses; i++)
    {
        trap(houses[i], i);
    }

    // اتصال خانه‌ها با راهرو
    connectHouses(houses, numberOfHouses);

    // رسم بازیکن و وضعیت
    drawPlayer(&player);
    drawStatus(&player, maxHeight);
    drawBorder(maxWidth, maxHeight);

    refresh();

    while (1)
    {
        int ch = getch();

        if (ch == 'Q')
        {
            clear();
            refresh();
            break;
        }

        movePlayer(&player, ch, houses, numberOfHouses);
        clear();
        attron(A_BOLD | COLOR_PAIR(1));

        mvprintw(1, maxWidth - strlen("Press 'Q' to quit.") - 3, " Press 'Q' to quit.");
        attroff(A_BOLD | COLOR_PAIR(1));
        for (i = 0; i < numberOfHouses; i++)
        {
            drawHouse(houses[i]);
        }

        for (i = 0; i < numberOfHouses; i++)
        {
            drawfood(houses[i], i);
        }
        for (i = 0; i < numberOfHouses; i++)
        {
            trap(houses[i], i);
        }
        connectHouses(houses, numberOfHouses);
        drawPlayer(&player);
        drawBorder(maxWidth, maxHeight);

        drawStatus(&player, maxHeight);
        refresh();
    }

    endwin();
    return 0;
}
#endif
