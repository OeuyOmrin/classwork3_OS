#include <windows.h>
#include <stdio.h>

int main() {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    // Initialize memory to zero
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // Create child process to run mspaint.exe
    if (!CreateProcess(
        NULL,           // Application name (NULL means use command line)
        "mspaint.exe",  // Command line
        NULL,           // Process security attributes
        NULL,           // Thread security attributes
        FALSE,          // Inherit handles
        0,              // Creation flags
        NULL,           // Use parent environment
        NULL,           // Use parent current directory
        &si,            // Pointer to STARTUPINFO
        &pi             // Pointer to PROCESS_INFORMATION
    )) {
        printf("CreateProcess failed (%lu)\n", GetLastError());
        return 1;
    }

    printf("Child process created successfully.\n");
    printf("Process ID: %lu\n", pi.dwProcessId);

    // Wait until child process (mspaint) exits
    WaitForSingleObject(pi.hProcess, INFINITE);

    // Close process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}