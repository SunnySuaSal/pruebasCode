#include<iostream>
#include<vector>
#include<algorithm>
#include<map>
using namespace std;

int main(){
  vector<int> a = {1,2,1,3,2,1};
  map<int, int> freq;

  for(int x : a){
    freq[x]++;
  }

  for(auto [x, f] : freq){
    cout << x << " aparece " << f << " veces\n";
  }

  return 0;
}
