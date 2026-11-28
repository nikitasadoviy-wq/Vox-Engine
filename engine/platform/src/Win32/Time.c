#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vox/platform/Time.h>
double vox_time_now_seconds(void) {
    LARGE_INTEGER counter;
    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart == 0) return 0.0;
    if (!QueryPerformanceCounter(&counter)) return 0.0;
    return (double)counter.QuadPart / (double)frequency.QuadPart;
}
