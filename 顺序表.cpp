//顺序表的定义
#include <stdlib.h>
#include <stdio.h>
#define MAXSIZE 10

// // 静态分配
// typedef struct{
//     int data[MAXSIZE];
//     int length;
// }SqList;

// // 顺序表的初始化
// void InitList(SqList &L){
//     L.length = 0;
// }



// 动态分配
typedef struct{
    int *data;
    int length;
    int maxsize;
}SqList;

// 初始化一个顺序表
void InitList(SqList &L){
    L.maxsize = MAXSIZE;
    L.data = (int*)malloc(L.maxsize * sizeof(int));
    L.length = 0;
}

// 当空间不够用时，扩展顺序表
void BroadList(SqList &L, int len){
    int* p = L.data;
    L.data = (int*)malloc((L.maxsize + len) * sizeof(int));
    for(int i = 0; i < L.maxsize; ++i){
        L.data[i] = p[i];
    }
    free(p);
    L.maxsize += len;
}

// 在顺序表的第 i 个位置插入元素 e
bool ListInsert(SqList &L, int i, int e){
    if (i < 1 || i > L.length + 1){
        return false;
    }
    if (L.length >= L.maxsize){
        return false;
    }
    for(int j = L.length; j >= i; --j){
        L.data[j] = L.data[j-1];
    }
    L.data[i-1] = e;
    L.length++;
    return true;
}

// 删除第 i 个位置的元素，把被删的值通过 e 带出去
bool ListDelete(SqList &L, int i, int &e){
    if(i < 1 || i > L.length){
        return false;
    }
    e = L.data[i-1];
    for(int j = i; j < L.length; j++){
        L.data[j-1] = L.data[j];
    }
    L.length--;
    return true;
}

// 依次打印表中的所有元素
void PrintList(SqList L){
    for(int i = 0; i< L.length; ++i){
        printf("%d ",L.data[i]);
    }
}

// 按值查找，返回元素 e 第一次出现的位置序号（从1开始），不存在返回 0
int LocateElem(SqList L, int e){
    for(int i = 0; i < L.length; i++){
        if(L.data[i] == e){
            return i+1;
        }
    }
    return 0;
}

// 按位查找，把第 i 个元素的值通过 e 带出去，成功返回1，失败返回0
int GetElem(SqList L, int i, int &e){
    if(i<1 || i>L.length){
        return 0;
    }
    e = L.data[i-1];
    return 1;
}


// 第 3 题  删除顺序表中所有值等于 x 的元素（不只删第一个，是全部删掉）
// 要求时间复杂度 O(n)，空间复杂度 O(1)（不能借助额外数组）
// 暴力解法
void delete_all_x_1(SqList &L, int x){
    for(int i=0; i<L.length; ++i){
        if(L.data[i] == x){
            for(int j = i; j < L.length - 1; ++j){
                L.data[j] = L.data[j+1];
            }
            L.length--;
        }
    }
}
// 优雅解法
void delete_all_x(SqList &L, int x){
    int length = 0;
    for (int i = 0; i < L.length; i++){
        if(L.data[i] != x)
            L.data[length++] = L.data[i];
    }
    L.length = length;
}

// 第4题：有序顺序表的操作
// 假设顺序表中元素是递增有序的：
// 写一个函数删除表中所有值在 [s, t] 区间内的元素（s < t）
// 利用有序性，尽量减少元素移动次数
bool delete_s_to_t(SqList &L, int s, int t)
{
    if(s >= t || L.length == 0)
        return false;
    if (L.data[0] > t || L.data[L.length - 1] < s)
        return false;
    
    int start = 0, end = 0;

    for (int i = 0; i < L.length; i++){
        if (L.data[i] >= s){
            start = i;
            break;
        }
    }

    for (int i = L.length -1; i >= start; i--){
        if (L.data[i] <= t){
            end = i;
            break;
        }
    }
    
    int movestep = end - start + 1;

    for (int i = end + 1; i < L.length; i++)
        L.data[i-movestep] = L.data[i];
    
    L.length -= movestep;
    return true;
}


// 第5题（综合一点）：合并两个有序顺序表
// 给定两个递增有序的顺序表 La 和 Lb，将它们合并成一个新的递增有序顺序表 Lc。
void combine(SqList La, SqList Lb, SqList &Lc){
    Lc.maxsize = La.length + Lb.length;
    Lc.data = (int*)malloc(sizeof(int)*Lc.maxsize);
    Lc.length = 0;
    int i = 0, j = 0;

    while (i < La.length && j < Lb.length){
        if (La.data[i] <= Lb.data[j])
            Lc.data[Lc.length++] = La.data[i++];
        else
            Lc.data[Lc.length++] = Lb.data[j++];
    }

    while (i < La.length)
        Lc.data[Lc.length++] = La.data[i++];

    while (j < Lb.length)
        Lc.data[Lc.length++] = Lb.data[j++];
    
}

// 第6题：删除有序数组中的重复元素
void delete_same_ele(SqList &L){
    if(L.length == 0)
        return;
    
    int write = 1;
    for(int read = 1; read < L.length; read++){
        if(L.data[read] != L.data[read - 1])
            L.data[write++] = L.data[read];
    }
    L.length = write;
}

// 第7题：给定一个顺序表，把所有值为 a 的元素移动到末尾，非零元素保持原来的相对顺序不变。
// 要求： 原地操作，O(n) 时间，O(1) 空间。
void move_all_a(SqList &L, int a){
    int write = 0;
    for(int read = 0; read<L.length; read++){
        if (L.data[read] != a)
            L.data[write++] = L.data[read];
    }
    for(int i = write; i < L.length; i++)
        L.data[i] = a;
}

void swap(int &a, int &b){
    int temp = a;
    a = b;
    b = temp;
}

// 第8题：按条件把数组分成两部分
// 给定一个顺序表和一个基准值 pivot，把所有小于 pivot 的元素移到前面，大于等于 pivot 的元素移到后面，不要求稳定性（即不要求相对顺序不变）。
// 要求： 原地操作，O(n) 时间，O(1) 空间。
void divide_with_pivot(SqList &L, int pivot){
    if(L.length <= 1)
        return;

    int low = 0, high = L.length - 1;
    while(low < high){
        while(L.data[low] < pivot && low < high)
            low++;
        while(L.data[high] >= pivot && low < high)
            high--;
        if(low < high)
            swap(L.data[low], L.data[high]);
    }    
}

void divide_with_pivot1(SqList &L, int pivot){
    int tag = 0;
    int i = 0;
    while(i < L.length - tag){
        if(L.data[i] <= pivot){
            ++i;
            continue;
        }
        else{
            swap(L.data[i], L.data[L.length-tag-1]);
            tag++;
        }
    }
}


int main(){
    SqList L;
    InitList(L);

    L.length = 8;

    L.data[0] = 1;
    L.data[1] = 2;
    L.data[2] = 6;
    L.data[3] = 7;
    L.data[4] = 4;
    L.data[5] = 3;
    L.data[6] = 9;
    L.data[7] = 8;

    PrintList(L);
    printf("\n");
    
    divide_with_pivot(L,10);

    PrintList(L);
    printf("\n");

    free(L.data);
    return 0;
}