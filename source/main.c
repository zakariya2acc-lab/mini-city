
#include <nds.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    consoleDemoInit();

    iprintf("\x1b[5;8H MINI CITY");
    iprintf("\x1b[8;4H Nintendo DS Edition");
    iprintf("\x1b[12;3H First Development Test");
    iprintf("\x1b[16;2H Welcome to your city!");

    while (1)
    {
        swiWaitForVBlank();
        scanKeys();
    }

    return 0;
}
