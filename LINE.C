#include <stdio.h>
#include <conio.h>
#include <graphics.h>
#include <dos.h>

void drawTrack(void)
{
    setcolor(WHITE);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    rectangle(80, 90, 560, 390);

    setcolor(YELLOW);
    outtextxy(100, 65, "QUADRANT 1");
    outtextxy(430, 65, "QUADRANT 2");
    outtextxy(100, 400, "QUADRANT 3");
    outtextxy(430, 400, "QUADRANT 4");

    setcolor(LIGHTCYAN);
    outtextxy(190, 25, "LINE FOLLOWING ROBOT");
    outtextxy(190, 450, "Press any key to stop");
}

void drawRobot(int x, int y)
{
    setcolor(LIGHTGREEN);
    setfillstyle(SOLID_FILL, LIGHTGREEN);
    bar(x - 15, y - 10, x + 15, y + 10);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    fillellipse(x, y - 13, 4, 4);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(x - 19, y - 8, x - 15, y + 8);
    bar(x + 15, y - 8, x + 19, y + 8);
}

void showPosition(int x, int y)
{
    cleardevice();
    drawTrack();
    drawRobot(x, y);
    delay(35);
}

int main(void)
{
    int gd = DETECT, gm;
    int x, y;

    initgraph(&gd, &gm,
      "C:\\Users\\ADMIN\\AppData\\Local\\Programs\\TurboCPP\\TURBOC3\\BGI");

    while (!kbhit())
    {
        /* Top side: move right */
        for (x = 100; x <= 540; x += 4)
        {
            if (kbhit()) goto finish;
            showPosition(x, 110);
        }

        /* Right side: move down */
        for (y = 110; y <= 370; y += 4)
        {
            if (kbhit()) goto finish;
            showPosition(540, y);
        }

        /* Bottom side: move left */
        for (x = 540; x >= 100; x -= 4)
        {
            if (kbhit()) goto finish;
            showPosition(x, 370);
        }

        /* Left side: move up */
        for (y = 370; y >= 110; y -= 4)
        {
            if (kbhit()) goto finish;
            showPosition(100, y);
        }
    }

finish:
    if (kbhit())
        getch();

    cleardevice();
    setcolor(YELLOW);
    outtextxy(230, 220, "ROBOT STOPPED");
    getch();

    closegraph();
    return 0;
}
