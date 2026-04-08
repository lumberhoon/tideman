#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pairs_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pairs_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(name, candidates[i]) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            preferences[ranks[i]][ranks[j]] += 1;
        }
    }

}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            if (preferences[i][j] > preferences[j][i])
            {
                pairs[pairs_count].winner = i;
                pairs[pairs_count].loser = j;
                pairs_count++;
            }
            else if (preferences[j][i] > preferences[i][j])
            {
                pairs[pairs_count].winner = j;
                pairs[pairs_count].loser = i;
                pairs_count++;
            }
        }
    }
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    for (int i = 0; i < pairs_count - 1; i++)
    {
        int max_index = i;

        for (int j = i + 1; j < pairs_count; j++)
        {
            int strengthA = preferences[pairs[j].winner][pairs[j].loser] - preferences[pairs[j].loser][pairs[j].winner];
            int strengthB = preferences[pairs[max_index].winner][pairs[max_index].loser] - preferences[pairs[max_index].loser][pairs[max_index].winner];

            if (strengthA > strengthB)
            {
                max_index = j;
            }
        }

        pair temp = pairs[i];
        pairs[i] = pairs[max_index];
        pairs[max_index] = temp;
    }

}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    for (int i = 0; i < pairs_count; i++)
    {
        int winner = pairs[i].winner;
        int loser = pairs[i].loser;

        // Assume no cycle unless proven
        bool cycle_found = false;

        // Create visited array
        bool visited[candidate_count];
        for (int k = 0; k < candidate_count; k++)
        {
            visited[k] = false;
        }

        // STACK for DFS (no recursion)
        int stack[candidate_count];
        int top = 0;

        // Start exploring from the loser
        stack[top++] = loser;
        visited[loser] = true;

        // DFS search for a path back to winner
        while (top > 0)
        {
            // Pop from stack
            int current = stack[--top];

            // If we reach the winner → a cycle would form
            if (current == winner)
            {
                cycle_found = true;
                break;
            }

            // Look at all outgoing edges from current
            for (int next = 0; next < candidate_count; next++)
            {
                if (locked[current][next] && !visited[next])
                {
                    visited[next] = true;
                    stack[top++] = next;
                }
            }
        }

        // Lock only if adding winner→loser does NOT create a cycle
        if (!cycle_found)
        {
            locked[winner][loser] = true;
        }
    }
}

// Print the winner of the election
void print_winner(void)
{
    // For each candidate
    for (int i = 0; i < candidate_count; i++)
    {
        bool has_incoming_edge = false;

        // Check all other candidates j
        for (int j = 0; j < candidate_count; j++)
        {
            if (locked[j][i] == true)
            {
                has_incoming_edge = true;
                break;
            }
        }

        // If no one beats i, then i is the winner
        if (!has_incoming_edge)
        {
            printf("%s\n", candidates[i]);
            return;
        }
    }
}
