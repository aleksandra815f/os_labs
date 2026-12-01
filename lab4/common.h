#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include "contracts.h"

void write_str(int fd, const char *str);
char *read_dynamic_line(int fd, int *eof_flag);
void process_command_line(const char *line, sin_integral_func integral_fn, sort_func sort_fn);

#endif 
