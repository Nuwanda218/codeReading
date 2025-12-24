#include <iostream>
using namespace std;

void divide(int input) {
    bool un_first = false;//判断是否为第一次输出，来确定是否输出'+'
    while (input) {
        int t = 31 - __builtin_clz(input); //每次都找出最大的指数，为接下来分解这个指数做准备
        //cout << "此时最大的指数为：" << t << "   "<<endl;
        if (un_first) {
            cout << "+";
        }
        if (t == 0){
            cout << "2(0)";
        }else if (t == 1) {
            cout << "2";
        } else {
            cout << "2(";
            divide(t);
            cout << ")";
        }
        input ^= (1 << t);//减去已经完成分解的第一部分，然后继续分解
        un_first = true;
    }
}

int main() {
    int input;
    cin >> input;
    divide(input);
    return 0;
}