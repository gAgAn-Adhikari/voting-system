#ifndef ELECTION_COMMISION_H
#define ELECTION_COMMISION_H

#include "voter.h"

typedef struct {
	char province[MAX_TEXT];
	char name[MAX_TEXT];
	char party[MAX_TEXT];
} Candidate;

int add_candidate(void);
int list_candidates_for_province(const char *province, Candidate *candidates, int max_candidates);
void print_all_candidates(void);
void print_results(void);

#endif
