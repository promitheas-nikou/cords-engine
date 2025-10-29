//
// Created by promitheas on 29/10/2025.
//

#include "DebugTimer.h"

#include <cstdio>
#include <ctime>
timespec debug_cur;
timespec debug_prev;

double debug_convert_time(timespec s) {
    return s.tv_sec + s.tv_nsec / 1000000000.0;;
}

double debug_cur_time() {
    clock_gettime(CLOCK_MONOTONIC, &debug_cur);
    return debug_convert_time(debug_cur);
}
void debug_mark_time() {
    clock_gettime(CLOCK_MONOTONIC, &debug_prev);
}

void debug_printdiff(const char* str) {
    printf("%s: %lfs\n",str,debug_cur_time()-debug_convert_time(debug_prev));
}
void debug_printtime(const char *str) {
    printf("%s: %lfs\n",str,debug_cur_time());
}
