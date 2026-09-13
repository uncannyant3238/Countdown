/* countdown -- compliant terminal countdown tool
   Copyright (C) 2025 Liu Xiu <tmarq21@outlook.com>

   SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdio.h>
#include <string.h>

void print_color_number(int number, int IsTrunOnColor) { /* Create color number */
    int colors[10] = {
        0,
        31,
        91,
        33,
        32,
        36,
        34,
        35,
        95,
        90
    };
    char str_number[32] = "";
    snprintf(str_number, sizeof(str_number), "%d", number);
    for (int i = 0; i < strlen(str_number); i++) {
        int a_number = str_number[i] - '0';
        int number_color = 0;
        if (IsTrunOnColor) {
            number_color = colors[a_number];
        }
        printf("\033[%dm%d\033[0m", number_color, a_number);
    }
    putchar('\n');
}
