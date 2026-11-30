#include<stdio.h>
#include<string.h>
#include <sys/stat.h>

int main(int argc,char* argv[])
{
    printf("hello world!\n");
    printf("--------------------\n");

    // 终端输入检测 ———报告
    printf("终端接收参数统计：\n");
    printf("argc=%d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("%s\n", argv[i]);
    }
    printf("--------------------\n");

    // 选项统计 (假设 参数只有-a等-加字母的选项参数，和路径参数，且用户不会输错)
    int a_flag = 0;
    int l_flag = 0;
    int R_flag = 0;
    int t_flag = 0;
    int r_flag = 0;
    int i_flag = 0;
    int s_flag = 0;
    // 路径统计与保存
    char* paths[100];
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
                        printf("未定义选项：%c\n", arg[j]);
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
    printf("选项激活状态统计：\na:%d\nl:%d\nR:%d\nt:%d\nr:%d\ni:%d\ns:%d\n", 
        a_flag, l_flag, R_flag, t_flag,r_flag, i_flag, s_flag);
    printf("路径统计：\n");
    printf("路径数：%d\n", n_paths);
    for (int i = 0; i < n_paths; i++) 
    {
        printf("%s\n", paths[i]);
    }
    printf("--------------------\n");

    // 循环处理(分类)路径读取的字符串数组
    struct stat pathstat[n_paths];

    printf("stat判断分类:\n");
    char* docs[100];
    int n_docs = 0;
    char* coms[100];
    int n_coms = 0;

    for (int i = 0; i < n_paths; i++) 
    {
        // 调用stat,同时判失败
        if(stat(paths[i],&pathstat[i])==-1)
        {
            perror("stat");
            printf("%s\n", paths[i]);
            continue;
        }
        // 判路径类型
        if(S_ISREG(pathstat[i].st_mode))
        {
            printf("这是个普通文件:     %s\n",paths[i]);
            docs[n_docs] = paths[i];
            n_docs++;
        }
        else if (S_ISDIR(pathstat[i].st_mode)) 
        {
            printf("这是个目录:         %s\n", paths[i]);
            coms[n_coms] = paths[i];
            n_coms++;
        }
        else
        {
            printf("未定义该类型的分类：  %s\n", paths[i]);
        }
    }

    //路径分类结果 ——报告
    printf("\n文件类分类结果：数量：%d\n", n_docs);
    for (int i = 0; i < n_docs; i++) {
        printf("%s\n",docs[i]);
    }
    printf("目录类分类结果：数量：%d\n", n_coms);
    for (int i = 0; i < n_coms; i++) 
    {
        printf("%s\n",coms[i]);
    }
    printf("--------------------\n");

    return 0;
}
// if(i_flag)
// {
//     printf("%ld\t", pathstat[i].st_ino);
// }
// if(s_flag)
// {
//     printf("%ld\t", pathstat[i].st_blocks);
// }
// if(l_flag)