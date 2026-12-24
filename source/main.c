
#include <nds.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    consoleDemoInit();

    printf("\x1b[5;8H MINI CITY\n");
    printf("\x1b[8;4H Nintendo DS Edition\n");
    printf("\x1b[12;3H First Development Test\n");
    printf("\x1b[16;2H Welcome to your city!\n");

    while (1)
    {
        swiWaitForVBlank();
        scanKeys();
    }

    return 0;
}
