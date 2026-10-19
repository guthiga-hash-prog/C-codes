#include <stdio.h>
#include <stdlib.h>
#include <string.h>  
// use string.h instead of cstring

int main() {
    // Execute the command to get Wi-Fi profiles
    system("netsh wlan show profiles > profiles.txt");

    // Open the file containing the profiles
    FILE *fp = fopen("profiles.txt", "r");
    if (fp == NULL) {
        printf("Failed to open profiles.txt\n");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        // Check if the line contains a profile name
        if (strstr(line, "All User Profile")) {
            char profile[256];
            sscanf(line, "    All User Profile     : %255[^\n]", profile);

            // Execute the command to get the password for the profile
            char command[512];
            sprintf(command, "netsh wlan show profile name=\"%s\" key=clear > password.txt", profile);
            system(command);

            // Open the file containing the password
            FILE *pfp = fopen("password.txt", "r");
            if (pfp == NULL) {
                printf("Failed to open password.txt\n");
                continue;
            }

            char pline[256];
            while (fgets(pline, sizeof(pline), pfp)) {
                // Check if the line contains the password
                if (strstr(pline, "Key Content")) {
                    char password[256];
                    sscanf(pline, "    Key Content            : %255[^\n]", password);
                    printf("Profile: %s, Password: %s\n", profile, password);
                }
            }
            fclose(pfp);
        }
    }
    fclose(fp);

    return 0;
}

