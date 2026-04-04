#ifndef VOTER_H
#define VOTER_H

#define MAX_TEXT 100

typedef struct {
	char id[7];
	char name[MAX_TEXT];
	char province[MAX_TEXT];
	char sex[MAX_TEXT];
	int has_voted;
} Voter;

int register_voter(void);
int login_voter(Voter *out_voter);
int mark_voter_as_voted(const char *voter_id);
int append_ballot(const char *voter_id, const char *province, const char *candidate_name, const char *party_name);

#endif
