#include <iostream>
#include <stack>
#include <math.h>
#include <vector>
using namespace std;
//对表达式的修饰继续沿用之前的做法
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

// 标注运算符优先级
/*
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}
*/

// 处理表达式中的数字
int parseNumber(const string& expression, int& pos) {
    int value = 0;
    while (pos < expression.size() && isdigit(expression[pos])) {
        value = value * 10 + (expression[pos] - '0');
        pos++;
    }
    //cout << "提取数字为；" << value <<endl;
    return value;//每次只返回一个数字
}

// 跳过空格
/*
void skipSpaces() {
    while (pos < expr.size() && expr[pos] == ' ') {
        pos++;
    }
}
*/
// 前向声明（因为函数相互调用）
int parseExpression(const string& expr, int& pos);
int parseTerm(const string& expr, int& pos);
int parseExponent(const string& expr, int& pos);

// 解析数字或括号表达式（最高优先级）
int parsePrimary(const string& expr, int& pos) {
    //skipSpaces(expr, pos);

    if (pos >= expr.size()) {
        return 0;
    }

    // 处理数字
    if (isdigit(expr[pos])) {
        return parseNumber(expr, pos);
    }

    // 处理括号表达式
    if (expr[pos] == '(') {
        pos++; // 跳过 '('
        int result = parseExpression(expr, pos); // 递归解析括号内的表达式
        //skipSpaces(expr, pos);
        if (pos < expr.size() && expr[pos] == ')') {
            pos++; // 跳过 ')'
        }
        return result;
    }

    // 处理一元负号
    if (expr[pos] == '-') {
        pos++; // 跳过 '-'
        return -parsePrimary(expr, pos); // 对后面的因子取负
    }

    // 处理一元正号（直接忽略）
    if (expr[pos] == '+') {
        pos++; // 跳过 '+'
        return parsePrimary(expr, pos);
    }

    return 0; // 默认返回值
}

// 解析指数运算（右结合）
int parseExponent(const string& expr, int& pos) {
    int left = parsePrimary(expr, pos);
    //skipSpaces(expr, pos);

    while (pos < expr.size() && expr[pos] == '^') {
        char op = expr[pos];
        pos++; // 跳过 '^'
        //skipSpaces(expr, pos);

        // 指数是右结合的，所以递归调用parseExponent
        int right = parseExponent(expr, pos);
        left = applyOp(left, op, right);
        //skipSpaces(expr, pos);
    }
    //cout << "指数运算法结果为：" << left <<endl;
    return left;
}

// 解析乘除法
int parseTerm(const string& expr, int& pos) {
    int left = parseExponent(expr, pos);
    //skipSpaces(expr, pos);

    while (pos < expr.size() && (expr[pos] == '*' || expr[pos] == '/')) {
        char op = expr[pos];
        pos++; // 跳过运算符
        //skipSpaces(expr, pos);

        int right = parseExponent(expr, pos);
        left = applyOp(left, op, right);
        //skipSpaces(expr, pos);
    }
    //cout << "乘除法结果为：" << left <<endl;
    return left;
}

// 解析加减法（最低优先级）
int parseExpression(const string& expr, int& pos) {
    int left = parseTerm(expr, pos);
    //skipSpaces(expr, pos);
    //cout << "加减法前结果为：" << left <<endl;
    int result;
    while (pos < expr.size() && (expr[pos] == '+' || expr[pos] == '-')) {
        char op = expr[pos];
        pos++; // 跳过运算符
        //skipSpaces(expr, pos);

        int right = parseTerm(expr, pos);
        left = applyOp(left, op, right);
        //skipSpaces(expr, pos);
    }
    //cout << "加减法结果为：" << left <<endl;
    return left;
}

// 求值入口函数
int evaluateExpression(const string& expression) {
    int pos = 0;
    return parseExpression(expression, pos);
}

int main() {
    string expression;
    getline(cin, expression);

    string expression_cleaned = removeRedundantParentheses(expression);
    //cout << "去除多余括号后：" << expression_cleaned << endl;

    int result = evaluateExpression(expression_cleaned);
    cout << result << endl;
    return 0;
}