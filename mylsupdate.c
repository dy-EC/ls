#include<stdio.h>
#include<string.h>

int main(int argc,char* argv[])
{
    // 输入检测 -a、-l、-R、-t、-r、-i、-s
    printf("hello world!\n");
    printf("argc=%d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("%s\n", argv[i]);
    }
    printf("----------\n");

    // 选项统计
    int a_flag = 0;
    int l_flag = 0;
    int R_flag = 0;
    int t_flag = 0;
    int r_flag = 0;
    int i_flag = 0;
    int s_flag = 0;
    for (int i = 1; i < argc;i++)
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
                        printf("未定义：%c\n", arg[j]);
                }
            }
        }
    }
    printf("a:%d\nl:%d\nR:%d\nt:%d\nr:%d\ni:%d\ns:%d\n", a_flag, l_flag, R_flag, t_flag,
           r_flag, i_flag, s_flag);
    return 0;
}