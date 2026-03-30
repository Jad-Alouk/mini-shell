#ifndef COMS_H
#define COMS_H

#define STD_BUFSZ 1024
#define TOK_BUFSZ 64
#define TOK_DELIM " \t\r\n\a"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

void shell_loop(void);

#endif