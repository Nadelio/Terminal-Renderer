// Source - https://stackoverflow.com/a/17283549
// Posted by Adi Shavit, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-17, License - CC BY-SA 3.0

#include <windows.h>

/// @brief Sleep for a set amount of nanoseconds
/// @param usec Number of nanoseconds to sleep
void usleep(__int64 usec) 
{ 
    HANDLE timer; 
    LARGE_INTEGER ft; 

    ft.QuadPart = -(10*usec); // Convert to 100 nanosecond interval, negative value indicates relative time

    timer = CreateWaitableTimer(NULL, TRUE, NULL); 
    SetWaitableTimer(timer, &ft, 0, NULL, NULL, 0); 
    WaitForSingleObject(timer, INFINITE); 
    CloseHandle(timer); 
}
