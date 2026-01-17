// 尝试引入MathLib的私有头文件（验证是否传递）
#include "math_private.hpp"

int main() {
    // 尝试调用私有函数
    int result = add_private(10, 20);
    return 0;
}