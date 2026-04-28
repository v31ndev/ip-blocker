/*
    ADD:
    - Removing blocked sites - clearing the hosts file
    - Backup of the hosts file
*/

#include <stdio.h>
#include <time.h>
#include <ctype.h>
#include "chckadmin.h"

#define CLEAN_KEYBOARD_BUFFER while (getchar() != '\n')
#define VERSION "1.0.5"

char* current_time(void);

int main() {
    /* PROGRAM INFO */
    printf("IP Blocker\n");
    printf("Version: %s\n", VERSION);
    printf("Made by v31ndev\n");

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
    CLEAN_KEYBOARD_BUFFER;

    new_paragraph();

    /* CHECKING FOR ADMIN PRIVILEGES */
    info_message("Checking if running with Administrator privileges...");
    if(CheckAdminPrivileges() == 1)
        return 1;

    new_paragraph();

    /* OPENING SITES.TXT - SITES TO BLOCK */
    info_message("Attempting to open \"sites.txt\" file...");
    FILE *fr; /* "sites.txt" -> read file */
    
    if ((fr = fopen("sites.txt", "r")) == NULL) {
        error_message("Could not open \"sites.txt\" file.");
        getchar(); // Wait for user input before closing
        return 1;
    }
    ok_message("\"sites.txt\" opened successfully.");

    new_paragraph();

    /* OPENING HOSTS FILE */
    info_message("Attempting to open hosts file...");
    FILE *fa; /* hosts file -> append file */
    if ((fa = fopen("C:\\Windows\\System32\\drivers\\etc\\hosts", "a")) == NULL) {
        error_message("Could not open hosts file.");
        fclose(fr);
        getchar(); // Wait for user input before closing
        return 1;
    }
    ok_message("hosts file opened successfully.");
    
    new_paragraph();

    /* READING SITE BY SITE FROM SITES.TXT AND APPENDING THEM TO THE HOSTS FILE */
    char site[256];
    info_message("Reading sites from \"sites.txt\" and appending to hosts file...");
    fprintf(fa, "\n");
    fprintf(fa, "# v31n's IP Blocker v%s, %s\n", VERSION, current_time());
    while((fgets(site, sizeof(site), fr)) != NULL){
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

    new_paragraph();

    /* FLUSHING DNS */
    info_message("Flushing DNS cache...");
    system("ipconfig /flushdns");
    ok_message("DNS cache flushed successfully");

    new_paragraph();

    /* END OF PROGRAM */
    printf("Restart your browser to apply changes\n");
    printf("Program completed successfully\n");
    printf("Press Enter to exit\n");
    getchar(); // Wait for user input before closing
    return 0;
}

char* current_time(void) {
    time_t now = time(NULL);
	struct tm *t = localtime(&now);
  	char time_string[100];

  	strftime(time_string, sizeof(time_string), "%d.%m.%Y %H:%M:%S", t);
	return time_string;
}