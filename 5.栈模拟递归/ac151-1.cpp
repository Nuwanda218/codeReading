#include <iostream>
#include <stack>
#include <math.h>
#include <vector>
using namespace std;

//去除多余的括号
// 检查表达式是否合法（防止右括号多余）
string cleanInvalidParentheses(const string &expr) {//传入原始表达式。修饰完毕后返回修改完毕的表达式
    stack<int> leftP;//用栈来存储左括号
    vector<bool> keep(expr.size(), true);//用一个数组来标记这个位置的括号是否要去除

    for (int i = 0; i < expr.size(); i++) {

        if (expr[i] == '(') {
            leftP.push(i);//把左括号的下标压入栈
        }else if (expr[i] == ')') {

            if (!leftP.empty()) {
                leftP.pop();//先标记右括号是否需要删除：栈中不为空，说明有左括号与之成对，不删
            }else {
                keep[i] = false;//栈空，说明没有与之成对的左括号，此右括号需要删除
            }
        }
    }
    while (!leftP.empty()) {
        keep[leftP.top()] = false;//匹配完右括号，多余的左括号全部删除
        leftP.pop();
    }

    string res;
    for (int i = 0; i < expr.size(); ++i)
        if (keep[i]) {
            res += expr[i];
            //cout << res <<endl;
        }//根据符号，保留成对的括号
    return res;
}

// 判断一对最外层括号是否包裹整个表达式
bool isWholeWrapped(const string &res) {
    if (res.size() < 2 || res.front() != '(' || res.back() != ')') {
        return false;//表达式中无完整的括号包裹，将不需要删括号
    }
    int depth = 0;
    for (int i = 0; i < res.size(); ++i) {
        if (res[i] == '(') {
            depth++;
        }else if (res[i] == ')') {
            depth--;
        }
        if (depth == 0 && i != res.size() - 1) {
            return false; // 在末尾前括号就闭合了，说明不是整体包裹
        }
    }
    return true;
}

// 递归去除整体多余括号
string removeRedundantParentheses(string expression) {
    expression = cleanInvalidParentheses(expression); // 先清理不成对的括号
    while (isWholeWrapped(expression)) {
        expression = expression.substr(1, expression.size() - 2);
    }
    return expression;
}


//执行运算
int applyOp(int a, char op, int b) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return pow(a,b);
    }
    return 0;
}


//标注运算符优先级
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}


int evaluate (const string& expression) {
    stack<int> values;
    stack<char> ops;
    for (int i = 0; i < expression.size(); i++) {
        //首先区分负号和减号
        char ch = expression[i];

        // 如果是负号并且是“作为一元负号”的情形
        if (ch == '-') {
            bool isUnary = (i == 0) ||
                           (expression[i-1] == '(') ||
                           (expression[i-1] == '+') ||
                           (expression[i-1] == '-') ||
                           (expression[i-1] == '*') ||
                           (expression[i-1] == '/') ||
                           (expression[i-1] == '^');
            if (isUnary) {
                // 如果一元负号后面直接是数字，读取负数（如 -123）
                int j = i + 1;
                if (j < expression.size() && isdigit(expression[j])) {
                    int value = 0;
                    while (j < expression.size() && isdigit(expression[j])) {
                        value = value * 10 + (expression[j] - '0');
                        ++j;
                    }
                    values.push(-value);
                    i = j - 1;
                    continue;
                }
                    // 如果一元负号后面是 '(' 或其他非数字（例如 "-("），
                    // 用 "-1*( ... )" 的办法
                else if (j < expression.size() && expression[j] == '(') {
                    int start = j + 1;
                    int depth = 1;
                    while (j + 1 < expression.size() && depth > 0) {
                        ++j;
                        if (expression[j] == '(') {
                            depth++;
                        }
                        else if (expression[j] == ')') {
                            depth--;
                        }
                    }
                    // 提取括号内部子表达式
                    string inside = expression.substr(start, j - start);
                    int subval = evaluate(inside); // 递归调用求值
                    values.push(-subval);
                    i = j; // 跳过整个括号
                    continue;
                }
            }
        }

        //读取全部数字：解析完整数字并压入 values
        if (expression[i] >= '0' && expression[i] <= '9') {//如果表达式以数字开头
            int value = 0; //存储单个数值,赋0是因为超过10的数字要存储多次
            int j = i;
            while (expression[j] >= '0' && expression[j] <= '9') {
                value = value * 10 + expression[j] - '0';
                j++;
            }
            //cout << "单个value读取为：" << value << endl;
            values.push(value);
            i = j - 1;//从第一个数字的结束位置继续存储
        }

        else {//如果表达式开头是运算符

            if (expression[i] == '('){
                ops.push('(');//遇到左括号直接入栈
            }

            else if (expression[i] == ')'){
                //遇到右括号，计算到左括号弹出为止
                while (!ops.empty() && ops.top() != '('){
                    int right = values.top();
                    values.pop();//弹出运算符右侧数据
                    int left = values.top();
                    values.pop();
                    char op = ops.top();
                    ops.pop(); //准备好需要参与运算的左右数值和运算符
                    values.push(applyOp(left, op, right)); //计算完毕后压入栈
                }
                ops.pop(); //弹出（
            }

            else {// 当前字符是+ - * /运算符
                while (!ops.empty() && precedence(ops.top()) >= precedence(expression[i])) {//比较运算符优先级
                    int right = values.top(); values.pop();
                    int left = values.top(); values.pop();
                    char op = ops.top(); ops.pop();
                    values.push(applyOp(left, op, right));//如果已入栈的运算符等级高于此时字符串中的运算符等级，进行运算
                }
                ops.push(expression[i]);//等级不低于栈顶运算符等级，入栈等待

            }


        }
    }
    //循环从头到尾处理一次表达式之后，ops中只剩下+ -
    while (!ops.empty()) {
        int right = values.top(); values.pop();
        int left = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(applyOp(left, op, right));
    }

    return values.top();
}
int main (){
    string expression;
    getline(cin, expression); //读取表达式
    //如果实际使用，还需要删除空格
    //去除表达式中重复的括号
    //cout << "表达式读取为:" << expression <<endl;
    /*表达式计算
     1.value和op分别入栈
     2.出栈运算
     3.返回结果
     */
    string expression_cleaned = removeRedundantParentheses(expression);
    //cout << "去除多余括号后：" << expression_cleaned << endl;
    cout << evaluate(expression_cleaned) << endl;
    return 0;
}