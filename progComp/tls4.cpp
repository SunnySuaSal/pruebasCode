#include<iostream>
#include <set>
#include <algorithm>
using namespace std;

int main(){
  //Los mantiene ordenados y no se pueden repetir
  set<int> s;
  s.insert(10);
  s.insert(20);
  s.insert(10);

  if(s.count(10)){
    cout << "10 existe en el set\n";
  }
  auto it = s.find(10); //devuelve el iterador

  return 0;
}
