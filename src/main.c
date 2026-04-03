#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "curl.h"
#include "acl.h"

void print_help() {
    printf("Pandora commands:\n"
           " - pandora install <name> <version> -- installs the specified package\n");
}

void install_package(char *name, char *version) {
    // Install flow
    // 1. Check for general configuration
    
    // Config file is at $HOME/conf/pandora.conf
    char *home = getenv("HOME");
    if (!home) {
        printf("Error: $HOME variable unset! Pandora cannot locate it's config file (looking for $HOME/conf/pandora.conf). Please set $HOME and try again!\n");
        exit(1);
    }
    char *buffer = malloc(strlen(home) + 19);   // 20 is the length of the below string, +1 for the NULL terminator
    sprintf(buffer, "%s/conf/pandora.conf", home); 

    AclBlock *config = acl_parse_file(buffer);
    if (!config) {
        printf("Error: Failed to parse %s. Please ensure that your pandora config is correct, and try again!\n", buffer);
        exit(1);
    }

    free(buffer);

    char *default_mirror_index;
    if (!acl_get_string(config, "Pandora.Mirrors.mirror[\"default\"].index", &default_mirror_index)) {
        printf("Failed to get default mirror index (path Pandora.Mirrors.mirror[\"default\"].index). Please ensure your mirror config contains an default mirror\n");
        exit(1);
    }

    if (!curl_global_init(0)) {
        printf("Failed to initialise curl. Check your internet connection\n");
        exit(1);
    }

    buffer = malloc(strlen(home) + 19);
    sprintf(buffer, "%s/pandora/index.acl", home);

    struct stat st;
    if (!stat(default_mirror_index, &st)) {
        
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        print_help();
        return 1;
    }
    
    if (strcmp(argv[1], "install") == 0) {
        if (argc < 4) {
            print_help();
            return 1;
        }
        install_package(argv[2], argv[3]);
    } else {
        print_help();
    }
    return 0;
}