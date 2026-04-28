#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#include "utils.h"
#include "chckadmin.h"
#include "debug_msg.h"

int main() {
    /* PROGRAM INFO */
    printf("IP Blocker\n");
    printf("Version: %s\n", VERSION);
    printf("Made by v31ndev, 2025\n");

    new_paragraph();

    /* WARNINGS */
    warning_message("This program can be run only on Windows machines.");
    warning_message("The author is not responsible for any damage caused by this program.");
    warning_message("This program must be run as Administrator.");
    printf("\nContinue?\n[Y]es / [N]o: ");

    char choice = tolower(getchar());
    if (choice == 'n') {
        info_message("Exiting program...\n");
        return 0;
    }
    else if (choice != 'y') {
        error_message("Invalid choice. Exiting program...\n");
        return 1;
    }
    CLEAR_KEYBOARD_BUFFER;

    /* CHECKING FOR ADMIN PRIVILEGES */
    info_message("Checking if running with Administrator privileges...");
    if(CheckAdminPrivileges())
        return 1;

    new_paragraph();

    /* SELECTION MENU */
    printf("Choose an action:\n");
    printf("1.\tBlock sites using \"sites.txt\"\n");
    printf("2.\tReset all blocked sites\n");
    printf("Your choice: ");
    choice = getchar();

    new_paragraph();

    if(choice == '1') {

        if(RestoreHostsToDefault())
            return 1;

        /* OPENING SITES.TXT - SITES TO BLOCK */
        info_message("Attempting to open \"sites.txt\"");
        FILE *fr; /* "sites.txt" -> read file */
        
        if ((fr = fopen("sites.txt", "r")) == NULL) {
            error_message("Could not open \"sites.txt\"");
            getchar(); /* Wait for user input before closing */
            return 1;
        }
        ok_message("\"sites.txt\" opened successfully.");

        new_paragraph();

        /* OPENING HOSTS FILE */
        info_message("Attempting to open \"C:\\Windows\\System32\\drivers\\etc\\hosts\" ...");
        FILE *fa; /* hosts file -> append file */
        if ((fa = fopen(HOSTS_PATH, "a")) == NULL) {
            error_message("Could not open \"C:\\Windows\\System32\\drivers\\etc\\hosts\"");
            fclose(fr);
            getchar(); /* Wait for user input before closing */
            return 1;
        }
        ok_message("\"C:\\Windows\\System32\\drivers\\etc\\hosts\" file opened successfully.");
        
        new_paragraph();

        /* READING SITE BY SITE FROM SITES.TXT AND APPENDING THEM TO THE HOSTS FILE */
        char site[256];
        info_message("Reading sites from \"sites.txt\" and appending to hosts file...");
        fprintf(fa, "\n\n");
        fprintf(fa, "# v31n's IP Blocker v%s, %s\n", VERSION, current_time());  /* PROGRAM SIGNATURE IN HOSTS FILE */
        while((fgets(site, sizeof(site), fr)) != NULL) {
            site[strcspn(site, "\n")] = '\0';

            char message[1024];
            snprintf(message, sizeof(message), "Blocking site: %s", site);
            info_message(message);

            char line[1024];
            snprintf(line, sizeof(line), "127.0.0.1\t%s\n", site);
            fprintf(fa, "%s", line);
        }
        printf("\n");
        ok_message("All sites from \"sites.txt\" have been blocked successfully.");

        new_paragraph();

        /* CLOSING FILES */
        info_message("Closing opened files...");
        fclose(fr);
        fclose(fa);
        ok_message("Files closed successfully.");
    }
    else if(choice == '2') {
        if(RestoreHostsToDefault())
            return 1;
    }
    else {
        error_message("Invalid choice. Exiting program...");
    }
    CLEAR_KEYBOARD_BUFFER;

    new_paragraph();

    /* FLUSHING DNS */
    FlushDNS();

    new_paragraph();

    /* END OF PROGRAM */
    printf("Restart your browser to apply changes\n");
    printf("Program completed successfully\n");
    printf("Press Enter to exit\n");
    getchar(); /* Wait for user input before closing */
    return 0;
}