#include <iostream>
using namespace std;

//每次查询数组中大于等于数字q的第一个元素
// 保证q小于等于最大元素

typedef int element_type;//预设这个数组元素类型是整型

//对于有序数组，利用二分查找进行寻找
element_type find_ge (element_type * arr, int n, element_type q){
    int left = 0, right = n - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] >= q){
            right = mid;
        }
        else {
            left = mid + 1;
        }
    }
    return arr[left];


}

int main() {
    int n, Q;//数组元素个数和查找次数
    cin >> n >> Q;
    element_type * arr = (element_type *)malloc(sizeof(element_type) * n);
    //初始化数组
    for (int i = 0; i < n; ++i) {
        element_type element;
        cin >> element;
        arr[i] = element;
        //cout << "arr["<< i <<"] = "<< arr[i] <<endl;
    }
    //cout << "n = " << n <<", Q = " << Q <<endl;

    //开始进行Q次查找
    while (Q--){
        element_type q;//每次进行比较的元素q
        cin >> q;
        //进行一次检查，解决q很大的情况
        if (q > arr[n - 1]){
            //cout <<"q is bigger than any element"<<endl;
            continue;
        }
        element_type element = find_ge(arr, n, q);
        cout << element <<endl;
    }

    free(arr);//释放分配的数组
    return 0;
}
