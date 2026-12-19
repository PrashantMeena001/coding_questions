## Problem Overview

The goal is to determine if a string `sub` can be transformed into a substring of `s` by replacing its characters based on a given set of allowed `mappings`. Each character in `sub` can be replaced at most once, and a mapping `[old, new]` allows us to change `old` into `new`. Crucially, the transformation is one-way: we can replace a character in `sub` to match a character in `s`, but we cannot replace characters in `s` to match `sub`.

## Intuition

The problem is essentially a variation of the classic string matching problem. In standard string matching, we check if `sub[j] == s[i+j]` for all $j$ in the range $[0, m-1]$. Here, the condition for a "match" is relaxed: a character `sub[j]` matches `s[i+j]` if:
1. `sub[j]` is already equal to `s[i+j]`.
2. There exists a mapping such that `sub[j]` can be transformed into `s[i+j]`.

Given the constraints ($|s|, |sub| \le 5000$), a brute-force approach that checks every possible starting position in `s` becomes feasible if the character comparison is efficient. Since we only care about whether a specific pair `(old, new)` exists in the mappings, we can pre-process the mappings into a data structure that allows for $O(1)$ or $O(\log K)$ lookups.

## Approach

The solution follows a sliding window strategy combined with a fast lookup mechanism for character replacements.

### 1. Pre-computation of Mappings
To quickly verify if a character `sub[j]` can be replaced by `s[i+j]`, we store all valid pairs in a search-optimized data structure. While a hash map of vectors or a 2D boolean matrix could work, the implementation uses a `std::set<pair<char, char>>`. This allows us to check the existence of a specific transformation in $O(\log K)$ time, where $K$ is the number of mappings.

### 2. Sliding Window Comparison
We iterate through every possible starting index $i$ in string `s` where a substring of length $m$ (the length of `sub`) could begin.
* For each starting position $i$, we extract or conceptually view the substring of `s` of length $m$.
* We then perform a character-by-character comparison between `sub[j]` and `s[i+j]`.

### 3. Matching Logic
For each character pair at index $j$ within the window:
* If `sub[j] == s[i+j]`, the characters match naturally.
* If they are not equal, we check if the pair `{sub[j], s[i+j]}` exists in our set of allowed mappings.
* If neither condition is met, the current starting position $i$ is invalid, and we break early to check the next position.
* If we successfully iterate through all $m$ characters, we have found a valid match and return `true`.

## Algorithm Walkthrough

1. **Initialization**:
   - Store the lengths $n = |s|$ and $m = |sub|$.
   - Populate a `set<pair<char, char>> st` with all pairs from `mappings`.

2. **Outer Loop (Window Start)**:
   - Iterate $i$ from $0$ to $n - m$.
   - For each $i$, assume the substring starting here is a candidate.

3. **Inner Loop (Character Verification)**:
   - Iterate $j$ from $0$ to $m - 1$.
   - Let $c_{sub} = sub[j]$ and $c_s = s[i+j]$.
   - Check: `if (c_{sub} != c_s && st.find({c_{sub}, c_s}) == st.end())`.
   - If this condition is true, the characters do not match and cannot be replaced; `break` the inner loop.
   - If the inner loop completes fully ($j$ reaches $m$), return `true`.

4. **Termination**:
   - If the outer loop finishes without returning `true`, return `false`.

## Complexity Analysis

- **Time Complexity**: $O(K \log K + (n - m) \cdot m \cdot \log K)$
    - $O(K \log K)$ to insert $K$ mappings into the set.
    - There are $O(n)$ possible starting positions in `s`.
    - For each position, we perform up to $m$ comparisons.
    - Each comparison involves a set lookup taking $O(\log K)$.
    - Given $n, m \le 5000$, the total operations are roughly $2.5 \times 10^7$ in the worst case, which fits within the time limit for C++.

- **Space Complexity**: $O(K + m)$
    - $O(K)$ to store the mappings in the set.
    - $O(m)$ for the temporary substring extraction (though this could be optimized to $O(1)$ by indexing `s` directly).

## Implementation Details

- **Early Exit**: The inner loop breaks immediately upon the first mismatch, which significantly improves performance in practice.
- **Substring Handling**: The code uses `s.substr(i, min(m, n-i))`. While this creates a new string, it ensures we don't access out-of-bounds memory. A more memory-efficient way would be to compare `s[i+j]` directly.
- **Character Set**: Since the characters are limited to English letters and digits (62 possible characters), the number of unique mappings is relatively small, making the `std::set` lookup very fast.
- **Mapping Direction**: The logic correctly enforces that only characters in `sub` can be replaced to match `s`, not vice versa. This is handled by checking `st.find({sub[j], temp[j]})`.
