#ifndef CONVERT_H
#define CONVERT_H

#include <stdint.h>

static const char *base_strings[100] = {
    "00", "01", "02", "03", "04", "05", "06", "07", "08", "09",
    "10", "11", "12", "13", "14", "15", "16", "17", "18", "19",
    "20", "21", "22", "23", "24", "25", "26", "27", "28", "29",
    "30", "31", "32", "33", "34", "35", "36", "37", "38", "39",
    "40", "41", "42", "43", "44", "45", "46", "47", "48", "49",
    "50", "51", "52", "53", "54", "55", "56", "57", "58", "59",
    "60", "61", "62", "63", "64", "65", "66", "67", "68", "69",
    "70", "71", "72", "73", "74", "75", "76", "77", "78", "79",
    "80", "81", "82", "83", "84", "85", "86", "87", "88", "89",
    "90", "91", "92", "93", "94", "95", "96", "97", "98", "99"};

static inline int calc_digit_count(const uint64_t number)
{
    if (number < 10ULL)
        return 1;
    if (number < 100ULL)
        return 2;
    if (number < 1000ULL)
        return 3;
    if (number < 10000ULL)
        return 4;
    if (number < 100000ULL)
        return 5;
    if (number < 1000000ULL)
        return 6;
    if (number < 10000000ULL)
        return 7;
    if (number < 100000000ULL)
        return 8;
    if (number < 1000000000ULL)
        return 9;
    if (number < 10000000000ULL)
        return 10;
    if (number < 100000000000ULL)
        return 11;
    if (number < 1000000000000ULL)
        return 12;
    if (number < 10000000000000ULL)
        return 13;
    if (number < 100000000000000ULL)
        return 14;
    if (number < 1000000000000000ULL)
        return 15;
    if (number < 10000000000000000ULL)
        return 16;
    if (number < 100000000000000000ULL)
        return 17;
    if (number < 1000000000000000000ULL)
        return 18;
    if (number < 10000000000000000000ULL)
        return 19;
    return 20;
}

static inline int number_to_string(char *string, uint64_t number)
{
    if (number == 0)
    {
        string[0] = '0';
        string[1] = '\n';
        return 1;
    }

    const int digit_count = calc_digit_count(number);
    int i = digit_count - 1;
    string[digit_count] = '\n';

    while (number >= 100)
    {
        uint64_t chunk = number % 100;
        number /= 100;

        string[i] = base_strings[chunk][1];
        string[i - 1] = base_strings[chunk][0];
        i -= 2;
    }

    if (number >= 10)
    {
        string[i] = base_strings[number][1];
        string[i - 1] = base_strings[number][0];
    }
    else
    {
        string[i] = (char)('0' + number);
    }

    return digit_count;
}

#endif
