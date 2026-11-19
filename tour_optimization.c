#include <stdio.h>

#define MAX 20

int main(void)
{
    int n, i, j;
    int cost[MAX][MAX];
    int visited[MAX] = {0};
    int tour[MAX + 1];
    int current, next;
    int minCost, totalCost = 0;

    printf("Enter number of cities: ");
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX)
    {
        printf("Invalid number of cities! Enter a value from 2 to %d.\\n", MAX);
        return 1;
    }

    printf("Enter the cost matrix:\\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (scanf("%d", &cost[i][j]) != 1 || cost[i][j] < 0)
            {
                printf("Invalid cost matrix. Costs must be non-negative integers.\\n");
                return 1;
            }
        }
    }

    /* Start from city 1 (index 0). */
    current = 0;
    visited[current] = 1;
    tour[0] = current;

    /* Repeatedly visit the nearest unvisited city. */
    for (i = 1; i < n; i++)
    {
        minCost = 2147483647;
        next = -1;

        for (j = 0; j < n; j++)
        {
            if (!visited[j] && cost[current][j] < minCost)
            {
                minCost = cost[current][j];
                next = j;
            }
        }

        if (next == -1)
        {
            printf("No valid tour found.\\n");
            return 1;
        }

        visited[next] = 1;
        tour[i] = next;
        totalCost += minCost;
        current = next;
    }

    /* Return to the starting city. */
    totalCost += cost[current][0];
    tour[n] = 0;

    printf("\\nTour using Nearest Neighbour:\\n");
    for (i = 0; i <= n; i++)
    {
        printf("%d", tour[i] + 1);
        if (i < n)
            printf(" -> ");
    }

    printf("\\nTotal tour cost = %d\\n", totalCost);
    printf("\\nNote: Nearest Neighbour is a heuristic; it does not always guarantee\\n");
    printf("the globally minimum-cost tour.\\n");

    return 0;
}
