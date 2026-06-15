#include "operate_file.h"

/*
打开文件
@param filename 文件路径
@param mode 打开模式：
"r" 表示只读模式，文件必须存在
"r+" 表示读写模式，文件必须存在
"w" 表示只写模式，文件不存在则创建，存在则清空
w+" 表示写模式，文件不存在则创建，存在则清空
"a" 表示只写追加模式，文件不存在则创建，存在则追加内容
"a+" 表示读写追加模式，文件不存在则创建，存在则追加内容
@return 文件指针
*/
FILE * fopen_file(char *filename, char *mode)
{
    FILE *fp = fopen(filename, mode);
    if(fp == NULL)
    {
        perror("fopen打开文件失败:");
        return NULL;
    }
    else
    {
        printf("fopen打开文件成功\n");
    }
    return fp;
}

/*
关闭文件
*/
void fclose_file(FILE *fp)
{
    fclose(fp);
}

/*
清空文件
*/
void clear_file(FILE *fp)
{
     if (fp == NULL)
        return;
    // 1. 移动文件指针到文件开头
    fseek(fp, 0, SEEK_SET);
    // 2. 获取文件描述符，截断文件为0字节
    int fd = fileno(fp);
    ftruncate(fd, 0);
}

/*
@brief 读取文件内容(按字节读取)
@param fp 文件指针
@param content 要读取的内容
@param size 要读取的内容长度
*/
void read_file(FILE *fp, char *content, int size)
{
    if (fp == NULL)
        return;
    size_t nmemb = fread(content, size, 1, fp);
    if (nmemb <= 0)
    {
        perror("读文件失败:");
    }
    else
    {
        printf("读到的数据：%s\n", content);
    }
}

/*
写入文件内容
@param fp 文件指针
@param content 要写入的内容
@param size 要写入的内容长度
*/
void write_file(FILE *fp, char *content, int size)
{
    if (fp == NULL)
        return;
    size_t nmemb = fwrite(content, size, 1, fp);
    if (nmemb <= 0)
    {
        perror("写文件失败:");
    }
    else
    {
        printf("写文件成功\n");
    }
}

/*
* @brief 读取文件内容(单个字符读取)
*/
void fgetc_file(FILE *fp)
{
    if (fp == NULL)
        return;
    int c = fgetc(fp);
    if (c == EOF)
    {
        perror("读文件失败:");
    }
    else
    {
        printf("读到的数据：%c\n", c);
    }
}

/*
* @brief 写入文件内容(单个字符写入)
*/
void fputc_file(FILE *fp, int c)
{
    if (fp == NULL)
        return;
    int ret = fputc(c, fp);
    if(ret == EOF)
    {
        perror("写文件失败:");
    }
    else
    {
        printf("写入文件成功\n");
    }
}


/*
@brief 读取文件内容(按行读取)
@param fp 文件指针
@param content 要读取的内容
@param size 要读取的内容长度
*/
void fgets_file(FILE *fp, char *content, int size)
{
    if (fp == NULL)
        return;
    fgets(content, size+1, fp);
    content[strcspn(content, "\n")] = '\0';
    printf("读到的数据：%s\n", content);
}

/**
 * @brief 写入文件内容(按行写入)
 * @param fp 文件指针
 * @param content 要写入的内容
 */
void fputs_file(FILE *fp, char *content)
{
    if (fp == NULL)
        return;
    fputs(content, fp);
    printf("写入文件成功\n");
}

/*
文件偏移
@param fp 文件指针
@param offset 偏移量
@param whence 偏移类型 
@param SEEK_SET 从文件开头偏移
@param SEEK_CUR 从当前位置偏移
@param SEEK_END 从文件末尾偏移
*/
void fseek_file(FILE *fp, long offset, int whence)
{
    if (fp == NULL)
        return;
    int ret = fseek(fp, offset, whence);
    if(ret != 0)
    {
        perror("fseek文件偏移失败:");
    }
    else
    {
        printf("fseek文件偏移成功\n");
    }
}

/*
创建文件
@param filename 文件路径
@return 无
*/
void create_file(char *filename)
{
    FILE *fp = fopen(filename, "w");
    if(fp == NULL)
    {
        perror("create_file创建文件失败:");
        return;
    }
    else
    {
        printf("create_file创建文件成功\n");
    }
    fclose(fp);
}
/*
删除文件
@param filename 文件路径
@return 无
*/
void delete_file(char *filename)
{
    int ret = remove(filename);
    if(ret != 0)
    {
        perror("delete_file删除文件失败:");
    }
    else
    {
        printf("delete_file删除文件成功\n");
    }
}

void file_demo()
{
    char buffer[1024]; // 要读取的内容
    char line[1024] = {"hello world\n"};// 要写入的内容
    char line2[1024] = {"water\n"};
    printf("内容长度：%d\n",(int)strlen(line));

    // create_file(Game_data);
    // FILE *fp = fopen_file(Game_data, "r+");
    // fgets_file(fp, buffer, 1024);
    // clear_file(fp);
    // fputs_file(fp, line); // 写入文件
    // fputs_file(fp, line2); // 写入文件
    // // fseek_file(fp, 0, SEEK_SET); // 从文件开头偏移0
    // rewind(fp);        // 文件偏移量移动到文件开头
    // fgets_file(fp, buffer, strlen(line));
    // fgets_file(fp, buffer, strlen(line2)); // 读取文件

    // fputc_file(fp, 'a'); // 写入文件
    // rewind(fp);        // 文件偏移量移动到文件开头
    // fgetc_file(fp);
    // fclose_file(fp);

    create_file("./1.c"); // 创建文件
    delete_file("./1.c"); // 删除文件
}

#define NAMELEN 20
struct student // 用来存放一个带有一定数据格式的学生信息
{
    char name[NAMELEN];
    char sex;
    int age;
    float stature;
} stu = {0}; // 创建一个结构体变量，并初始化
void fprint_demo()
{
    create_file("./1.txt"); // 创建文件
    FILE *fp = fopen("./1.txt", "r+");
    fprintf(fp, "%s %c %d %f\n", // 按格式写入文件
            stu.name, stu.sex,
            stu.age, stu.stature); 
    rewind(fp);        // 文件偏移量移动到文件开头
    fscanf(fp, "%s %c %d %f",
           stu.name, &(stu.sex),
           &(stu.age), &(stu.stature)); // 从文件中读取数据到结构体变量中
    
    // fprintf(fp, "%s %c %d %f\n",// 打印到标准输出
    //         stu.name, stu.sex,
    //         stu.age, stu.stature);
    printf("%s %c %d %f\n", stu.name, stu.sex, stu.age, stu.stature); // 打印到标准输出
    fclose(fp);
}
