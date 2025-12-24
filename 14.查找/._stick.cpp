#include <iostream>
using namespace std;

void Sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        // 每次遍历将最大的元素放到末尾
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // 交换元素
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// 计数三角形三元组的函数
int countTriangle(int* lengths, int n) {
    if (n < 3) {
        return 0;
    }

    Sort(lengths, n);

    int count = 0;

    for (int i = n - 1; i >= 2; i--) {
        int left = 0;
        int right = i - 1;

        while (left < right) {
            if ((long long)lengths[left] + lengths[right] > lengths[i]) {
                count += (right - left);
                right--;
            } else {
                left++;
            }
        }
    }

    return count;
}

int main() {
    int n;//木棍个数
    cin >> n;

    int * lengths = (int *)malloc(sizeof(int) * n);
    //初始化数组
    for (int i = 0; i < n; i++) {
        cin >> lengths[i];
        //cout << "lengths["<< i <<"] = "<< lengths[i] <<endl;
    }
    //cout << "n = " << n <<endl;

    int result = countTriangle(lengths, n);
    cout << result << endl;


    free(lengths);//释放分配的数组
    return 0;
}
