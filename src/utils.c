#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "debug_msg.h"
#include "utils.h"

/* GETS THE CURRENT TIME AND RETURNS A STRING OF THE TIME FORMAT */
char* current_time(void) {
    time_t now = time(NULL);
	struct tm *t = localtime(&now);
  	static char time_string[100];

  	strftime(time_string, sizeof(time_string), "%d.%m.%Y %H:%M:%S", t);
	return time_string;
}

/* FLUSHES THE DNS -> "APPLIES" THE CHANGES MADE BY THE PROGRAM */
void FlushDNS() {
    info_message("Flushing DNS cache...");
    system("ipconfig /flushdns");
    ok_message("DNS cache flushed successfully");
}

/* RESTORES THE DEFAULT HOSTS FILE */
int RestoreHostsToDefault() {
    /* READ THE BACKUP FILE */
    FILE *fr, *fw;
    info_message("Opening \"hosts.bak\"");
    if((fr = fopen(HOSTS_BACKUP, "r")) == NULL) {
        error_message("Error opening \"hosts.bak\"");
        getchar();
        return 1;
    }
    info_message("Opening \"C:\\Windows\\System32\\drivers\\etc\\hosts\"");
    if((fw = fopen(HOSTS_PATH, "w")) == NULL) {
        error_message("Error opening \"C:\\Windows\\System32\\drivers\\etc\\hosts\"");
        getchar();
        return 1;
    }

    info_message("Restoring the default \"hosts\" file");
    char c;
    while((c = fgetc(fr)) != EOF) {
        fputc(c, fw);
    }

    /* CLOSING FILES */
    info_message("Closing opened files...");
    fclose(fr);
    fclose(fw);
    ok_message("Files closed successfully.");

    return 0;
}