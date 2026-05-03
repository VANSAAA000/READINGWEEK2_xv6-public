// spin.c
#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
    int i;
    // 执行一个很长的空循环，占用CPU
    for (i = 0; i < 100000000; i++) ;
    exit();
}
