/* DP is an optimization technique that solves problems with:
--> overlapping subproblems
--> optimal substructure
by storing intermediate results to avoid redundant computations.*/
/*
Types of DP:-
1. Memoization(Top-Down):- In this we apply dp using recusrion.(Recursion + Storage)
2. Tabulation(Bottom-Up):- In this we apply dp using iteration. (Loops + Storage)
*/
// Dynamic Programming(DP) is also known as optimized recursion.

#include <iostream>
#include <vector>

using namespace std;

// Fibonacci Recursion Code
int fib(int n)
{ // TC : O(2^n)
  if (n <= 1)
    return n;

  return fib(n - 1) + fib(n - 2);
}

// Fibonacci DP Code - Memoization(Recursion + Storage)
int fibDP(int n, vector<int> &f)
{ // TC : O(n)
  if (n <= 1)
    return n;

  if (f[n] != -1)
  {
    return f[n];
  }

  return f[n] = fibDP(n - 1, f) + fibDP(n - 2, f);
}

// Fibonacci DP Code - Tabulation(Loops + Storage)
int fibTabDP(int n)
{ // TC : O(n)
  vector<int> dp(n + 1);
  dp[0] = 0;
  dp[1] = 1;

  for (int i = 2; i <= n; i++)
  {
    dp[i] = dp[i - 1] + dp[i - 2];
  }

  return dp[n];
}

int main()
{
  int n = 6;
  vector<int> f(n + 1, -1); // Additional data structure for storing repeated values in recursion
  // cout << fib(n) << endl; // Recursion
  // cout << fibDP(n, f) << endl; // Memoization DP
  cout << fibTabDP(n) << endl; // Tabulation DP

  return 0;
}