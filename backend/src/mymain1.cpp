#include "include/header.h"
#include <iostream>
#include <cstring>

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Usage: myletters <word>\n";
        return 1;
    }

    AlphaBits letters;

    char buffer[512];
    strcpy(buffer, argv[1]);

    // set the bits
    for (char *s = buffer; *s; s++)
        letters.set(*s);

    // print the results
    cout << "The letters used were: ";
    for (char c = 'a'; c <= 'z'; c++)
        if (letters.is_set(c))
            cout << c << ' ';
    cout << endl;

    // clear the bits
    letters.clear();
}