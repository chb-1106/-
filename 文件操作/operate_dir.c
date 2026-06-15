#include "operate_dir.h"

/*
*打开目录
*@param dir_name 目录路径
*@return 目录描述符
*/
DIR *open_dir(const char *dir_name)
{
    DIR *dp = opendir(dir_name);
    if(dp == NULL)
    {
        perror("opendir打开目录失败:");
        return NULL;
    }
    else
    {
        printf("opendir打开目录成功\n");
    }
    return dp;
}

/*
*@param dp 目录描述符
*/
void closed_dir(DIR *dp)
{
    closedir(dp);
    printf("closedir关闭目录成功\n");
}

/*
*切换路径
*@param dir_name 路径
*@return 0 成功 -1 失败
*/
int change_dir(const char *dir_name)
{ 
    int ret = chdir(dir_name);
    if(ret == -1)
    {
        perror("chdir切换目录失败:");
        return -1;
    }
    else
    {
        printf("chdir切换目录成功\n");
        return 0;
    }
}

/*
*创建目录
*@param dir_name 目录名
*@param mode 权限
*@return 0 创建成功 -1 创建失败
*/
int create_dir(const char *dir_name, mode_t mode)
{
    int ret = mkdir(dir_name, mode);
    if(ret == -1)
    {
        perror("mkdir创建目录失败:");
        return -1;
    }
    else
    {
        printf("mkdir创建目录成功\n");
        return 0;
    }
}

/*
*删除目录
*@param dir_name 目录名
*@return 0 删除成功 -1 删除失败
*/
int delete_dir(const char *dir_name)
{
    int ret = rmdir(dir_name);
    if(ret == -1)
    {
        perror("rmdir删除目录失败:");
        return -1;
    }
    else
    {
        printf("rmdir删除目录成功\n");
        return 0;
    }
}

/*
*读取目录
*@param dp 目录描述符
*@return 目录项指针
*/
struct dirent *read_dir(DIR *dp)
{
    struct dirent *dirp = readdir(dp);
    if(dirp == NULL)
    {
        perror("readdir读取目录失败:");
        return NULL;
    }
    else
    {
        printf("readdir读取目录成功\n");
        return dirp;
    }
}

/*
*获取文件属性
*@param file_name 文件名
*@param st 文件属性结构体指针
*@return 0 成功 -1 失败
*/
int get_file_attr(const char *file_name, struct stat *st)
{
    int ret = stat(file_name, st);
    if(ret == -1)
    {
        perror("stat获取文件属性失败:");
        return -1;
    }
    else
    {
        printf("stat获取文件属性成功\n");
        return 0;
    }
}

/*
*判断文件类型
*@param st 文件属性结构体指针
*@return 0 普通文件 1 目录 2 其他文件
*/

int judge_file_type(struct stat *st)
{
    if(S_ISREG(st->st_mode))//普通文件
    {
        return 0;
    }
    else if(S_ISDIR(st->st_mode))//目录
    {
        return 1;
    }
    else
    {
        return 2;
    }
}

/*
*获取文件后缀类型
*@param file_name 文件名
*@param suffix 文件后缀指针
*@return 文件后缀指针
*/
char *get_file_suffix(const char *file_name, char *suffix)
{
    char *p = strrchr(file_name, '.');
    if(p == NULL)
    {
        return NULL;
    }
    else
    {
        strcpy(suffix, p);
        return suffix;
    }
}

void dir_demo()
{
    DIR *dirp = open_dir(DIR_NAME);
    char file_name[100];
    
    if(dirp == NULL)
    {
        printf("打开目录失败\n");
    }
    struct dirent *dir;
    struct stat st;//获取文件属性
    while((dir = readdir(dirp)) != NULL)
    {
        printf("文件名:%s\n", dir->d_name);
        strcpy(file_name, DIR_NAME);
        strcat(file_name, "/");//拼接目录分隔符
        strcat(file_name, dir->d_name);//拼接文件路径
        get_file_attr(file_name, &st);
        int type = judge_file_type(&st);
        char suffix[100];
        get_file_suffix(file_name, suffix);
        printf("文件后缀:%s\n", suffix);
        if(type == 0)
        {
            printf("%s: 普通文件\n", dir->d_name);
        }
        else if(type == 1)
        {
            printf("%s: 目录\n", dir->d_name);
        }
        else
        {
            printf("%s: 其他文件\n", dir->d_name);
        }
    }
    closedir(dirp);
}
