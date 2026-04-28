#include <windows.h>
#include <stdio.h>
#include "chckadmin.h"
#include "debug_msg.h"

/* Returns 1 if the program is running with Administrator privileges, 0 if not */
int IsUserAdmin() {
    BOOL isAdmin = FALSE;
    HANDLE token = NULL;

    // Open the access token of the current process
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        TOKEN_ELEVATION elevation;
        DWORD size;

        // Check if the token is elevated (admin privileges)
        if (GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size)) {
            isAdmin = elevation.TokenIsElevated;
        }
        CloseHandle(token);
    }

    return isAdmin;
}

int CheckAdminPrivileges() {
    if (IsUserAdmin()) {
        ok_message("Running with Administrator privileges.");
        info_message("Proceeding with the rest of the program...");
        return 0;
    } else {
        error_message("This program requires Administrator privileges to run.");
        MessageBox(NULL, "This program requires Administrator privileges to run.", "Error", MB_OK | MB_ICONERROR);
        getchar(); /* Wait for user input before closing */
        return 1;
    }
}