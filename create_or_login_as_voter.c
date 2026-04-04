
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "voter.h"

#define VOTER_FILE "voter_list.txt"
#define BALLOT_FILE "votes.txt"

static void generate_string_id(char *buffer, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int i;

    for (i = 0; i < length; i++) {
        buffer[i] = charset[rand() % (int)(sizeof(charset) - 1)];
    }
    buffer[length] = '\0';
}

static int voter_id_exists(const char *id) {
    FILE *fp;
    char line[512];
    char saved_id[7];
    char saved_name[MAX_TEXT];
    char saved_province[MAX_TEXT];
    char saved_sex[MAX_TEXT];
    int saved_voted;

    fp = fopen(VOTER_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%6[^,],%99[^,],%99[^,],%99[^,],%d", saved_id, saved_name, saved_province, saved_sex, &saved_voted) == 5) {
            if (strcmp(saved_id, id) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

static int voter_profile_exists(const char *name, const char *province, const char *sex) {
    FILE *fp;
    char line[512];
    char saved_id[7];
    char saved_name[MAX_TEXT];
    char saved_province[MAX_TEXT];
    char saved_sex[MAX_TEXT];
    int saved_voted;

    fp = fopen(VOTER_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%6[^,],%99[^,],%99[^,],%99[^,],%d", saved_id, saved_name, saved_province, saved_sex, &saved_voted) == 5) {
            if (strcmp(saved_name, name) == 0 && strcmp(saved_province, province) == 0 && strcmp(saved_sex, sex) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

static void generate_unique_voter_id(char id[7]) {
    do {
        generate_string_id(id, 6);
    } while (voter_id_exists(id));
}

int register_voter(void) {
    FILE *fp;
    char id[7];
    char name[MAX_TEXT];
    char province[MAX_TEXT];
    char sex[MAX_TEXT];

    printf("Enter your Name: ");
    scanf("%99s", name);

    printf("Enter Province you belong: ");
    scanf("%99s", province);

    printf("Enter your Gender/Sex: ");
    scanf("%99s", sex);

    if (voter_profile_exists(name, province, sex)) {
        printf("Voter already exists with same Name, Province and Sex.\n");
        return 0;
    }

    generate_unique_voter_id(id);

    fp = fopen(VOTER_FILE, "a");
    if (fp == NULL) {
        perror("Unable to open voter file");
        return 0;
    }

    fprintf(fp, "%s,%s,%s,%s,%d\n", id, name, province, sex, 0);
    fclose(fp);

    printf("Registration successful. Your voter ID is: %s\n", id);
    return 1;
}

int login_voter(Voter *out_voter) {
    FILE *fp;
    char line[512];
    char input_id[7];
    char input_province[MAX_TEXT];
    Voter current;

    printf("Enter your voter ID: ");
    scanf("%6s", input_id);

    printf("Enter your Province: ");
    scanf("%99s", input_province);

    fp = fopen(VOTER_FILE, "r");
    if (fp == NULL) {
        perror("Unable to open voter file");
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%6[^,],%99[^,],%99[^,],%99[^,],%d", current.id, current.name, current.province, current.sex, &current.has_voted) == 5) {
            if (strcmp(current.id, input_id) == 0 && strcmp(current.province, input_province) == 0) {
                fclose(fp);
                *out_voter = current;
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int mark_voter_as_voted(const char *voter_id) {
    FILE *fp;
    FILE *temp;
    char line[512];
    char id[7];
    char name[MAX_TEXT];
    char province[MAX_TEXT];
    char sex[MAX_TEXT];
    int has_voted;
    int updated = 0;

    fp = fopen(VOTER_FILE, "r");
    if (fp == NULL) {
        perror("Unable to open voter file");
        return 0;
    }

    temp = fopen("voter_list.tmp", "w");
    if (temp == NULL) {
        fclose(fp);
        perror("Unable to create temp file");
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%6[^,],%99[^,],%99[^,],%99[^,],%d", id, name, province, sex, &has_voted) == 5) {
            if (strcmp(id, voter_id) == 0) {
                has_voted = 1;
                updated = 1;
            }
            fprintf(temp, "%s,%s,%s,%s,%d\n", id, name, province, sex, has_voted);
        }
    }

    fclose(fp);
    fclose(temp);

    if (remove(VOTER_FILE) != 0 || rename("voter_list.tmp", VOTER_FILE) != 0) {
        perror("Unable to update voter file");
        return 0;
    }

    return updated;
}

int append_ballot(const char *voter_id, const char *province, const char *candidate_name, const char *party_name) {
    FILE *fp;

    fp = fopen(BALLOT_FILE, "a");
    if (fp == NULL) {
        perror("Unable to open votes file");
        return 0;
    }

    fprintf(fp, "%s,%s,%s,%s\n", voter_id, province, candidate_name, party_name);
    fclose(fp);
    return 1;
}