## Problem Overview

The problem asks for the minimum number of food buckets required to feed all hamsters in a given string. A hamster at index $i$ is fed if a bucket is placed at index $i-1$ or $i+1$. Buckets can only be placed in empty slots (`'.'`). If it is impossible to feed all hamsters, we must return $-1$.

The core challenge lies in the fact that a single bucket can potentially serve two hamsters (one to its left and one to its right), and we need to make optimal placement decisions to minimize the total count.

## Intuition

This problem exhibits an optimal substructure and overlapping subproblems, making it a candidate for Dynamic Programming. As we traverse the string from left to right, the decision we make at index $i$ depends on the status of the hamster at $i-1$ and influences the requirements for the hamster at $i+1$.

Specifically, when we encounter a hamster, we need to know:
1. Has it already been fed by a bucket placed at $i-1$?
2. If not, does it require a bucket to be placed at $i+1$?

When we encounter an empty space, we must decide whether to place a bucket there. Placing a bucket at $i$ is beneficial if:
- The hamster at $i-1$ was waiting for food.
- The hamster at $i+1$ can be fed by this bucket in the future.

By defining a state that captures the "feeding status" of the current position relative to its neighbors, we can systematically explore all valid configurations and find the minimum.

## Approach

The solution uses a top-down Dynamic Programming approach (memoization). We process the string index by index, maintaining a state that tracks the requirements imposed by the previous index.

### State Definition
We define `solve(i, state)` as the minimum buckets needed from index $i$ to $n-1$, given the current `state`. The `state` represents the relationship between index $i$ and $i-1$:

- **State 0 (Neutral):** No bucket was placed at $i-1$, and the hamster at $i-1$ (if any) is already satisfied. Index $i$ is "free."
- **State 1 (Bucket Provided):** A bucket was placed at $i-1$. This bucket can feed a hamster at index $i$.
- **State 2 (Requirement Pending):** There is a hamster at $i-1$ that was not fed by a bucket at $i-2$. This hamster *must* be fed by a bucket at index $i$.

### Transitions

1.  **If `s[i] == 'H'` (Hamster):**
    - If `state == 2`, the previous hamster needed a bucket at $i$. Since $i$ is a hamster, we cannot place a bucket here. This path is invalid (`INF`).
    - If `state == 1`, this hamster is already fed by the bucket at $i-1$. We move to $i+1$ with `state 0`.
    - If `state == 0`, this hamster is not yet fed. It *must* be fed by a bucket at $i+1$. We move to $i+1$ with `state 2`.

2.  **If `s[i] == '.'` (Empty Space):**
    - **Option 1: Place a bucket.** This costs 1. This bucket satisfies a pending requirement from $i-1$ (if `state == 2`) and provides food for a potential hamster at $i+1$. We move to $i+1$ with `state 1`.
    - **Option 2: Leave empty.** This is only possible if `state != 2` (no hamster at $i-1$ is starving). We move to $i+1$ with `state 0`.

## Algorithm Walkthrough

The function `solve(i, state)` explores the decision tree:

1.  **Base Case:** If $i == n$, we have reached the end. If `state == 2`, a hamster at $n-1$ is left unfed, so return `INF`. Otherwise, return $0$.
2.  **Memoization:** If `memo[i][state]` is already calculated, return it.
3.  **Hamster Logic:**
    - If `state == 2` and `s[i] == 'H'`, return `INF`.
    - If `s[i] == 'H'`, the next state depends on whether the current hamster is fed: `nextState = (state == 1) ? 0 : 2`.
4.  **Empty Space Logic:**
    - Calculate `ans` by taking the minimum of:
        - `1 + solve(i + 1, 1)` (Placing a bucket).
        - `solve(i + 1, 0)` (Leaving empty, only if `state != 2`).

The final answer is `solve(0, 0)`. If the result is $\ge 10^9$, it means no valid configuration exists, and we return $-1$.

## Complexity Analysis

-   **Time Complexity:** $O(N \times S)$, where $N$ is the length of the string and $S$ is the number of states (3). Since each state for each index is computed only once, the complexity is linear, $O(N)$.
-   **Space Complexity:** $O(N \times S)$ for the memoization table. The recursion depth is also $O(N)$, leading to an overall space complexity of $O(N)$.

## Implementation Details

-   **Sentinel Value:** `1e9` (INF) is used to represent impossible configurations. This allows the `min()` function to naturally discard invalid paths.
-   **State 2 Constraint:** The logic `if (state == 2) return INF;` when `s[i] == 'H'` is crucial. It enforces the rule that buckets can only be placed on `'.'` cells.
-   **Greedy vs DP:** While this problem can be solved greedily by always trying to place a bucket at $i+1$ for a hamster at $i$, the DP approach is more robust and clearly defines the local dependencies between cells.
-   **Memory Management:** `memo.assign(n, vector<int>(3, -1))` initializes the table with -1 to indicate uncomputed states. Given $N=10^5$, the $10^5 \times 3$ table fits comfortably within standard memory limits.
