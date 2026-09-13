/* countdown -- compliant terminal countdown tool
   Copyright (C) 2025 Liu Xiu <tmarq21@outlook.com>

   SPDX-License-Identifier: GPL-3.0-or-late
 */

#include <errno.h>
#include <getopt.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define VERSION "1.2"
#define USAGE "Usage: %s [OPTION] time\n    --help -h        Display the usage. \n    --version -V        Display the version info. \n    --nocolor -p         Deprecated colors. \n    --quiet -q        Quiet during the countdown\nCountdown on the shell.\nPrint color numbers.\nThe default time is 60 second.\nThank for use!\nif you have any objection, please send an email to tmarq21@outlook.com!\n"

static const struct option long_options[] = {
    {
        "help", 
        no_argument, 
        NULL, 
        'h'
    },
    {
        "version", 
        no_argument, 
        NULL, 
        'V'
    },
    {
        "nocolor",
        no_argument,
        NULL,
        'p'
    },
    {
        "quiet",
        no_argument,
        NULL,
        'q',
    },
    {
        NULL, 
        0, 
        NULL, 
        0
    }
};

extern int print_color_number(int number, int IsTurnOnColor);

int DIMR(const char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] < '0' || str[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) { 
    int opt;
    int IsTurnOnColor = 1;
    int IsTurnOnSound = 1;
    while ((opt = getopt_long(argc, argv, "hpqV", long_options, NULL)) != -1) {
        switch (opt) {
            case 'h':
                fprintf(stderr, USAGE, argv[0]);
                return 0;
                break;
            case 'p':
                IsTurnOnColor = 0;
                break;
            case 'q':
                IsTurnOnSound = 0;
		break;
            case 'V':
                printf("Countdown %s\n", VERSION);
                return 0;
                break;
        }
    }

    /* 
    You can input a number. 
    But do not input a negative and any letters! 
     */


    int count = 60;
    int second = 1;
    for (int i = 0; i < argc; i++) {
        if (DIMR(argv[i])) count = atoi(argv[i]);
    }

    for (int i = count; i > 0; i--) {
        /*
        Display color number.
        Then ring a bell and clean the display.
        If the program cleanup failed, It will take a warning.
        I am not good at English. Because I am a Chinese kid. Please forgive.
         */


        print_color_number(i, IsTurnOnColor);
        if (IsTurnOnSound) putchar('\a');
        sleep(second);
        fflush(stdout);
        int system_return = system("clear");
        if (system_return != 0) {
            perror("\033[95mWarning: \033[0m");
        }
    }
    return 0;
}
