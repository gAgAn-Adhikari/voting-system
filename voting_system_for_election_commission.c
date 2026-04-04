#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "election_commision.h"

#define CANDIDATE_FILE "candidates.txt"
#define BALLOT_FILE "votes.txt"

typedef struct {
    char province[MAX_TEXT];
    char name[MAX_TEXT];
    char party[MAX_TEXT];
    int vote_count;
} CandidateResult;

static int candidate_exists(const char *province, const char *candidate_name) {
    FILE *fp;
    char line[512];
    Candidate current;

    fp = fopen(CANDIDATE_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%99[^,],%99[^,],%99[^\n]", current.province, current.name, current.party) == 3) {
            if (strcmp(current.province, province) == 0 && strcmp(current.name, candidate_name) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int add_candidate(void) {
    FILE *fp;
    char province[MAX_TEXT];
    char candidate_name[MAX_TEXT];
    char party_name[MAX_TEXT];

    printf("Enter Province/State: ");
    scanf("%99s", province);

    printf("Enter Candidate Name: ");
    scanf("%99s", candidate_name);

    printf("Enter Party Name: ");
    scanf("%99s", party_name);

    if (candidate_exists(province, candidate_name)) {
        printf("Candidate already exists in this province.\n");
        return 0;
    }

    fp = fopen(CANDIDATE_FILE, "a");
    if (fp == NULL) {
        perror("Unable to open candidate file");
        return 0;
    }

    fprintf(fp, "%s,%s,%s\n", province, candidate_name, party_name);
    fclose(fp);

    printf("Candidate added successfully.\n");
    return 1;
}

int list_candidates_for_province(const char *province, Candidate *candidates, int max_candidates) {
    FILE *fp;
    char line[512];
    Candidate current;
    int count = 0;

    fp = fopen(CANDIDATE_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%99[^,],%99[^,],%99[^\n]", current.province, current.name, current.party) == 3) {
            if (strcmp(current.province, province) == 0) {
                if (count < max_candidates) {
                    candidates[count] = current;
                    count++;
                }
            }
        }
    }

    fclose(fp);
    return count;
}

void print_all_candidates(void) {
    FILE *fp;
    char line[512];
    Candidate current;
    int index = 1;

    fp = fopen(CANDIDATE_FILE, "r");
    if (fp == NULL) {
        printf("No candidates found yet.\n");
        return;
    }

    printf("\nAll Candidates:\n");
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%99[^,],%99[^,],%99[^\n]", current.province, current.name, current.party) == 3) {
            printf("%d. %s - %s (%s)\n", index, current.province, current.name, current.party);
            index++;
        }
    }

    if (index == 1) {
        printf("No candidate records found.\n");
    }

    fclose(fp);
}

void print_results(void) {
    FILE *fp_candidates;
    FILE *fp_votes;
    char line[512];
    CandidateResult results[500];
    int result_count = 0;
    int i;
    char voter_id[7];
    char province[MAX_TEXT];
    char candidate_name[MAX_TEXT];
    char party_name[MAX_TEXT];

    fp_candidates = fopen(CANDIDATE_FILE, "r");
    if (fp_candidates == NULL) {
        printf("No candidates found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp_candidates)) {
        if (sscanf(line, "%99[^,],%99[^,],%99[^\n]", province, candidate_name, party_name) == 3) {
            if (result_count < 500) {
                strcpy(results[result_count].province, province);
                strcpy(results[result_count].name, candidate_name);
                strcpy(results[result_count].party, party_name);
                results[result_count].vote_count = 0;
                result_count++;
            }
        }
    }
    fclose(fp_candidates);

    fp_votes = fopen(BALLOT_FILE, "r");
    if (fp_votes != NULL) {
        while (fgets(line, sizeof(line), fp_votes)) {
            if (sscanf(line, "%6[^,],%99[^,],%99[^,],%99[^\n]", voter_id, province, candidate_name, party_name) == 4) {
                for (i = 0; i < result_count; i++) {
                    if (strcmp(results[i].province, province) == 0 && strcmp(results[i].name, candidate_name) == 0 && strcmp(results[i].party, party_name) == 0) {
                        results[i].vote_count++;
                        break;
                    }
                }
            }
        }
        fclose(fp_votes);
    }

    printf("\nElection Results:\n");
    for (i = 0; i < result_count; i++) {
        printf("%s - %s (%s): %d vote(s)\n", results[i].province, results[i].name, results[i].party, results[i].vote_count);
    }
}