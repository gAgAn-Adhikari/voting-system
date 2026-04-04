#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "voter.h"
#include "election_commision.h"

/*
 * Include implementation units so building main.c alone still runs full program.
 */
#include "create_or_login_as_voter.c"
#include "voting_system_for_election_commission.c"

#define ELECTION_COMMISSION_ID "XYZ$123"

static void clear_input_buffer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
		/* discard */
	}
}

static int authenticate_election_commission(void) {
	char entered_id[32];

	printf("Enter Election Commission ID: ");
	if (scanf("%31s", entered_id) != 1) {
		clear_input_buffer();
		printf("Invalid input.\n");
		return 0;
	}

	if (strcmp(entered_id, ELECTION_COMMISSION_ID) != 0) {
		printf("Invalid Election Commission ID. Access denied.\n");
		return 0;
	}

	return 1;
}

static void election_commission_menu(void) {
	int choice;

	while (1) {
		printf("\n=== Election Commission Menu ===\n");
		printf("1. Add Candidate\n");
		printf("2. View All Candidates\n");
		printf("0. Back\n");
		printf("Enter choice: ");

		if (scanf("%d", &choice) != 1) {
			if (feof(stdin)) {
				return;
			}
			clear_input_buffer();
			printf("Invalid input.\n");
			continue;
		}

		if (choice == 1) {
			if (authenticate_election_commission()) {
				add_candidate();
			}
		} else if (choice == 2) {
			print_all_candidates();
		} else if (choice == 0) {
			return;
		} else {
			printf("Invalid choice.\n");
		}
	}
}

static void vote_after_login(void) {
	Voter voter;
	Candidate candidates[200];
	int count;
	int i;
	int selected;

	if (!login_voter(&voter)) {
		printf("Invalid voter ID or province.\n");
		return;
	}

	if (voter.has_voted) {
		printf("You have already voted. Multiple votes are not allowed.\n");
		return;
	}

	count = list_candidates_for_province(voter.province, candidates, 200);
	if (count <= 0) {
		printf("No candidates found for your province: %s\n", voter.province);
		return;
	}

	printf("\nCandidates in %s:\n", voter.province);
	for (i = 0; i < count; i++) {
		printf("%d. %s (%s)\n", i + 1, candidates[i].name, candidates[i].party);
	}

	printf("Choose candidate number to vote: ");
	if (scanf("%d", &selected) != 1 || selected < 1 || selected > count) {
		clear_input_buffer();
		printf("Invalid choice. Vote cancelled.\n");
		return;
	}

	if (!append_ballot(voter.id, voter.province, candidates[selected - 1].name, candidates[selected - 1].party)) {
		printf("Unable to record vote.\n");
		return;
	}

	if (!mark_voter_as_voted(voter.id)) {
		printf("Vote was recorded but voter status update failed.\n");
		return;
	}

	printf("Vote successful for %s (%s).\n", candidates[selected - 1].name, candidates[selected - 1].party);
}

static void voter_menu(void) {
	int choice;

	while (1) {
		printf("\n=== Voter Menu ===\n");
		printf("1. Register as New Voter\n");
		printf("2. Login and Vote\n");
		printf("0. Back\n");
		printf("Enter choice: ");

		if (scanf("%d", &choice) != 1) {
			if (feof(stdin)) {
				return;
			}
			clear_input_buffer();
			printf("Invalid input.\n");
			continue;
		}

		if (choice == 1) {
			register_voter();
		} else if (choice == 2) {
			vote_after_login();
		} else if (choice == 0) {
			return;
		} else {
			printf("Invalid choice.\n");
		}
	}
}


int main(void) {
	int choice;

	srand((unsigned int)time(NULL));

	while (1) {
		printf("\n=== National Voting System ===\n");
		printf("1. Election Commission\n");
		printf("2. Voter Portal\n");
		printf("3. View Results\n");
		printf("0. Exit\n");
		printf("Enter choice: ");

		if (scanf("%d", &choice) != 1) {
			if (feof(stdin)) {
				printf("\nInput ended. Exiting program.\n");
				return 0;
			}
			clear_input_buffer();
			printf("Invalid input.\n");
			continue;
		}

		if (choice == 1) {
			election_commission_menu();
		} else if (choice == 2) {
			voter_menu();
		} else if (choice == 3) {
			print_results();
		} else if (choice == 0) {
			printf("Exiting program.\n");
			return 0;
		} else {
			printf("Invalid choice.\n");
		}
	}

	return 0;
}