#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
    printf(1, "my pid: %d, pid+1: %d\n", getpid(), getpid_plus());
    exit();
}
