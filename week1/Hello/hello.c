#include <stdio.h>
#include <cs50.h>  //add library

int main(void)
{
    string name = get_string("what is your name? \n");  //input
    printf("hello, %s\n", name);   //output
}
