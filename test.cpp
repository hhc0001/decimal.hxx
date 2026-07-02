#include <bits/stdc++.h>
#include "decimal.hxx"
#define int ll
#define popc __builtin_popcountll
#define ctz __builtin_ctzll
#define ldouble long double
#define DEBUG
using namespace std;
using namespace _decimal;
using ll = long long;

decimal d = decimal(1.1, 3.3e10);

signed main() {
#ifndef DEBUG
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
#endif
  cout << d.format(4) << '\n';
  return 0;
}
