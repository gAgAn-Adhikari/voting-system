# Voting System (C)

A terminal-based educational simulation for candidate management, voter registration, voting, and result summaries. It separates the Election Commission and voter menus and limits each registered voter to one recorded vote in the local data file.

## Features

- Add and list candidates by province/state.
- Register voters and generate voter IDs.
- Log in with voter ID and province, then vote for a candidate in that province.
- Record ballots and display vote totals.

## Build and run

The `main.c` file includes the implementation files, so compile it once with a C compiler:

```sh
gcc -std=c11 -Wall -Wextra main.c -o voting_system
./voting_system
```

On Windows, run `voting_system.exe` after compiling.

## Data and limitations

The program stores candidate, voter, and ballot records in plain-text files in the current working directory. The Election Commission ID is hard-coded for this demo. This is not secure election software: do not use it for real elections or real personal voter data.