#include <stdio.h>
#include <cs50.h>   //add library

int main(void)
{
    string name = get_string("What's your name?\n");  //input

    printf("\nHello, %s!\n", name);  //output
}
