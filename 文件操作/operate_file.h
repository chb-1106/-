#ifndef OPERATE_FILE_H
#define OPERATE_FILE_H

#include <stdio.h>
#include <unistd.h>     // Linux 环境下需要包含的头文件
#include <string.h>
#define Game_data "/mnt/hgfs/C/文件操作/game_data.txt"

//fscanf函数: 从文件中按格式读取数据到变量中
//fprintf函数: 按格式将数据写入文件中

FILE * fopen_file(char *filename, char *mode);
void fclose_file(FILE *fp);
void clear_file(FILE *fp); //清空文件内容
void read_file(FILE *fp, char *content, int size); // 从文件中读取数据到字符串中
void write_file(FILE *fp, char *content, int size); // 写入文件内容
void fgetc_file(FILE *fp); // 读取文件内容(单个字符读取)
void fputc_file(FILE *fp, int c); // 写入文件内容(单个字符写入)
void fgets_file(FILE *fp, char *content, int size); // 读取文件内容(按行读取)
void fputs_file(FILE *fp, char *content); // 写入文件内容(按行写入)
void fseek_file(FILE *fp, long offset, int whence); // 移动文件指针

void file_demo();
void fprint_demo();

#endif // FOPEN_FILE_H
