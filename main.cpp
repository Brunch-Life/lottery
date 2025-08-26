
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>  // 添加缺少的头文件
using namespace std;
int check(int red[6], int blue, int red_ans[6], int blue_ans,int* doflag);
int cmpfunc(const void* a, const void* b)
{
    return (*(int*)a - *(int*)b);
}
int main()
{
    int looptime,doflag=0;
    printf("How many times do you want to loop?\n");
    scanf("%d", &looptime);
    freopen("out.txt", "w", stdout);
    srand((int)time(0));
    int red[6], blue;
    int red_ans[6] , blue_ans;
    int loop_count=0,money=0;  // 修复变量名冲突：time -> loop_count
    for (loop_count;loop_count < looptime;loop_count++)
    {
        // 生成用户选择的号码
        for (int i = 0; i < 6; i++)
        {
            red[i] = rand() % 33 + 1;
        }
        // 改进去重逻辑，避免无限循环
        qsort(red, 6, sizeof(int), cmpfunc);
        for (int i = 0; i < 5; i++)
        {
            if (red[i] == red[i + 1])
            {
                // 寻找一个不重复的数字
                int new_val;
                bool found = false;
                for (int attempt = 0; attempt < 100 && !found; attempt++) {
                    new_val = rand() % 33 + 1;
                    found = true;
                    for (int j = 0; j < 6; j++) {
                        if (j != i + 1 && red[j] == new_val) {
                            found = false;
                            break;
                        }
                    }
                }
                red[i + 1] = new_val;
                qsort(red, 6, sizeof(int), cmpfunc);
                i = -1; // 重新开始检查
            }
        }
        
        // 生成中奖号码
        for (int i = 0; i < 6; i++)
        {
            red_ans[i] = rand() % 33 + 1;
        }
        // 改进去重逻辑，避免无限循环
        qsort(red_ans, 6, sizeof(int), cmpfunc);
        for (int i = 0; i < 5; i++)
        {
            if (red_ans[i] == red_ans[i + 1])
            {
                // 寻找一个不重复的数字
                int new_val;
                bool found = false;
                for (int attempt = 0; attempt < 100 && !found; attempt++) {
                    new_val = rand() % 33 + 1;
                    found = true;
                    for (int j = 0; j < 6; j++) {
                        if (j != i + 1 && red_ans[j] == new_val) {
                            found = false;
                            break;
                        }
                    }
                }
                red_ans[i + 1] = new_val;
                qsort(red_ans, 6, sizeof(int), cmpfunc);
                i = -1; // 重新开始检查
            }
        }

        for (int i = 0; i < 6; i++)
        {
            printf("%d %d %d\n", i + 1, red[i], red_ans[i]);
        }
        blue = rand() % 16 + 1;
        blue_ans = rand() % 16 + 1;
        printf("7 %d %d\n", blue, blue_ans);
        int get = check(red, blue, red_ans, blue_ans,&doflag);
        money+=(get-2);
        printf("%d %d\n",get, money);
        if (doflag == 1)
        {
            break;
        }

    }
    cout << "money "<<money<<" time "<<loop_count;  // 使用修正后的变量名
    fclose(stdout);
    return 0;
}

int check(int red[6], int blue, int red_ans[6], int blue_ans,int* doflag)
{
    int redget=0;
    int blueget=0;
    
    // 修复重复匹配问题：使用标记数组防止重复匹配
    bool used[6] = {false};  // 标记中奖号码是否已被匹配
    
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (!used[j] && red[i] == red_ans[j])
            {
                redget++;
                used[j] = true;  // 标记该中奖号码已被使用
                break;  // 找到匹配后跳出内层循环
            }
        }
    }
    
    if (blue == blue_ans)
    {
        blueget = 1;
    }
    if (redget == 6 && blueget == 1)
    {
        printf("HAHA");
        *doflag = 1;
        return 5000000;
    }
    else if (redget == 6 && blueget == 0)
    {
        printf("haha");
        *doflag = 1;
        return 50000;
    }
    else if (redget == 5 && blueget == 1)
    {
        return 3000;
    }
    else if ((redget == 5 && blueget == 0) || (redget == 4 && blueget == 1))
    {
        return 200;
    }
    else if ((redget == 4 && blueget == 0) || (redget == 3 && blueget == 1))
    {
        return 10;
    }
    else if ((redget == 2 && blueget == 1) || (redget == 1 && blueget == 1) || (redget == 0 && blueget == 1))
    {
        return 5;
    }
    else {
        return 0;
    }

}

