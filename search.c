#include <stdio.h>
#include <string.h>
#include <dirent.h>

int count_word(FILE *fp, char *word) {
    char temp[100];
    int count = 0;

    while (fscanf(fp, "%s", temp) != EOF) {
        if (strcasecmp(temp, word) == 0)
            count++;
    }
    return count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("No query provided\n");
        return 1;
    }

    char *query = argv[1];
    struct dirent *entry;

    DIR *dir = opendir("uploads");

    if (dir == NULL) {
        printf("Could not open uploads folder\n");
        return 1;
    }

    int max = 0;
    char best_file[100] = "";

    FILE *out = fopen("result.txt", "w");

    while ((entry = readdir(dir)) != NULL) {
        if (strstr(entry->d_name, ".txt")) {
            char path[200];
            sprintf(path, "uploads/%s", entry->d_name);

            FILE *fp = fopen(path, "r");
            int count = count_word(fp, query);

            printf("%s → %d matches\n", entry->d_name, count);
            fprintf(out, "%s → %d matches\n", entry->d_name, count);

            if (count > max) {
                max = count;
                strcpy(best_file, entry->d_name);
            }

            fclose(fp);
        }
    }

    fprintf(out, "\nMost relevant: %s\n", best_file);
    printf("\nMost relevant: %s\n", best_file);

    fclose(out);
    closedir(dir);

    return 0;
}
