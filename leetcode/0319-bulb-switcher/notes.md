# Bulb Switcher

## Problem Overview
The problem describes a process involving $n$ bulbs, initially all turned off. We perform $n$ rounds of toggling:
- In round 1, we toggle every bulb (1st, 2nd, 3rd, ...).
- In round 2, we toggle every 2nd bulb (2nd, 4th, 6th, ...).
- In round $i$, we toggle every $i$-th bulb.

The goal is to determine how many bulbs remain in the "on" state after all $n$ rounds are completed.

## Intuition
To determine if a specific bulb $k$ is on or off at the end, we need to count how many times it was toggled. A bulb starts in the "off" state. If it is toggled an **odd** number of times, it will end up "on". If it is toggled an **even** number of times, it will end up "off".

A bulb $k$ is toggled in round $i$ if and only if $i$ is a divisor of $k$. Therefore, the total number of times bulb $k$ is toggled is equal to the number of divisors of $k$.

The core mathematical observation is that most integers have an even number of divisors because divisors typically come in pairs. For any divisor $d$ of $k$, there exists a corresponding divisor $k/d$. These two divisors are distinct unless $d = k/d$, which only happens when $k = d^2$. 

Consequently, only **perfect squares** have an odd number of divisors. Every other integer has an even number of divisors. Since only bulbs with an odd number of toggles remain "on," the problem reduces to counting how many perfect squares exist between $1$ and $n$.

## Approach
The solution follows a direct mathematical path derived from number theory:

1.  **Identify the Toggle Condition**: Bulb $k$ is "on" if it has an odd number of factors.
2.  **Identify the Property of Perfect Squares**: An integer $k$ has an odd number of factors if and only if $k$ is a perfect square.
3.  **Count Perfect Squares**: We need to find the number of integers $x$ such that $1 \le x^2 \le n$.
4.  **Simplify the Calculation**: The largest integer $x$ whose square is less than or equal to $n$ is simply $\lfloor \sqrt{n} \rfloor$. Since we are counting $1^2, 2^2, 3^2, \dots, x^2$, the total count of such numbers is exactly $x$.

By calculating the square root of $n$ and taking the floor of the result, we obtain the count of all perfect squares in the range $[1, n]$, which corresponds to the number of bulbs that remain "on".

## Algorithm Walkthrough
Given an input $n$:
1. If $n = 0$, the result is 0.
2. If $n > 0$, calculate the square root of $n$.
3. The result of $\sqrt{n}$ (truncated to an integer) represents the count of integers $i$ such that $i^2 \le n$.
4. Return this integer value.

**Example: $n = 10$**
- Perfect squares $\le 10$ are $1, 4, 9$.
- $\sqrt{10} \approx 3.162$.
- $\lfloor 3.162 \rfloor = 3$.
- Result: 3.

## Complexity Analysis
- **Time Complexity**: $O(1)$ or $O(\log n)$ depending on the implementation of the `pow` or `sqrt` function. In most modern hardware and standard libraries, calculating a square root is considered a constant time operation or is implemented via a very fast iterative method (like Newton's method).
- **Space Complexity**: $O(1)$, as we only store a single numerical result and do not use any auxiliary data structures.

## Implementation Details
- **Floating Point Precision**: The solution uses `pow(n, 0.5)`. While `sqrt(n)` is more idiomatic for square roots, both return a double. When the result is returned as an `int`, the fractional part is truncated, effectively performing the floor operation required to count the perfect squares.
- **Constraints**: The problem specifies $n$ up to $10^9$. A standard 32-bit integer is sufficient to hold $n$, and its square root will easily fit within an integer type.
- **Pattern Recognition**: As noted in the implementation comments, this problem can be approached by observing the output for small values of $n$ (e.g., for $n=3$, output is 1; for $n=8$, output is 2; for $n=15$, output is 3), which reveals that the answer only increments when $n$ reaches the next perfect square.
