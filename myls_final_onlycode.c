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

typedef struct divide
{
    char* path;
    struct stat st;
} DVD;

typedef struct content
{
    char path[512];
    char name[256];
    struct stat st;
} CON;

int cmp_name(const void* a, const void* b);
int cmp_time(const void* a, const void* b);
void opposite(DVD* docs, int n_docs);
void maxlen(unsigned long long data, int* max);
void modetransfer(mode_t mode, char* str);
void content(DVD* coms,int a_flag,int t_flag,int r_flag,int R_flag,
    int i_flag,int s_flag,int l_flag,int th,int sametypeNUM,int n_docs);
int CON_time(const void* a, const void* b);
int cmp_name_r(const void* a, const void* b);
int cmp_time_r(const void* a, const void* b);
int CON_name_r(const void* a, const void* b);
int CON_time_r(const void* a, const void* b);
void printname(int space_flag, char* name, mode_t mode);

int main(int argc, char* argv[]) {
    int a_flag = 0;
    int l_flag = 0;
    int R_flag = 0;
    int t_flag = 0;
    int r_flag = 0;
    int i_flag = 0;
    int s_flag = 0;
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
    if(!n_paths)
    {
        paths[n_paths] = ".";
        n_paths++;
    }
    DVD docs[500];
    int n_docs = 0;
    DVD coms[500];
    int n_coms = 0;
    for (int i = 0; i < n_paths; i++) 
    {
        struct stat pathstat;
        if(lstat(paths[i],&pathstat)==-1)
        {
            perror("lstat");
            printf("%s\n", paths[i]);
            continue;
        }
        if(S_ISREG(pathstat.st_mode))
        {
            docs[n_docs].path = paths[i];
            docs[n_docs].st = pathstat;
            n_docs++;
        }
        else if (S_ISDIR(pathstat.st_mode)) 
        {
            coms[n_coms].path = paths[i];
            coms[n_coms].st = pathstat;
            n_coms++;
        }
        else
        {
            printf("未定义该类型的分类：  %s\n", paths[i]);
        }
    }
    setlocale(LC_COLLATE, "");
    if(t_flag)
    {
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
    { 
        if(r_flag)
        {
            qsort(docs, n_docs, sizeof(DVD), cmp_name_r);
        }
        else
        {
            qsort(docs, n_docs, sizeof(DVD), cmp_name);
        }
        
    }
    int max_ino     =   0;
    int max_blocks  =   0;
    int max_nlink   =   0;
    int max_uid     =   0;
    int max_gid     =   0;
    int max_size    =   0;

    int space_flag = 0;
    int blockscount = 0;
    for (int i = 0; i < n_docs; i++) 
    {
        unsigned long long int ino = docs[i].st.st_ino;
        maxlen(ino, &max_ino);
        unsigned long long int blocks = docs[i].st.st_blocks/2;
        blockscount += blocks;
        maxlen(blocks, &max_blocks);
        unsigned long long int nlink = docs[i].st.st_nlink;
        maxlen(nlink, &max_nlink);
        unsigned long long int size = docs[i].st.st_size;
        maxlen(size, &max_size);
        struct passwd* uid;
        uid = getpwuid(docs[i].st.st_uid);
        int uidlen = strlen(uid->pw_name);
        if(uidlen>max_uid)
        {
            max_uid = uidlen;
        }
        struct group* gid;
        gid = getgrgid(docs[i].st.st_gid);
        int gidlen = strlen(gid->gr_name);
        if(gidlen>max_gid)
        {
            max_gid = gidlen;
        }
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
    for (int i = 0; i < n_docs;i++)
    {
        if(i_flag)
        {
            printf("%*lu ", max_ino, docs[i].st.st_ino);
        }

        if(s_flag)
        {
            printf("%*lu ", max_blocks, docs[i].st.st_blocks/2);
        }

        if(l_flag)
        {
            char str_mode[15];
            modetransfer(docs[i].st.st_mode, str_mode);
            printf("%s ", str_mode);
            printf("%*lu ", max_nlink, docs[i].st.st_nlink);
            struct passwd* uid;
            uid = getpwuid(docs[i].st.st_uid);
            printf("%*s ", max_uid, uid->pw_name);
            struct group* gid;
            gid = getgrgid(docs[i].st.st_gid);
            printf("%*s ", max_gid, gid->gr_name);
            printf("%*lu ", max_size, docs[i].st.st_size);
            struct tm mtm;
            localtime_r(&docs[i].st.st_mtime, &mtm);
            char strtime[100];
            setlocale(LC_TIME, "");
            strftime(strtime, sizeof(strtime), "%b %e %H:%M", &mtm);
            printf("%s ", strtime);
        }
        printname(space_flag, docs[i].path, docs[i].st.st_mode);
    }
    if (t_flag)  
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
    for (int i = 0; i < n_coms;i++)
    {
        content(&coms[i],a_flag,t_flag,r_flag,R_flag,
            i_flag,s_flag,l_flag,i,n_coms,n_docs);
    }
        return 0;
}


int cmp_name(const void *a,const void *b)
{   
    const DVD* aa = (const DVD*)a;
    const DVD* bb = (const DVD*)b;
    return strcoll(aa->path, bb->path);
}
int cmp_time(const void *a,const void *b)
{ 
    const DVD* aa = (const DVD *)a;
    const DVD* bb = (const DVD *)b;
    if (aa->st.st_mtime != bb->st.st_mtime)
    {
        return (aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime);  
    }
    return strcoll(aa->path, bb->path);
}
int cmp_name_r(const void* a, const void* b) {  
    const DVD* aa = (const DVD*)a;
    const DVD* bb = (const DVD*)b;
    return -strcoll(aa->path, bb->path);
}
int cmp_time_r(const void* a, const void* b) {
    const DVD* aa = (const DVD*)a;
    const DVD* bb = (const DVD*)b;
    if (aa->st.st_mtime != bb->st.st_mtime) {
        return -((aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime));  
    }
    return -strcoll(aa->path, bb->path);
}

void opposite(DVD* docs,int n_docs)
{  
    for (int i = 0, j = n_docs - 1; i < j; i++, j--) 
    {
        DVD t = docs[i];
        docs[i] = docs[j];
        docs[j] = t;
    }
}
void maxlen(unsigned long long data,int *max)
{   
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
{   
    if(S_ISREG(mode)) str[0] = '-';
    else if(S_ISDIR(mode)) str[0] = 'd';
    else if(S_ISLNK(mode)) str[0] = 'l';
    else if(S_ISCHR(mode)) str[0] = 'c';
    else if(S_ISBLK(mode)) str[0] = 'b';
    else if(S_ISFIFO(mode)) str[0] = 'p';
    else if(S_ISSOCK(mode)) str[0] = 's';
    else str[0] = '?';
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
int CON_name(const void *a,const void *b)
{   
    const CON* aa = (const CON*)a;
    const CON* bb = (const CON*)b;
    return strcoll(aa->name, bb->name);
}
int CON_time(const void *a,const void *b)
{  
    const CON* aa = (const CON *)a;
    const CON* bb = (const CON *)b;
    if (aa->st.st_mtime != bb->st.st_mtime)
    {
        return (aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime);  
    }
    return strcoll(aa->name, bb->name);
}
int CON_name_r(const void* a, const void* b) {  
    const CON* aa = (const CON*)a;
    const CON* bb = (const CON*)b;
    return -strcoll(aa->name, bb->name);
}
int CON_time_r(const void* a, const void* b) {  
    const CON* aa = (const CON*)a;
    const CON* bb = (const CON*)b;
    if (aa->st.st_mtime != bb->st.st_mtime) {
        return -((aa->st.st_mtime < bb->st.st_mtime) -
               (aa->st.st_mtime > bb->st.st_mtime));  
    }
    return strcoll(aa->name, bb->name);
}
void oppositeCON(CON* docs, int n_docs) {  
    for (int i = 0, j = n_docs - 1; i < j; i++, j--) {
        CON t = docs[i];
        docs[i] = docs[j];
        docs[j] = t;
    }
}
void printname(int space_flag,char* name,mode_t mode)
{
    if(space_flag)
        {
            int temp_flag = 0;
            for (int ii = 0; name[ii] != '\0'; ii++) {
                if (name[ii] == ' ') {
                    temp_flag = 1;
                    break;
                }
            }
            if(temp_flag)
            {
                if(S_ISREG(mode))
                {
                    if (mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV "\'%s\'\n" END, name);
                                              }else
                                              {
                        printf("\'%s\'\n", name);
                                              }
                        
                }
                else if(S_ISDIR(mode))
                {
                    printf(LAN "\'%s\'\n" END, name);
                }
                else if(S_ISLNK(mode))
                {
                    printf(QING "\'%s\'\n" END, name);
                }
                else if(S_ISBLK(mode) || S_ISCHR(mode))
                {
                    printf(HUANG "\'%s\'\n" END, name);
                }
                else if(S_ISSOCK(mode) ||S_ISFIFO(mode))
                {
                    printf(ZI "\'%s\'\n" END, name);
                }
                else{
                    printf("\'%s\'\n", name);
                }
            }
            else
            {
                if(S_ISREG(mode))
                {
                    if (mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV " %s\n" END, name);
                                              }else
                                              {
                        printf(" %s\n", name);
                                              }
                        
                }
                else if(S_ISDIR(mode))
                {
                    printf(LAN " %s\n" END, name);
                }
                else if(S_ISLNK(mode))
                {
                    printf(QING " %s\n" END, name);
                }
                else if(S_ISBLK(mode) || S_ISCHR(mode))
                {
                    printf(HUANG " %s\n" END, name);
                }
                else if(S_ISSOCK(mode) ||S_ISFIFO(mode))
                {
                    printf(ZI " %s\n" END, name);
                }
                else{
                    printf(" %s\n", name);
                }
            }
        }
        else
        {
            if(S_ISREG(mode))
                {
                    if (mode & (S_IXUSR |S_IXGRP | S_IXOTH))
                                              {
                        printf(LV "%s\n" END, name);
                                              }else
                                              {
                        printf("%s\n", name);
                                              }
                        
                }
                else if(S_ISDIR(mode))
                {
                    printf(LAN "%s\n" END, name);
                }
                else if(S_ISLNK(mode))
                {
                    printf(QING "%s\n" END, name);
                }
                else if(S_ISBLK(mode) || S_ISCHR(mode))
                {
                    printf(HUANG "%s\n" END, name);
                }
                else if(S_ISSOCK(mode) ||S_ISFIFO(mode))
                {
                    printf(ZI "%s\n" END, name);
                }
                else{
                    printf("%s\n", name);
                }
        }
}
void content(DVD* coms,int a_flag,int t_flag,int r_flag,int R_flag,
    int i_flag,int s_flag,int l_flag,int th,int sametypeNUM,int n_docs)
{
    DIR* dir = opendir(coms->path);
    if (!dir) 
    {
        perror("opendir");
        printf("%s", coms->path);
        return;
    }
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

    if(!n_content)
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
    if(!cont) 
    {
        perror("malloc CON");
        closedir(dir);
        return;
    }
    rewinddir(dir);
    while((read=readdir(dir))!=NULL)
    {
        if(!a_flag&&(read->d_name[0]=='.'))
        {
            continue;
        }
        strcpy(cont[n_cont].name, read->d_name);
        strcpy(cont[n_cont].path, coms->path);
        snprintf(cont[n_cont].path, sizeof(cont[n_cont].path), "%s/%s",
                 coms->path, read->d_name);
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
    int max_ino = 0;
    int max_blocks = 0;
    int max_nlink = 0;
    int max_uid = 0;
    int max_gid = 0;
    int max_size = 0;

    int space_flag = 0;
    int blockscount = 0; 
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
        printname(space_flag, cont[i].name, cont[i].st.st_mode);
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