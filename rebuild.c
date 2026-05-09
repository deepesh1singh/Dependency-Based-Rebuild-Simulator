#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_DEPS 100
#define MAX_NODES 1000

// Read dependencies for a specific foodule from foodep.txt
void read_dependencies(int foodule, int *n, int deps[], int *num_deps) {
    FILE *fp = fopen("foodep.txt", "r");
    if (!fp) {
        perror("Error opening foodep.txt");
        exit(1);
    }

    // Read total number of foodules
    fscanf(fp, "%d", n);

    // Skip to the correct line for this foodule
    char line[1024];
    for (int i = 0; i < foodule; i++) {
        if (!fgets(line, sizeof(line), fp)) {
            fprintf(stderr, "Error: Invalid foodule number\n");
            exit(1);
        }
    }

    // Read dependencies
    if (fgets(line, sizeof(line), fp)) {
        *num_deps = 0;
        char *token = strtok(line, ": \n");
        token = strtok(NULL, " \n");  // Skip the foodule number
        while (token != NULL && *num_deps < MAX_DEPS) {
            deps[(*num_deps)++] = atoi(token);
            token = strtok(NULL, " \n");
        }
    }

    fclose(fp);
}

// Read the visited array from done.txt
void read_visited(char visited[], int n) {
    FILE *fp = fopen("done.txt", "r");
    if (fp) {
        fread(visited, 1, n, fp);
        fclose(fp);
    }
}

// Write the visited array to done.txt
void write_visited(char visited[], int n) {
    FILE *fp = fopen("done.txt", "w");
    if (!fp) {
        perror("Error opening done.txt for writing");
        exit(1);
    }
    fwrite(visited, 1, n, fp);
    fclose(fp);
}

// Print rebuild message based on dependencies
void print_rebuild_message(int foodule, int deps[], int num_deps, char visited[]) {
    if (num_deps == 0) {
        printf("foo%d rebuilt\n", foodule);
        return;
    }

    printf("foo%d rebuilt from", foodule);
    for (int i = 0; i < num_deps; i++) {
        if (visited[deps[i] - 1] == '1') {
            printf(" foo%d", deps[i]);
            if (i < num_deps - 1) printf(",");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <foodule_number> [child]\n", argv[0]);
        return 1;
    }

    int foodule = atoi(argv[1]);
    int n, num_deps;
    int deps[MAX_DEPS];
    char visited[MAX_NODES] = {0};

    // Read dependencies for this foodule
    read_dependencies(foodule, &n, deps, &num_deps);

    // Initialize visited array if root process
    if (argc == 2) {
        memset(visited, '0', n);
        write_visited(visited, n);
    }

    // Process each dependency
    for (int i = 0; i < num_deps; i++) {
        read_visited(visited, n);
        
        // If dependency not yet rebuilt
        if (visited[deps[i] - 1] == '0') {
            pid_t pid = fork();
            
            if (pid < 0) {
                perror("Fork failed");
                exit(1);
            } else if (pid == 0) {  // Child process
                char dep_str[10];
                sprintf(dep_str, "%d", deps[i]);
                execlp(argv[0], argv[0], dep_str, "child", NULL);
                perror("Exec failed");
                exit(1);
            } else {  // Parent process
                int status;
                waitpid(pid, &status, 0);
            }
        }
    }

    // Read final state of visited array
    read_visited(visited, n);

    // Mark this foodule as rebuilt
    visited[foodule - 1] = '1';
    write_visited(visited, n);

    // Print rebuild message
    print_rebuild_message(foodule, deps, num_deps, visited);

    return 0;
}