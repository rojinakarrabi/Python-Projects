#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Gets the name from the user
    string name = get_string("What's your name?");

    // Prints out the salutation plus te name
    printf("Hello, %s\n", name);
}

