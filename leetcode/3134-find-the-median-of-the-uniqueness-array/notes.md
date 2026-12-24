## Problem Overview

The problem asks for the median of the **uniqueness array** of an array `nums` of length $N$. The uniqueness array is formed by calculating the number of distinct elements in every subarray $nums[i..j]$ ($0 \le i \le j < N$) and sorting these values in non-decreasing order. 

For an array of length $N$, there are $T = \frac{N(N + 1)}{2}$ total subarrays, meaning the uniqueness array has length $T$. The median is defined as the element at 1-based index $\lfloor \frac{T + 1}{2} \rfloor$ in the sorted uniqueness array. Given $N \le 10^5$, explicitly constructing the uniqueness array is impossible as $T \approx 5 \cdot 10^9$. We must find the median efficiently without generating all subarrays.

## Intuition

Instead of generating all subarray uniqueness values, we can reframe the problem by asking a decision query: 

> *"How many subarrays have at most $K$ distinct elements?"*

Let $C(K)$ be the number of subarrays with $\le K$ distinct elements. As $K$ increases, the set of valid subarrays expands monotonically. Therefore, $C(K)$ is a non-decreasing function of $K$:
$$C(1) \le C(2) \le C(3) \le \dots \le C(N)$$

Since the uniqueness values range from $1$ to $N$ and the counting function $C(K)$ is monotonic, we can **binary search** over the target uniqueness value $K \in [1, N]$. 

The median is the smallest integer $K$ such that the total number of subarrays with at most $K$ distinct elements is at least the target median position:
$$\text{target\_rank} = \left\lfloor \frac{T + 1}{2} \right\rfloor$$

To check a specific value of $K$, we need an efficient way to calculate $C(K)$. Since expanding a subarray can only increase or maintain its distinct count, we can count all valid subarrays for a fixed $K$ in $O(N)$ time using a standard two-pointer / sliding window approach.

## Approach

The solution combines binary search on the answer space with a sliding window counting algorithm.

### 1. Target Rank Determination
First, calculate the total number of subarrays $T = \frac{N(N + 1)}{2}$ using 64-bit integers to prevent overflow. The target median index is computed as:
$$\text{mid\_rank} = \left\lfloor \frac{T + 1}{2} \right\rfloor$$

### 2. Monotonic Counting via Sliding Window (`count`)
To compute $C(K)$ for a given value $K$:
- Maintain a sliding window $[L, R]$ along with a frequency map `mp` to track element counts within the current window.
- As the right pointer $R$ advances from $0$ to $N - 1$, insert $nums[R]$ into the map.
- If the number of distinct elements (`mp.size()`) exceeds $K$, increment the left pointer $L$ and update frequencies until `mp.size() <= K`.
- Once the window $[L, R]$ is valid, all subarrays ending at index $R$ and starting at any index from $L$ to $R$ are also valid (having $\le K$ distinct elements). Thus, add $(R - L + 1)$ to the total count.

### 3. Binary Search for the Minimal $K$ (`binary`)
Search for the smallest $K \in [1, N]$ such that $C(K) \ge \text{mid\_rank}$:
- Calculate $K = L + \lfloor \frac{R - L}{2} \rfloor$.
- If $C(K) < \text{mid\_rank}$, $K$ is too small; search in the right half $[K + 1, R]$.
- If $C(K) \ge \text{mid\_rank}$, $K$ is a valid candidate; record $K$ and search for a smaller valid value in the left half $[L, K - 1]$.

## Algorithm Walkthrough

Let us trace the process on Example 3: `nums = [4, 3, 5, 4]` ($N = 4$).

1. **Total Subarrays and Target Rank:**
   $$T = \frac{4 \times 5}{2} = 10, \quad \text{mid\_rank} = \left\lfloor \frac{10 + 1}{2} \right\rfloor = 5$$

2. **Binary Search Range:** $L = 1, R = 4$.

3. **Iteration 1:**
   - Mid $K = 2$.
   - Compute $C(2)$ using sliding window:
     - $R=0\,(4)$: Window $[4]$, distinct = 1 $\le 2$. Valid subarrays ending at $0$: $1$. Total = $1$.
     - $R=1\,(3)$: Window $[4, 3]$, distinct = 2 $\le 2$. Valid subarrays ending at $1$: $2$. Total = $1 + 2 = 3$.
     - $R=2\,(5)$: Window $[4, 3, 5]$, distinct = 3 $> 2$. Shrink left pointer: remove $4$, window becomes $[3, 5]$, distinct = 2. Valid subarrays ending at $2$: $2$. Total = $3 + 2 = 5$.
     - $R=3\,(4)$: Window $[3, 5, 4]$, distinct = 3 $> 2$. Shrink left pointer: remove $3$, window becomes $[5, 4]$, distinct = 2. Valid subarrays ending at $3$: $2$. Total = $5 + 2 = 7$.
   - Result: $C(2) = 7$.
   - Since $7 \ge 5$, $K = 2$ is a feasible candidate. We record answer = $2$ and search left ($L = 1, R = 1$).

4. **Iteration 2:**
   - Mid $K = 1$.
   - Compute $C(1)$:
     - Only single-element distinct subarrays are valid. $C(1) = 4$.
   - Since $4 < 5$, $K = 1$ is insufficient. Search right ($L = 2, R = 1$).

5. **Termination:** Search space empty ($L > R$). Output answer $2$.

## Complexity Analysis

### Time Complexity
- **Sliding Window (`count`):** Each element is added once by $R$ and removed at most once by $L$. Hash table operations run in average $O(1)$ time. Thus, `count(K)` runs in $O(N)$ average time.
- **Binary Search:** The search range for $K$ is $[1, N]$, requiring $O(\log N)$ iterations.
- **Total Time Complexity:** $\mathcal{O}(N \log N)$ on average.

### Space Complexity
- **Hash Table:** The `unordered_map` stores at most $N$ distinct elements during the sliding window execution.
- **Recursion Stack:** The binary search uses recursive calls with depth $O(\log N)$.
- **Total Space Complexity:** $\mathcal{O}(N)$ auxiliary space.

## Implementation Details

- **Integer Overflow Prevention:** The total number of subarrays $T = \frac{N(N + 1)}{2}$ can reach $\approx 5 \cdot 10^9$ for $N = 10^5$, exceeding 32-bit signed integer limits (`INT_MAX` $\approx 2.14 \times 10^9$). The target rank `mid` and counts must be stored in `long long` types.
- **Correct Type Matching in Signatures:** Passing 64-bit values (`long long mid`) into functions expecting 32-bit types (`int`) causes integer truncation, leading to incorrect comparisons on large inputs. Ensuring strict type consistency across recursive helper signatures is essential.
- **Sliding Window Clean-up:** When shrinking the window, element counts in `unordered_map` reaching zero must be explicitly removed using `mp.erase()` so that `mp.size()` accurately reflects the number of distinct elements.
