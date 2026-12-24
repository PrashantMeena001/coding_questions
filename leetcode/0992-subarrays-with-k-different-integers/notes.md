## Problem Overview

Given an integer array `nums` and an integer `k`, the task is to count the number of contiguous subarrays that contain **exact**ly `k` distinct integers.

## Intuition

A standard two-pointer sliding window works best when the validity condition is monotonic—meaning that if a window `[l, r]` is valid, any sub-window inside it is also valid. However, having *exactly* `k` distinct integers is not monotonic: shrinking a valid window from the left might drop the distinct count below `k`, while expanding it to the right might push it above `k`. For a fixed right endpoint `r`, there can be a whole range of left endpoints that produce `k` distinct integers, making a single-pass window boundary difficult to maintain directly.

To restore monotonicity, we can reframe the problem using a classic counting trick (the same pattern used in problems like *Binary Subarrays With Sum*):

$$\text{exactly}(k) = \text{atMost}(k) - \text{atMost}(k - 1)$$

The "at most `k` distinct integers" property *is* monotonic: if `[l, r]` has at most `k` distinct integers, then every subarray `[l', r]` with `l <= l' <= r` also has at most `k` distinct integers. This allows us to count all valid subarrays for a given upper bound `k` in a single linear pass, and then subtract the count for `k - 1` to isolate those with exactly `k` distinct integers.

## Approach

### 1. Reduction to "At Most K"
The main function `subarraysWithKDistinct` delegates the work to a helper function `helper(nums, k)` that computes the number of subarrays with **at most** `k` distinct integers. By returning `helper(nums, k) - helper(nums, k - 1)`, we cancel out all subarrays with $0, 1, \dots, k - 1$ distinct integers, leaving only those with `k`.

### 2. Sliding Window with a Frequency Map
To implement `helper(nums, k)`, we maintain a sliding window `[l, r]` and an `unordered_map<int, int>` (`mp`) that maps each integer currently in the window to its frequency. Because we only care about the number of *distinct* elements, `mp.size()` directly gives us the distinct count in the current window.

### 3. Counting Valid Subarrays Ending at `r`
As `r` advances through the array, we include `nums[r]` in the window. If `mp.size()` exceeds `k`, we shrink the window from the left by advancing `l` until `mp.size() <= k`. Once the window `[l, r]` is valid, every subarray ending at `r` and starting at any index from `l` to `r` is also valid. There are exactly `r - l + 1` such subarrays, so we add `r - l + 1` to our running total.

## Algorithm Walkthrough

1. **In `subarraysWithKDistinct(nums, k)`**:
   - Call `helper(nums, k)` to get the count of subarrays with at most `k` distinct integers.
   - Call `helper(nums, k - 1)` to get the count of subarrays with at most `k - 1` distinct integers.
   - Return the difference.

2. **In `helper(nums, k)`**:
   - Initialize `l = 0`, `r = 0`, `count = 0`, and an empty `unordered_map<int, int> mp`.
   - Loop while `r < n`:
     - Increment `mp[nums[r]]` to add the right element to the window.
     - While `mp.size() > k`:
       - Decrement `mp[nums[l]]`.
       - If `mp[nums[l]] == 0`, erase `nums[l]` from `mp` so that `mp.size()` remains accurate.
       - Increment `l` to shrink the window.
     - Add `r - l + 1` to `count`, accounting for all valid subarrays ending at `r`.
     - Increment `r` to expand the window.
   - Return `count`.

## Complexity Analysis

- **Time Complexity:** $O(n)$ on average, where $n$ is the length of `nums`. In `helper`, both `l` and `r` only move forward from `0` to `n`, so each element is inserted into and removed from `mp` at most once. Assuming $O(1)$ average time for `unordered_map` operations, each call to `helper` takes $O(n)$ time, and two calls still result in $O(n)$ overall.
- **Space Complexity:** $O(k)$ on average (or $O(n)$ in the worst case when $k = n$). The hash map `mp` stores at most `k + 1` distinct keys at any point during the sliding window traversal.

## Implementation Details

- **Erasing Zero-Frequency Keys:** Removing `nums[l]` from `mp` when its count reaches `0` (`if (mp[nums[l]] == 0) mp.erase(nums[l]);`) is essential. Without this, `mp.size()` would count elements that are no longer in the window.
- **Handling `k = 1`:** When `k = 1`, `subarraysWithKDistinct` calls `helper(nums, 0)`. In `helper(nums, 0)`, as soon as `nums[r]` is added, `mp.size()` becomes `1 > 0`, which triggers the `while` loop to increment `l` to `r + 1`. Consequently, `r - l + 1` evaluates to `0` at every step, and `helper(nums, 0)` cleanly returns `0` without needing a special base case.
- **Integer Overflow:** With $n \le 2 \times 10^4$, the maximum possible number of subarrays is $\frac{n(n + 1)}{2} \approx 2 \times 10^8$, which fits comfortably within a standard 32-bit signed `int`.
