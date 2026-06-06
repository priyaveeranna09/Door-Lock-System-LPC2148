#include <lpc214x.h>
#include <string.h>
#include "timerdelay.h"
#include "lcd.h"
#include "keypad.h"

#define bit(x) (1 << x)

char flag = 0;
char pwd[5] = "3333";

void lock(void);
void delay(unsigned int time);

void delay(unsigned int time)
{
    unsigned int i, j;

    for(i = 0; i < time; i++)
    {
        for(j = 0; j < 6000; j++);
    }
}

int main(void)
{
    char key[5];
    int con = 0;

    lcd_init();

    lcd_cmd(0x01);
    lcd_string("Press 1 to");

    lcd_cmd(0xC0);
    lcd_string("change pwd");

    flag = get_key();

    if(flag == '1')
    {
        lcd_cmd(0x01);
        lcd_string("New pwd:");

        for(con = 0; con < 4; con++)
        {
            pwd[con] = get_key();
            lcd_string("*");
        }

        pwd[con] = '\0';
    }

    while(1)
    {
        lcd_cmd(0x01);
        lcd_string("Password:");

        for(con = 0; con < 4; con++)
        {
            key[con] = get_key();
            lcd_string("*");
        }

        key[con] = '\0';

        if(strcmp(key, pwd) != 0)
        {
            lcd_cmd(0x01);
            lcd_string("Wrong Password");

            delay(1000);
        }
        else
        {
            lock();
        }
    }
}

void lock(void)
{
    IO0DIR |= bit(19) | bit(20);

    lcd_cmd(0x01);
    lcd_string("Lock Opening");

    IO0SET |= bit(19);

    delay(500);

    IO0CLR |= bit(19);

    delay(1000);

    lcd_cmd(0x01);
    lcd_string("Lock Closing");

    IO0SET |= bit(20);

    delay(500);

    IO0CLR |= bit(20);
}