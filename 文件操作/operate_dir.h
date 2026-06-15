#ifndef OPERATE_DIR_H
#define OPERATE_DIR_H

#include <stdio.h>
#include <unistd.h>     // Linux 环境下需要包含的头文件
#include <string.h>
#include <dirent.h>     //目录IO专属头文件
#include <sys/types.h>    // mode_t, off_t, pid_t 等类型
#include <sys/stat.h>     // stat(), mkdir(), struct stat 等函数

#define DIR_NAME "/mnt/hgfs/C/文件操作" //目录路径

DIR *open_dir(const char *dir_name);
void closed_dir(DIR *dp); //关闭目录
int change_dir(const char *dir_name); //改变当前工作目录
int create_dir(const char *dir_name, mode_t mode); //创建目录
int delete_dir(const char *dir_name); //删除目录
struct dirent *read_dir(DIR *dp); //读取目录
int get_file_attr(const char *file_name, struct stat *st); //获取文件属性
int judge_file_type(struct stat *st); //判断文件类型
char *get_file_suffix(const char *file_name, char *suffix); //获取文件后缀类型
void dir_demo(); //目录操作示例

#endif // OPERATE_DIR_H