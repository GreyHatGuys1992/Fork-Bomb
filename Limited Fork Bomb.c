// replicant5_win.c — auto-réplication limitée à 5 duplications
// MinGW : x86_64-w64-mingw32-gcc -O0 -o replicant5.exe replicant5_win.c
// MSVC  : cl /O2 replicant5_win.c

#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_GENERATIONS 5

int main(int argc, char **argv)
{
    int gen = (argc > 1) ? atoi(argv[1]) : 0;

    char self[MAX_PATH];
    if (!GetModuleFileNameA(NULL, self, sizeof(self)))
        return 1;

    CreateDirectoryA("C:\\Temp", NULL);

    printf("[PID %lu] Generation %d / %d\n",
           (unsigned long)GetCurrentProcessId(), gen, MAX_GENERATIONS);
    fflush(stdout);

    /* Journal partagé : pratique à filmer, toutes les générations y écrivent */
    FILE *log = fopen("C:\\Temp\\replication.log", "a");
    if (log) {
        fprintf(log, "generation=%d  pid=%lu  source=%s\n",
                gen, (unsigned long)GetCurrentProcessId(), self);
        fclose(log);
    }

    if (gen >= MAX_GENERATIONS) {
        printf("Limite atteinte - arret de la chaine.\n");
        return 0;
    }

    char dst[MAX_PATH];
    wsprintfA(dst, "C:\\Temp\\repl_gen%d_%lu.exe",
              gen + 1, (unsigned long)GetCurrentProcessId());

    if (!CopyFileA(self, dst, FALSE)) {
        printf("Echec de la copie (erreur %lu)\n", GetLastError());
        return 1;
    }

    /* Ligne de commande complète : le chemin entre guillemets + le numéro de génération */
    char cmd[MAX_PATH + 32];
    wsprintfA(cmd, "\"%s\" %d", dst, gen + 1);

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        printf("Echec de CreateProcess (erreur %lu)\n", GetLastError());
        return 1;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);   /* on attend l'enfant :
                                                     la chaîne s'éteint proprement */
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    printf("[PID %lu] Ma copie est terminee.\n", (unsigned long)GetCurrentProcessId());
    return 0;
}
