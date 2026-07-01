
#include <stdio.h>
#include <stdlib.h>

// 2010统考真题
// n个整数存放在一个一维数组R中
// 将R中保存的序列循环左移p（0<p<n）个位置
void cycle_left_move_p(int *R, int p, int length){
    int *temp = (int*)malloc(p*sizeof(int));
    for(int i=0; i<p; i++)
        temp[i] = R[i];
    for(int i=p; i<length; i++)
        R[i-p] = R[i];
    for(int i=0; i<p; i++)
        R[i+length-p] = temp[i];
    free(temp);
}


// 将区间[left,right]内的元素逆置
void reverse(int left, int right, int* arr){
    while (left<right){
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        ++left;
        --right;
    }
}


void cycle_left_move_p_optimal(int *R, int p, int length){
    reverse(0, p-1, R);         // 前p个元素逆置
    reverse(p, length-1, R);    // 后length-p个元素逆置
    reverse(0, length-1, R);    // 整体再逆置
}


int main(){

    int R[7] = {1,2,3,4,5,6,7};
    int length = sizeof(R)/sizeof(int);
    for(int i=0; i<length; ++i)
        printf("%d ",R[i]);
    printf("\n");

    cycle_left_move_p_optimal(R, 3, length);

    for(int i=0; i<length; ++i)
        printf("%d ",R[i]);
    printf("\n");

    return 0;
}
