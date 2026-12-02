#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/stat.h>
#include<locale.h>
#include<pwd.h>
#include<grp.h>
#include<unistd.h>
#include<time.h>
#include<locale.h>
#include<dirent.h>

#define CU "\033[1m"

#define HONG "\033[1;31m"
#define LV "\033[1;32m"
#define HUANG "\033[1;33m"
#define LAN "\033[1;34m"
#define ZI "\033[1;35m"
#define QING "\033[1;36m"
#define END "\033[0m"

typedef struct divide  // 用结构体储存分类 保留stat信息
{
    char* path;
    struct stat st;
} DVD;

typedef struct content  // 用结构体储存打开目录里的文件 存入stat信息
{
    char path[512];
    char name[256];
    struct stat st;
} CON;

int cmp_name(const void* a, const void* b); // 字典序比较函数声明
int cmp_time(const void* a, const void* b); // 时间序比较函数声明
void opposite(DVD* docs, int n_docs); // 倒序函数声明
void maxlen(unsigned long long data, int* max);  // 比较、更新最大值函数声明
void modetransfer(mode_t mode, char* str);  // 类型和权限翻译函数声明
void content(DVD* coms,int a_flag,int t_flag,int r_flag,int R_flag,
    int i_flag,int s_flag,int l_flag,int th,int sametypeNUM,int n_docs); //处理目录类的函数声明
int CON_name(const void* a, const void* b); //字典序 文件类
int CON_time(const void* a, const void* b); //时间序文件类
int cmp_name_r(const void* a, const void* b);
int cmp_time_r(const void* a, const void* b);
int CON_name_r(const void* a, const void* b);
int CON_time_r(const void* a, const void* b);

int main(int argc, char* argv[]) {
    // printf("hello world!\n");
    // printf("--------------------\n");

    // // 终端输入检测 ———报告
    // printf("终端接收参数统计：\n");
    // printf("argc=%d\n", argc);
    // for (int i = 0; i < argc; i++) {
    //     printf("%s\n", argv[i]);
    // }
    // printf("--------------------\n");

    // 选项统计 (假设 参数只有-a等-加字母的选项参数，和路径参数，且用户不会输错)
    int a_flag = 0;
    int l_flag = 0;
    int R_flag = 0;
    int t_flag = 0;
    int r_flag = 0;
    int i_flag = 0;
    int s_flag = 0;
    // 路径统计与保存
    char* paths[500];
    int n_paths = 0;

    for (int i = 1; i < argc; i++) 
    {
        char* arg = argv[i];

        if(arg[0]=='-')
        {
            for (int j = 1; arg[j] != '\0';j++)
            {
                switch(arg[j])
                {
                    case 'a': a_flag = 1; break;
                    case 'l': l_flag = 1; break;
                    case 'R': R_flag = 1; break;
                    case 't': t_flag = 1; break;
                    case 'r': r_flag = 1; break;
                    case 'i': i_flag = 1; break;
                    case 's': s_flag = 1; break;
                    default:
                        printf("ls: 无效的选项 -- %c\n请尝试执行 \"ls --help\" 来获取更多信息。\n", arg[j]);
                        return 0;
                }
            }
        }
        else
        {
            paths[n_paths] = arg;
            n_paths++;
        }

    }
    // 若无路径参数输入，则给路径数组中补充“默认当前路径”
    if(!n_paths)
    {
        paths[n_paths] = ".";
        n_paths++;
    }

    // 参数和路径读取结果 ———报告
    // printf("选项激活状态统计：\na:%d\nl:%d\nR:%d\nt:%d\nr:%d\ni:%d\ns:%d\n", 
    //     a_flag, l_flag, R_flag, t_flag,r_flag, i_flag, s_flag);
    // printf("路径统计：\n");
    // printf("路径数：%d\n", n_paths);
    // for (int i = 0; i < n_paths; i++) 
    // {
    //     printf("%s\n", paths[i]);
    // }
    // printf("--------------------\n");

    // 循环处理(分类)路径读取的字符串数组
    // struct stat pathstat[n_paths]; //优化掉，直接在for中创建临时变量，分给分类结构体数组

    // 此处定义结构体，放在了main函数前，向前回看结构体
    DVD docs[500];
    int n_docs = 0;
    DVD coms[500];
    int n_coms = 0;

    // printf("stat判断分类:\n");

    for (int i = 0; i < n_paths; i++) 
    {
        struct stat pathstat; // 优化后的临时变量
        // 调用stat,同时判失败
        if(lstat(paths[i],&pathstat)==-1)
        {
            perror("lstat");
            printf("%s\n", paths[i]);
            continue;
        }
        // 判路径类型 并分类
        if(S_ISREG(pathstat.st_mode))
        {
            //printf("这是个普通文件:     %s\n",paths[i]);
            docs[n_docs].path = paths[i];
            docs[n_docs].st = pathstat;
            n_docs++;
        }
        else if (S_ISDIR(pathstat.st_mode)) 
        {
            //printf("这是个目录:         %s\n", paths[i]);
            coms[n_coms].path = paths[i];
            coms[n_coms].st = pathstat;
            n_coms++;
        }
        else
        {
            printf("未定义该类型的分类：  %s\n", paths[i]);
        }
    }

    //路径分类结果 ——报告
    // printf("\n文件类分类结果：数量：%d\n", n_docs);
    // for (int i = 0; i < n_docs; i++) 
    // {
    //     printf("%s\n",docs[i].path);
    // }
    // printf("目录类分类结果：数量：%d\n", n_coms);
    // for (int i = 0; i < n_coms; i++) 
    // {
    //     printf("%s\n",coms[i].path);
    // }
    // printf("--------------------\n");

    // 处理文件类：1.排序（考虑参数：-t -r）
    setlocale(LC_COLLATE, "");// 优化字典序：仿ls(中文在前，不区分大小写)
    if(t_flag)
    {           // 时间顺序从新到旧
        if(r_flag)
        {
            qsort(docs, n_docs, sizeof(DVD), cmp_time_r);
        }
        else
        {
            qsort(docs, n_docs, sizeof(DVD), cmp_time);
        }
    }
    else
    {           // 字典序
        if(r_flag)
        {
            qsort(docs, n_docs, sizeof(DVD), cmp_name);
        }
        else
        {
            qsort(docs, n_docs, sizeof(DVD), cmp_name);
        }
        
    }

    // if(r_flag)
    // {           // 倒序
    //     opposite(docs, n_docs);
    // }

    // 文件类排序结果 ——报告
    // printf("文件类排序结果:\n");
    // for (int i = 0; i < n_docs;i++)
    // {
    //     printf("%s\n", docs[i].path);
    //     // printf("  %ld\n", docs[i].st.st_mtime);
    // }
    // printf("--------------------\n");

    // 2.对齐：（考虑参数(先后顺序):-i -s -l，若无则直接跳过此步骤）
    int max_ino     =   0;
    int max_blocks  =   0;
    //int max_mode    =   10;
    int max_nlink   =   0;
    int max_uid     =   0;
    int max_gid     =   0;
    int max_size    =   0;
    //int max_mtime   =   0;

    // 判断文件名是否有空格->加单引号
    int space_flag = 0;

    int blockscount = 0; // 总计
    for (int i = 0; i < n_docs; i++) 
    {
        // ino最长对齐
        unsigned long long int ino = docs[i].st.st_ino;
        maxlen(ino, &max_ino);

        // blocks最长对齐
        unsigned long long int blocks = docs[i].st.st_blocks/2;
        blockscount += blocks;
        maxlen(blocks, &max_blocks);

        // nlink
        unsigned long long int nlink = docs[i].st.st_nlink;
        maxlen(nlink, &max_nlink);

        // size
        unsigned long long int size = docs[i].st.st_size;
        maxlen(size, &max_size);

        //uid
        struct passwd* uid;
        uid = getpwuid(docs[i].st.st_uid);
        int uidlen = strlen(uid->pw_name);
        if(uidlen>max_uid)
        {
            max_uid = uidlen;
        }

        //gid
        struct group* gid;
        gid = getgrgid(docs[i].st.st_gid);
        int gidlen = strlen(gid->gr_name);
        if(gidlen>max_gid)
        {
            max_gid = gidlen;
        }
        //space flag
        if(!space_flag)
        {
            for (int ii = 0; docs[i].path[ii] != '\0';ii++)
            {
                if (docs[i].path[ii]==' ')
                {
                    space_flag = 1;
                    break;
                }
            }
        }
    }
    // printf("%d %d %d %d %d %d\n", 
    //     max_ino,max_blocks,max_nlink,max_size,max_uid,max_gid);
    // printf("--------------------\n");

    // 3.打印
    // if (s_flag) 
    // {
    //     printf("总计 %d\n", blockscount);
    // }                                      ps:搞错了 文件类集合不用打印总计
    for (int i = 0; i < n_docs;i++)
    {
        if(i_flag) // inode
        {
            printf("%*lu ", max_ino, docs[i].st.st_ino);
        }

        if(s_flag) // blocks
        {
            printf("%*lu ", max_blocks, docs[i].st.st_blocks/2);
        }

        if(l_flag) //-l
        {
            //printf("l ");// 初步占位示意
            // mode类型与权限
            char str_mode[15];
            modetransfer(docs[i].st.st_mode, str_mode);
            printf("%s ", str_mode);
            //nlink
            printf("%*lu ", max_nlink, docs[i].st.st_nlink);
            //uid
            struct passwd* uid;
            uid = getpwuid(docs[i].st.st_uid);
            printf("%*s ", max_uid, uid->pw_name);
            //gid
            struct group* gid;
            gid = getgrgid(docs[i].st.st_gid);
            printf("%*s ", max_gid, gid->gr_name);
            //size
            printf("%*lu ", max_size, docs[i].st.st_size);
            //mtime
            struct tm mtm;
            localtime_r(&docs[i].st.st_mtime, &mtm);
            char strtime[100];
            setlocale(LC_TIME, "");
            strftime(strtime, sizeof(strtime), "%b %e %H:%M", &mtm);
            printf("%s ", strtime);
        }
        //判断文件名是否有空格->加单引号
        if(space_flag)
        {
            int temp_flag = 0;
            for (int ii = 0; docs[i].path[ii] != '\0'; ii++) {
                if (docs[i].path[ii] == ' ') {
                    temp_flag = 1;
                    break;
                }
            }
            if(temp_flag)
            {
                if(S_ISREG(docs[i].st.st_mode))
                {
                    if (docs[i].st.st_mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV"\'%s\'\n"END, docs[i].path);
                                              }else
                                              {
                        printf("\'%s\'\n", docs[i].path);
                                              }
                        
                }
                else if(S_ISDIR(docs[i].st.st_mode))
                {
                    printf(LAN"\'%s\'\n"END, docs[i].path);
                }
                else if(S_ISLNK(docs[i].st.st_mode))
                {
                    printf(QING "\'%s\'\n" END, docs[i].path);
                }
                else if(S_ISBLK(docs[i].st.st_mode) || S_ISCHR(docs[i].st.st_mode))
                {
                    printf(HUANG "\'%s\'\n" END, docs[i].path);
                }
                else if(S_ISSOCK(docs[i].st.st_mode) ||S_ISFIFO(docs[i].st.st_mode))
                {
                    printf(ZI "\'%s\'\n" END, docs[i].path);
                }
                else{
                    printf("\'%s\'\n", docs[i].path);
                }
            }
            else
            {
                if(S_ISREG(docs[i].st.st_mode))
                {
                    if (docs[i].st.st_mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV" %s\n"END, docs[i].path);
                                              }else
                                              {
                        printf(" %s\n", docs[i].path);
                                              }
                        
                }
                else if(S_ISDIR(docs[i].st.st_mode))
                {
                    printf(LAN" %s\n"END, docs[i].path);
                }
                else if(S_ISLNK(docs[i].st.st_mode))
                {
                    printf(QING " %s\n" END, docs[i].path);
                }
                else if(S_ISBLK(docs[i].st.st_mode) || S_ISCHR(docs[i].st.st_mode))
                {
                    printf(HUANG " %s\n" END, docs[i].path);
                }
                else if(S_ISSOCK(docs[i].st.st_mode) ||S_ISFIFO(docs[i].st.st_mode))
                {
                    printf(ZI " %s\n" END, docs[i].path);
                }
                else{
                    printf(" %s\n", docs[i].path);
                }
            }
        }
        else
        {
            if(S_ISREG(docs[i].st.st_mode))
                {
                    if (docs[i].st.st_mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV"%s\n"END, docs[i].path);
                                              }else
                                              {
                        printf("%s\n", docs[i].path);
                                              }
                        
                }
                else if(S_ISDIR(docs[i].st.st_mode))
                {
                    printf(LAN"%s\n"END, docs[i].path);
                }
                else if(S_ISLNK(docs[i].st.st_mode))
                {
                    printf(QING "%s\n" END, docs[i].path);
                }
                else if(S_ISBLK(docs[i].st.st_mode) || S_ISCHR(docs[i].st.st_mode))
                {
                    printf(HUANG "%s\n" END, docs[i].path);
                }
                else if(S_ISSOCK(docs[i].st.st_mode) ||S_ISFIFO(docs[i].st.st_mode))
                {
                    printf(ZI "%s\n" END, docs[i].path);
                }
                else{
                    printf("%s\n", docs[i].path);
                }
        }
    }
    ////文件类结束，打印换行
    //printf("\n");

    // printf("--------------------\n");

    // 处理目录类：1.排序（考虑参数：-t -r）
    if (t_flag)     //时间序或字典序
    {    
        if(r_flag)
        {
            qsort(coms, n_coms, sizeof(DVD), cmp_time_r);
        }
        else
        {
            qsort(coms, n_coms, sizeof(DVD), cmp_time);
        }
        
    }
    else
    {
        if(r_flag)
        {
            qsort(coms, n_coms, sizeof(DVD), cmp_name_r);
        }
        else
        {
            qsort(coms, n_coms, sizeof(DVD), cmp_name);
        }
    }

    // if (r_flag) 
    // {            // 倒序
    //     opposite(coms, n_coms);
    // }

    // 目录路径参数排序结果 ——报告
    // printf("目录路径参数排序结果:\n");
    // for (int i = 0; i < n_coms; i++) 
    // {
    //     printf("%s\n", coms[i].path);
    // }
    // printf("--------------------\n");

    //对每个目录依次处理
    for (int i = 0; i < n_coms;i++)
    {
        content(&coms[i],a_flag,t_flag,r_flag,R_flag,
            i_flag,s_flag,l_flag,i,n_coms,n_docs);
    }
        return 0;
}

// 排序函数 文件类集合
int cmp_name(const void *a,const void *b)
{   // 字典序排序
    const DVD* aa = (const DVD*)a;
    const DVD* bb = (const DVD*)b;
    return strcoll(aa->path, bb->path);
}
int cmp_time(const void *a,const void *b)
{   // 时间序排序
    const DVD* aa = (const DVD *)a;
    const DVD* bb = (const DVD *)b;
    if (aa->st.st_mtime != bb->st.st_mtime)
    {
        return (aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime);  // 防溢出
    }
    return strcoll(aa->path, bb->path);
}
//直接版逆序
int cmp_name_r(const void* a, const void* b) {  // 字典序排序
    const DVD* aa = (const DVD*)a;
    const DVD* bb = (const DVD*)b;
    return -strcoll(aa->path, bb->path);
}
int cmp_time_r(const void* a, const void* b) {  // 时间序排序
    const DVD* aa = (const DVD*)a;
    const DVD* bb = (const DVD*)b;
    if (aa->st.st_mtime != bb->st.st_mtime) {
        return -((aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime));  // 防溢出
    }
    return -strcoll(aa->path, bb->path);
}

void opposite(DVD* docs,int n_docs)
{   //反序函数
    // DVD temp[500];
    // int n_temp = 0;
    // for (; n_temp < n_docs;n_temp++)
    // {
    //     temp[n_temp] = docs[n_docs-1-n_temp];
    // }
    // n_temp--;
    // for (; n_temp >= 0; n_temp--) 
    // {
    //     docs[n_temp] = temp[n_temp];
    // }
    //重写
    for (int i = 0, j = n_docs - 1; i < j; i++, j--) 
    {
        DVD t = docs[i];
        docs[i] = docs[j];
        docs[j] = t;
    }
}
void maxlen(unsigned long long data,int *max)
{   //比较 更新最大值
    int count = 0;
    if (!data) {
        count = 1;
    }
    while (data > 0) {
        data /= 10;
        count++;
    }
    if (count > *max) {
        *max = count;
    }
}
void modetransfer(mode_t mode,char* str)
{   // 类型和权限
    //文件类型
    if(S_ISREG(mode)) str[0] = '-';
    else if(S_ISDIR(mode)) str[0] = 'd';
    else if(S_ISLNK(mode)) str[0] = 'l';
    else if(S_ISCHR(mode)) str[0] = 'c';
    else if(S_ISBLK(mode)) str[0] = 'b';
    else if(S_ISFIFO(mode)) str[0] = 'p';
    else if(S_ISSOCK(mode)) str[0] = 's';
    else str[0] = '?';
    //权限
    str[1] = (mode & S_IRUSR) ? 'r' : '-';
    str[2] = (mode & S_IWUSR) ? 'w' : '-';
    if (mode & S_ISUID){
        str[3] = (mode & S_IXUSR) ? 's' : 'S';
    }else{
        str[3] = (mode & S_IXUSR) ? 'x' : '-';
    }

    str[4] = (mode & S_IRGRP) ? 'r' : '-';
    str[5] = (mode & S_IWGRP) ? 'w' : '-';
    if (mode & S_ISGID)
        str[6] = (mode & S_IXGRP) ? 's' : 'S';
    else
        str[6] = (mode & S_IXGRP) ? 'x' : '-';

    str[7] = (mode & S_IROTH) ? 'r' : '-';
    str[8] = (mode & S_IWOTH) ? 'w' : '-';
    if (mode & S_ISVTX)
        str[9] = (mode & S_IXOTH) ? 't' : 'T';
    else
        str[9] = (mode & S_IXOTH) ? 'x' : '-';

    str[10] = '\0';
}
// 排序函数 目录类
int CON_name(const void *a,const void *b)
{   // 字典序排序
    const CON* aa = (const CON*)a;
    const CON* bb = (const CON*)b;
    return strcoll(aa->name, bb->name);
}
int CON_time(const void *a,const void *b)
{   // 时间序排序
    const CON* aa = (const CON *)a;
    const CON* bb = (const CON *)b;
    if (aa->st.st_mtime != bb->st.st_mtime)
    {
        return (aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime);  // 防溢出
    }
    return strcoll(aa->name, bb->name);
}
//直接版逆序2目录
int CON_name_r(const void* a, const void* b) {  // 字典序排序
    const CON* aa = (const CON*)a;
    const CON* bb = (const CON*)b;
    return -strcoll(aa->name, bb->name);
}
int CON_time_r(const void* a, const void* b) {  // 时间序排序
    const CON* aa = (const CON*)a;
    const CON* bb = (const CON*)b;
    if (aa->st.st_mtime != bb->st.st_mtime) {
        return -((aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime));  // 防溢出
    }
    return strcoll(aa->name, bb->name);
}
void oppositeCON(CON* docs, int n_docs) {  // 反序函数
    for (int i = 0, j = n_docs - 1; i < j; i++, j--) {
        CON t = docs[i];
        docs[i] = docs[j];
        docs[j] = t;
    }
}

//--------------------------------------------------
//处理目录类 函数
void content(DVD* coms,int a_flag,int t_flag,int r_flag,int R_flag,
    int i_flag,int s_flag,int l_flag,int th,int sametypeNUM,int n_docs)
{
    //打开
    DIR* dir = opendir(coms->path);
    if (!dir) 
    {
        perror("opendir");
        printf("%s", coms->path);
        return;
    }
    
    //统计元素个数，然后malloc获取储存结构体内存
    struct dirent* read;
    int n_content=0;
    while((read=readdir(dir))!=NULL)
    {
        if (!a_flag && (read->d_name[0] == '.')) 
        {
            continue;
        }
        n_content++;
    }
    // printf("--------------------\n");
    // printf("n_content统计个数:%d\n", n_content);

    if(!n_content)//处理空文件夹
    {
        printf("\n");
        printf("%s:\n", coms->path);
        if (s_flag) {
            printf("总计 %d\n", 0);
        }
        closedir(dir);
        return;
    }
    CON* cont = (CON*)malloc(n_content * sizeof(CON));
    int n_cont = 0;
    if(!cont) // 判败
    {
        perror("malloc CON");
        closedir(dir);
        return;
    }

    rewinddir(dir);
    // 再次读取，写入信息 (注意-a)
    
    while((read=readdir(dir))!=NULL)
    {
        //判-a
        if(!a_flag&&(read->d_name[0]=='.'))
        {
            continue;
        }
        //cont[n_cont].path = read->d_name;
        strcpy(cont[n_cont].name, read->d_name);
        strcpy(cont[n_cont].path, coms->path);
        // strcat(cont[n_cont].path, "/");
        // strcat(cont[n_cont].path, cont[n_cont].name);  // 拼接目录路径
        snprintf(cont[n_cont].path, sizeof(cont[n_cont].path), "%s/%s",
                 coms->path, read->d_name);

        // 调用stat,同时判败。并且写入cont数组
        struct stat pathstat;
        if (lstat(cont[n_cont].path, &pathstat)==-1)
        {
            perror("lstat");
            printf("%s\n", cont[n_cont].path);
            continue;
        }
        cont[n_cont].st = pathstat;
        n_cont++;
    }
    //写入结果 ——报告
    // printf("写入结果：数量：%d\n", n_cont);
    // for (int i = 0; i < n_cont;i++)
    // {
    //     printf("%s\n", cont[i].path);
    // }
    // printf("--------------------\n");
    //排序
    if (t_flag)
    {
        if(r_flag)
        {
            qsort(cont, n_cont, sizeof(CON), CON_time_r);
        }
        else
        {
            qsort(cont, n_cont, sizeof(CON), CON_time);
        }
    }
    else
    {
        if(r_flag)
        {
            qsort(cont, n_cont, sizeof(CON), CON_name_r);
        }
        else
        {
            qsort(cont, n_cont, sizeof(CON), CON_name);
        }
    }
    
    // if(r_flag)
    // {
    //     oppositeCON(cont, n_cont);
    // }
    // 排序结果 ——报告
    // printf("-----排序结果-----\n");
    // for (int i = 0; i < n_cont; i++) 
    // {
    //     printf("%s\n", cont[i].path);
    // }
    // printf("--------------------\n");

    //对齐
    int max_ino = 0;
    int max_blocks = 0;
    int max_nlink = 0;
    int max_uid = 0;
    int max_gid = 0;
    int max_size = 0;

    int space_flag = 0;
    int blockscount = 0;  // 总计
    for (int i = 0; i < n_cont;i++)
    {
        unsigned long long int ino = cont[i].st.st_ino;
        maxlen(ino, &max_ino);

        unsigned long long int blocks = cont[i].st.st_blocks / 2;
        blockscount += blocks;         
        maxlen(blocks, &max_blocks);

        unsigned long long int nlink = cont[i].st.st_nlink;
        maxlen(nlink, &max_nlink);

        unsigned long long int size = cont[i].st.st_size;
        maxlen(size, &max_size);

        struct passwd* uid;
        uid = getpwuid(cont[i].st.st_uid);
        int uidlen = strlen(uid->pw_name);
        if(uidlen>max_uid)
        {
            max_uid = uidlen;
        }

        struct group* gid;
        gid = getgrgid(cont[i].st.st_gid);
        int gidlen = strlen(gid->gr_name);
        if(gidlen>max_gid)
        {
            max_gid = gidlen;
        }
        if(!space_flag)
        {
            for (int ii = 0; cont[i].name[ii] != '\0';ii++)
            {
                if (cont[i].name[ii]==' ')
                {
                    space_flag = 1;
                    break;
                }
            }
        }
    }
    // printf("%d %d %d %d %d %d\n", 
    //     max_ino,max_blocks,max_nlink,max_size,max_uid,max_gid);
    // printf("--------------------\n");

    // 3.打印
    if (th || n_docs)
    {
        printf("\n");
    }
    if(sametypeNUM!=1)
    {
        printf("%s:\n",coms->path);
    }
    if (s_flag||l_flag)                          
    {                                    
        printf("总计 %d\n", blockscount);
    }                                    
    
    for (int i = 0; i<n_cont;i++)
    {
        if (i_flag)  // inode
        {
            printf("%*lu ", max_ino, cont[i].st.st_ino);
        }
        if (s_flag)  // blocks
        {
            printf("%*lu ", max_blocks, cont[i].st.st_blocks / 2);
        }

        if (l_flag)
        {
            char str_mode[15];
            modetransfer(cont[i].st.st_mode, str_mode);
            printf("%s ", str_mode);

            printf("%*lu ", max_nlink, cont[i].st.st_nlink);

            struct passwd* uid;
            uid = getpwuid(cont[i].st.st_uid);
            printf("%*s ", max_uid, uid->pw_name);

            struct group* gid;
            gid = getgrgid(cont[i].st.st_gid);
            printf("%*s ", max_gid, gid->gr_name);

            printf("%*lu ", max_size, cont[i].st.st_size);

            struct tm mtm;
            localtime_r(&cont[i].st.st_mtime, &mtm);
            char strtime[100];
            setlocale(LC_TIME, "");
            strftime(strtime, sizeof(strtime), "%b %e %H:%M", &mtm);
            printf("%s ", strtime);
        }
        if(space_flag)
        {
            int temp_flag = 0;
            for (int ii = 0; cont[i].name[ii] != '\0'; ii++) {
                if (cont[i].name[ii] == ' ') {
                    temp_flag = 1;
                    break;
                }
            }
            if(temp_flag)
            {
                if(S_ISREG(cont[i].st.st_mode))
                {
                    if (cont[i].st.st_mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV "\'%s\'\n" END, cont[i].name);
                                              }else
                                              {
                        printf("\'%s\'\n", cont[i].name);
                                              }
                        
                }
                else if(S_ISDIR(cont[i].st.st_mode))
                {
                    printf(LAN "\'%s\'\n" END, cont[i].name);
                }
                else if(S_ISLNK(cont[i].st.st_mode))
                {
                    printf(QING "\'%s\'\n" END, cont[i].name);
                }
                else if(S_ISBLK(cont[i].st.st_mode) || S_ISCHR(cont[i].st.st_mode))
                {
                    printf(HUANG "\'%s\'\n" END, cont[i].name);
                }
                else if(S_ISSOCK(cont[i].st.st_mode) ||S_ISFIFO(cont[i].st.st_mode))
                {
                    printf(ZI "\'%s\'\n" END, cont[i].name);
                }
                else{
                    printf("\'%s\'\n", cont[i].name);
                }
            }
            else
            {
                if(S_ISREG(cont[i].st.st_mode))
                {
                    if (cont[i].st.st_mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV " %s\n" END, cont[i].name);
                                              }else
                                              {
                        printf(" %s\n", cont[i].name);
                                              }
                        
                }
                else if(S_ISDIR(cont[i].st.st_mode))
                {
                    printf(LAN " %s\n" END, cont[i].name);
                }
                else if(S_ISLNK(cont[i].st.st_mode))
                {
                    printf(QING " %s\n" END, cont[i].name);
                }
                else if(S_ISBLK(cont[i].st.st_mode) || S_ISCHR(cont[i].st.st_mode))
                {
                    printf(HUANG " %s\n" END, cont[i].name);
                }
                else if(S_ISSOCK(cont[i].st.st_mode) ||S_ISFIFO(cont[i].st.st_mode))
                {
                    printf(ZI " %s\n" END, cont[i].name);
                }
                else{
                    printf(" %s\n", cont[i].name);
                }
            }
        }
        else
        {
            if(S_ISREG(cont[i].st.st_mode))
                {
                    if (cont[i].st.st_mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV "%s\n" END, cont[i].name);
                                              }else
                                              {
                        printf("%s\n", cont[i].name);
                                              }
                        
                }
                else if(S_ISDIR(cont[i].st.st_mode))
                {
                    printf(LAN "%s\n" END, cont[i].name);
                }
                else if(S_ISLNK(cont[i].st.st_mode))
                {
                    printf(QING "%s\n" END, cont[i].name);
                }
                else if(S_ISBLK(cont[i].st.st_mode) || S_ISCHR(cont[i].st.st_mode))
                {
                    printf(HUANG "%s\n" END, cont[i].name);
                }
                else if(S_ISSOCK(cont[i].st.st_mode) ||S_ISFIFO(cont[i].st.st_mode))
                {
                    printf(ZI "%s\n" END, cont[i].name);
                }
                else{
                    printf("%s\n", cont[i].name);
                }
        }
    }
    if(R_flag)
    {
        int n_coms = 0;
        for (int i = 0; i < n_cont;i++)
        {
            if(S_ISDIR(cont[i].st.st_mode))
            {
                if(strcmp(cont[i].name, ".") && strcmp(cont[i].name, ".."))
                {
                    n_coms++;
                }
            }
        }
        if(!n_coms)
        {
            free(cont);
            closedir(dir);
            return;
        }
        
        DVD* coms = (DVD*)malloc(n_coms * sizeof(DVD));
        n_coms = 0;

        for (int i = 0; i < n_cont;i++)
        {
            if(S_ISDIR(cont[i].st.st_mode))
            {
                if(strcmp(cont[i].name, ".") && strcmp(cont[i].name, ".."))
                {
                coms[n_coms].path = cont[i].path;
                coms[n_coms].st = cont[i].st;
                n_coms++;
                }
            }
        }
        // 已经排序过了 直接处理
        for (int i = 0; i < n_coms;i++)
        {
            content(&coms[i],a_flag,t_flag,r_flag,R_flag,
            i_flag,s_flag,l_flag,i,n_coms,1);
        }
        free(coms);
    }
        free(cont);
    closedir(dir);
}