#pragma once

// Copies text into a char array of size 50 (our name arrays)
inline void copyText(char dest[], const char src[])
{
    int i = 0;
    while (src[i] != '\0' && i < 49)
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}
