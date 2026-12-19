## Problem Overview

Given two strings $s$ and $t$, we want to determine if we can modify **at most one** character in $s$ to make the modified string a subsequence of $t$. Both strings consist of lowercase English letters, with lengths up to $10^5$. 

Because the lengths reach $10^5$, an $\mathcal{O}(|s| \cdot |t|)$ dynamic programming solution will exceed the time limit. We need an $\mathcal{O}(|s| + |t|)$ linear-time approach.

---

## Intuition

To determine if modifying at most one character at index $i \in [0, |s| - 1]$ can make $s$ a subsequence of $t$, consider the structure of the matched subsequence:
- The prefix $s[0 \dots i-1]$ must match greedily as early as possible in $t$.
- The suffix $s[i+1 \dots |s|-1]$ must match greedily as late as possible in $t$.

If the earliest valid completion point of prefix $s[0 \dots i-1]$ in $t$ leaves at least one character available before the latest valid starting point of suffix $s[i+1 \dots |s|-1]$, then whatever character exists between those two boundaries in $t$ can be assigned to $s[i]$. Since we can replace $s[i]$ with *any* lowercase letter, we only need to ensure that the available index interval in $t$ is non-empty.

Thus, the problem reduces to computing prefix and suffix matching boundaries and testing whether there exists at least one index $i$ where the unused range in $t$ is non-empty (i.e., $\text{left} \le \text{right}$).

---

## Approach

### 1. Left Prefix Matching (Greedy Forward)

To match prefixes of $s$ into $t$ as early as possible:
- Let `left_starting_index[i]` represent the first index in $t$ available for matching characters after the prefix $s[0 \dots i]$.
- We match each character $s[i]$ greedily from left to right in $t$. If $s[i]$ matches $t[j]$, then the earliest next available index for subsequent characters is $j + 1$.
- If a prefix cannot be matched completely within $t$, all subsequent entries remain unreachable (set to $\infty$).

### 2. Right Suffix Matching (Greedy Backward)

To match suffixes of $s$ into $t$ as late as possible:
- Let `right_starting_index[i]` represent the last index in $t$ available for matching characters before the suffix $s[i \dots |s|-1]$.
- We match each character $s[i]$ greedily from right to left in $t$. If $s[i]$ matches $t[j]$, the latest previous available index for preceding characters is $j - 1$.
- If a suffix cannot be matched, the entries remain unreachable (set to $-\infty$).

### 3. Finding a Valid Replacement Window

For each candidate index $i \in [0, |s| - 1]$ that we might replace:
- The prefix $s[0 \dots i-1]$ requires indices in $t$ strictly before $\text{left}$, where $\text{left} = \text{left\_starting\_index}[i-1]$ (or $0$ if $i = 0$).
- The suffix $s[i+1 \dots |s|-1]$ requires indices in $t$ strictly after $\text{right}$, where $\text{right} = \text{right\_starting\_index}[i+1]$ (or $|t|-1$ if $i = |s|-1$).
- A valid replacement exists for index $i$ if and only if:
  $$\text{left} \le \text{right}$$
  This condition guarantees that there is at least one unused index in $t$ (namely any index in the range $[\text{left}, \text{right}]$) that can correspond to $s[i]$.

If this condition holds for any index $i$, we can successfully form the subsequence and return `true`. If no such index exists, we return `false`.

---

## Algorithm Walkthrough

Let $|s| = n$ and $|t| = m$.

1. **Prefix Boundary Array (`left_starting_index` of size $n$ initialized to $10^9$):**
   - Start scanning $t$ from $j = 0$.
   - For each $i$ from $0$ to $n - 1$:
     - Advance $j$ until $t[j] == s[i]$ or $j = m$.
     - If $j < m$, set `left_starting_index[i] = j + 1` and increment $j$ to check subsequent characters.
     - If $j \ge m$, break early (the remaining prefixes cannot be matched).

2. **Suffix Boundary Array (`right_starting_index` of size $n$ initialized to $-10^9$):**
   - Start scanning $t$ backwards from $j = m - 1$.
   - For each $i$ from $n - 1$ down to $0$:
     - Decrement $j$ until $t[j] == s[i]$ or $j < 0$.
     - If $j \ge 0$, set `right_starting_index[i] = j - 1` and decrement $j$ to check preceding characters.
     - If $j < 0$, break early (the remaining suffixes cannot be matched).

3. **Check Replacement Windows:**
   - Iterate $i$ from $0$ to $n - 1$:
     - $\text{left} = \begin{cases} 0 & \text{if } i = 0 \\ \text{left\_starting\_index}[i-1] & \text{otherwise} \end{cases}$
     - $\text{right} = \begin{cases} m - 1 & \text{if } i = n - 1 \\ \text{right\_starting\_index}[i+1] & \text{otherwise} \end{cases}$
     - If $\text{left} \le \text{right}$, return `true`.
   - If the loop finishes without meeting the condition, return `false`.

---

## Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n + m)$
  - Filling `left_starting_index` advances the pointer $j$ across $t$ at most once: $\mathcal{O}(n + m)$.
  - Filling `right_starting_index` moves the pointer $j$ backwards across $t$ at most once: $\mathcal{O}(n + m)$.
  - The final loop runs $n$ times with $\mathcal{O}(1)$ operations per iteration: $\mathcal{O}(n)$.
  - Overall Time Complexity: $\mathcal{O}(n + m)$, which easily runs within the time limit for $n, m \le 10^5$.

- **Space Complexity:** $\mathcal{O}(n)$
  - Storing `left_starting_index` and `right_starting_index` requires two arrays of size $n$.
  - Overall Auxiliary Space Complexity: $\mathcal{O}(n)$.

---

## Implementation Details

- **Greedy Matching Optimality:** Standard subsequence matching via two pointers is optimal for finding the earliest (or latest) possible occurrence of a subsequence, ensuring that the remaining search window $[\text{left}, \text{right}]$ is maximized.
- **Handling Boundary Cases ($i = 0$ and $i = n - 1$):** Replacing the first character ($i = 0$) means no prefix needs matching, setting $\text{left} = 0$. Similarly, replacing the last character ($i = n - 1$) means no suffix needs matching, setting $\text{right} = m - 1$.
- **Unreachable States:** Using sentinel values ($10^9$ and $-10^9$) naturally invalidates any prefix or suffix that fails to match in $t$, since $\text{left} \le \text{right}$ will fail ($10^9 \le \text{right}$ or $\text{left} \le -10^9$ evaluates to `false`).
