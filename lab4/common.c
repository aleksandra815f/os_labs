#include "common.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void write_str(int fd, const char *str) {
    if (str == NULL) {
        return;
    }
    size_t len = strlen(str);
    size_t total_written = 0;
    while (total_written < len) {
        ssize_t written = write(fd, str + total_written, len - total_written);
        if (written < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        total_written += (size_t)written;
    }
}

char *read_dynamic_line(int fd, int *eof_flag) {
    size_t capacity = 128;
    size_t length = 0;
    char *buffer = malloc(capacity);
    if (buffer == NULL) {
        return NULL;
    }

    *eof_flag = 0;
    while (1) {
        char ch;
        ssize_t bytes_read = read(fd, &ch, 1);
        if (bytes_read < 0) {
            if (errno == EINTR) {
                continue;
            }
            free(buffer);
            return NULL;
        }
        if (bytes_read == 0) {
            *eof_flag = 1;
            if (length == 0) {
                free(buffer);
                return NULL;
            }
            break;
        }
        if (ch == '\n') {
            break;
        }
        if (length + 1 >= capacity) {
            capacity *= 2;
            char *resized = realloc(buffer, capacity);
            if (resized == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = resized;
        }
        buffer[length++] = ch;
    }

    buffer[length] = '\0';
    return buffer;
}

static const char *skip_spaces(const char *ptr) {
    while (*ptr != '\0' && isspace((unsigned char)*ptr)) {
        ptr++;
    }
    return ptr;
}

static int parse_strict_float(const char **cursor, float *out_val) {
    const char *start = skip_spaces(*cursor);
    if (*start == '\0') {
        return 0;
    }
    errno = 0;
    char *end = NULL;
    float val = strtof(start, &end);
    if (end == start || errno == ERANGE || !isfinite(val)) {
        return 0;
    }
    if (*end != '\0' && !isspace((unsigned char)*end)) {
        return 0;
    }
    *out_val = val;
    *cursor = end;
    return 1;
}

static int parse_strict_int(const char **cursor, int *out_val) {
    const char *start = skip_spaces(*cursor);
    if (*start == '\0') {
        return 0;
    }
    errno = 0;
    char *end = NULL;
    long val = strtol(start, &end, 10);
    if (end == start || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        return 0;
    }
    if (*end != '\0' && !isspace((unsigned char)*end)) {
        return 0;
    }
    *out_val = (int)val;
    *cursor = end;
    return 1;
}

void process_command_line(const char *line, sin_integral_func integral_fn, sort_func sort_fn) {
    const char *cursor = skip_spaces(line);
    if (*cursor == '\0') {
        return;
    }

    int cmd = 0;
    if (!parse_strict_int(&cursor, &cmd)) {
        write_str(STDERR_FILENO, "Ошибка: неверный формат команды.\n");
        return;
    }

    if (cmd == 1) {
        float a = 0.0f, b = 0.0f, e = 0.0f;
        if (!parse_strict_float(&cursor, &a) ||
            !parse_strict_float(&cursor, &b) ||
            !parse_strict_float(&cursor, &e)) {
            write_str(STDERR_FILENO, "Ошибка: требуются 3 корректных числа (a, b, e).\n");
            return;
        }
        if (*skip_spaces(cursor) != '\0') {
            write_str(STDERR_FILENO, "Ошибка: слишком много аргументов для команды 1.\n");
            return;
        }
        if (e <= 0.0f) {
            write_str(STDERR_FILENO, "Ошибка: шаг интегрирования e должен быть больше 0.\n");
            return;
        }

        float result = integral_fn(a, b, e);
        if (!isfinite(result)) {
            write_str(STDERR_FILENO, "Ошибка: слишком маленький шаг или некорректный диапазон.\n");
            return;
        }

        char out_buf[128];
        snprintf(out_buf, sizeof(out_buf), "Результат sin_integral: %.6f\n", result);
        write_str(STDOUT_FILENO, out_buf);

    } else if (cmd == 2) {
        size_t capacity = 16;
        size_t count = 0;
        int *numbers = malloc(capacity * sizeof(int));
        if (numbers == NULL) {
            write_str(STDERR_FILENO, "Ошибка выделения памяти.\n");
            return;
        }

        while (*skip_spaces(cursor) != '\0') {
            int val = 0;
            if (!parse_strict_int(&cursor, &val)) {
                write_str(STDERR_FILENO, "Ошибка: некорректное целое число или переполнение int.\n");
                free(numbers);
                return;
            }
            if (count >= capacity) {
                capacity *= 2;
                int *resized = realloc(numbers, capacity * sizeof(int));
                if (resized == NULL) {
                    write_str(STDERR_FILENO, "Ошибка выделения памяти.\n");
                    free(numbers);
                    return;
                }
                numbers = resized;
            }
            numbers[count++] = val;
        }

        if (count == 0) {
            write_str(STDERR_FILENO, "Ошибка: передайте хотя бы одно число для сортировки.\n");
            free(numbers);
            return;
        }

        sort_fn(numbers, count);

        write_str(STDOUT_FILENO, "Отсортированный массив:");
        char num_buf[32];
        for (size_t i = 0; i < count; ++i) {
            snprintf(num_buf, sizeof(num_buf), " %d", numbers[i]);
            write_str(STDOUT_FILENO, num_buf);
        }
        write_str(STDOUT_FILENO, "\n");
        free(numbers);

    } else {
        write_str(STDERR_FILENO, "Ошибка: неизвестная команда.\n");
    }
}
