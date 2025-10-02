#include "types.h"
#include "user.h"

int main() {
    int pid = getpid();
    printf(1, "My PID: %d\n", pid);
    printf(1, "Ticks running so far: %d\n", ticks_running(pid));
    for(volatile int i = 0; i < 100000000; i++); // busy work
    printf(1, "Ticks running now: %d\n", ticks_running(pid));
    exit();
}
