#include<iostream>

#include<algorithm>
using namespace std;

int main(){
  //declaration
  pair<int, int> p;
  //initialization
  p.first = 10;
  p.second = 20;

  pair<int, int> p2 = {10, 20};

  vector<pair<int, int>>a;
  a.push_back({3, 100});
  a.push_back({1, 200});
  a.push_back({2, 500});

  //notese que ordena first y luego second
  sort(a.begin(), a.end());

  for(auto [x, y] : a){
    cout << x << ' ' << y << endl;
  }
  return 0;
}
