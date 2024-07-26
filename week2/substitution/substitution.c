#include <cs50.h>

    #include <stdio.h>

    #include <ctype.h>

    #include <string.h>

    int main(int argc, string argv[])

   {
        string alphabet= "abcdefghijklmnopqrstuvwxyz";

if(argc != 2)
{
    printf("missing/more than 1 command-line argument\n");
    return 1;
}

//check if there are 26 characters
int a= strlen(argv[1]);

if(a!=26)
{
    printf("key must contain 26 characters\n");
    return 1;
}


//Check if characters are all alphabetic
for(int i=0, n=strlen(argv[1]); i<n; i++)
{
    if(!isalpha(argv[1][i]))
    {
        printf("only alphabetic characters allowed\n");
        return 1;
    }

    //check if each letter appear only once

    for(int j=1; j<n; j++)
    {
        if(argv[1][i]==argv[1][j])
        {
            printf("repeated alphabets not allowed\n");
            return 1;
        }
        }
}


//prompt user for plaintext

string b= get_string("plaintext: \n");

int m=strlen(b);

char ciphertxt[m+1];


//find out the alphabetical position of each character in string b (i.e character c in string b has alphabetical position of 3)

for(int k=0; k<m; k++)
{
    for(int p=0, q=strlen(alphabet); p<q; p++)
    {
        if(b[k]==alphabet[p])
        {
            ciphertxt[k]= tolower(argv[1][p]);

            break;
    }

    else if(b[k]==(alphabet[p]-32))
    {
        ciphertxt[k]= toupper(argv[1][p]);
        break;
    }

    else
    {
        ciphertxt[k]= b[k];
    }

}

    }

    ciphertxt[m]='\0';

    //print ciphertext

printf("ciphertext: %s\n", ciphertxt);
return 0;
    }
