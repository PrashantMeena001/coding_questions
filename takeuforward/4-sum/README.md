# 4 Sum

| Field | Value |
| --- | --- |
| **Platform** | [Takeuforward](https://takeuforward.org/practice/dsa/4-sum?source=planly&plan=final-plan-to-get-serious-in-life&task=42399410&subject=array&sidebar=0) |
| **Saved** | 2026-12-13 |

## Problem Statement

# 4 Sum

Given an integer array **nums** and an integer **target**. Return all quadruplets [nums[a], nums[b], nums[c], nums[d]] such that:

- a, b, c, d are all distinct valid indices of nums.

- nums[a] + nums[b] + nums[c] + nums[d] == target.

Notice that the solution set must not contain duplicate quadruplets. One element can be a part of multiple quadruplets. The output and the quadruplets can be returned in any order.

### Example 1:

**Input**: nums = [1, -2, 3, 5, 7, 9], target = 7

**Output**: [[-2, 1, 3, 5]]

**Explanation**:

nums[1] + nums[0] + nums[2] + nums[3] = 7

### Example 2:

**Input**: nums = [7, -7, 1, 2, 14, 3], target = 9

**Output**: []

**Explanation**:

No quadruplets are present which add upto 9

### Now Your Turn!

Pick the correct output for the given input

Input: nums = [1, 1, 3, 4, -3], target = 5

(Give answer with the output and quadruplets sorted in ascending order)

[-3, 1, 3, 4][[-3, 1, 4, 3], [-3, 1, 3, 4]][[-3, 4, 3, 1]][[-3, 1, 3, 4]]

Still unsure what the problem is asking ?

Let’s go through a few more examples, step by step, to make it clearer.

### Constraints:

- 1 <= nums.length <= 200
- -10^^4 <= nums[i] <= 10^^4
- -10^^4 <= target <= 10^^4

### Fun Facts

Similar Problems

[3 Sum](https://takeuforward.org/practice/dsa/3-sum)[3Sum Smaller](https://takeuforward.org/practice/dsa/3sum-smaller)[Two Sum](https://takeuforward.org/practice/dsa/two-sum)[Two Sum Less Than K](https://takeuforward.org/practice/dsa/two-sum-less-than-k)[Number of Divisible Triplet Sums](https://takeuforward.org/practice/dsa/number-of-divisible-triplet-sums)

## Notes

i liked the case in which i had to return the ans for [0,0,0,0] . 
this was the simple extension of 3 sum
