#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

bool is_service_name_safe(const char *service_name){
    
    if(service_name==NULL || strlen(service_name) == 0 || strlen(service_name) > 128) {
            return false;
    }

    for (int i = 0; service_name[i] != '\0'; i++){
        char c = service_name[i];

        if (!isalnum(c) && c != '.' && c != '-' && c != '_') {
            return false; 
        }
    }
    
    return true;
}

int read_and_save_service_log(const char *service_name, bool is_saved){


    if(!is_service_name_safe(service_name)){
        fprintf(stderr, "Error: Invalid service name provided.\n");
        return 0;
    }
    
    pid_t pid = fork();

    if (pid < 0){
        perror("fork error");

        return 0;
    }

    if (pid == 0){
        
        if (is_saved) {
            char filename[256];
            
            snprintf(filename, sizeof(filename), "%s.log", service_name);
            
            int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);

            if (fd == -1) {
                perror("open failed");
                exit(1);
            }
            
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
        }


        char *args[] = {"/usr/bin/journalctl", "-u", (char *)service_name, "-n", "10", NULL};

        execvp(args[0], args);

        perror("Failed to execute journalctl");

        exit(1);

    } else {
        
        int status;

        waitpid(pid, &status, 0);

        return WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }

}

