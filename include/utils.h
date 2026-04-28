#ifndef UTILS
#define UTILS

#define CLEAR_KEYBOARD_BUFFER while (getchar() != '\n')
#define VERSION "1.1.0"

#define HOSTS_BACKUP    "hosts.bak"
#define HOSTS_PATH      "C:\\Windows\\System32\\drivers\\etc\\hosts"
#define SITES_PATH      "sites.txt"

char* current_time(void);
void FlushDNS();
int RestoreHostsToDefault();

#endif