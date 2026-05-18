#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <stddef.h>

//字符串分割
char **str_split(const char *str, char delimiter, int *count);

//去除首尾空格
char *str_trim(char *str);

//类型转换
int str_to_int(const char *str);
double str_to_double(const char *str);

//字符串判断
int str_starts_with(const char *str, const char *prefix);
int str_ends_with(const char *str, const char *suffix);

//释放分割结果的内存
void str_split_free(char **arr, int count);

#endif

