#include<iostream>

#include <vector>
using namespace std;

int main(){
  //definition
  vector<int> numbers = {7,6,2,3,1,4,5};
  //methods
  int tam = numbers.size();
  numbers.pop_back();
  numbers.push_back(5); //dynamic size
  //access
  int elemento = numbers[3];

  sort(numbers.begin(), numbers.end());

  //iterate
  for(int x : numbers){
    cout << x << " ";
  }
  cout << endl;

  //sortalreves
  sort(numbers.rbegin(), numbers.rend());

  //encotnrar maximo, minimo
  int max = *max_element(numeros.begin(), numeros.end()); //* porque regresa iterador

  int min = *min_element(numeros.begin(), numeros.end());

  //buscar un elemento
  int x = 6;
  auto it = find(a.begin(), a.end(), x);

  if(it != a.end()){
    cout << "Encontrado\n";
    int position = it - a.begin();
    cout << "Posicion: " << position << endl;
  } else {
    cout << "No encontrado";
  }

  return 0;
}
