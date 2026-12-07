#include <iostream>
using namespace std;
//Muchos problemas de CP se resuelven mas facilmente si se identifica
//rapidamente la estructura de datos a utilizar.

#include <algorithm>

void selectionSort(int arr[], int tam);
void swap(int &a, int &b);
void printarr(int arr[], int tam);

int main(){
  //digamos que queremos ordenar un arreglo
  int arr[7] = {7,6,2,3,1,4,5};

  //podriamos hacer cualquier sort,
  //por ejemplo selectionSort
  selectionSort(arr, 7);
  printarr(arr, 7);

  return 0;
}

void selectionSort(int arr[], int tam){
  for(int i = 0; i<tam-1; i++){
    int indx_min = i;
    for(int j = i+1; j<tam; j++){
      if(arr[j] < arr[indx_min]){
        indx_min = j;
      }
    }
    if(indx_min != i){
      swap(arr[i], arr[indx_min]);
    }
  }
}

void swap(int &a, int &b){
  int c;
  c = a;
  a = b;
  b = c;
}

void printarr(int arr[], int tam){
  for(int i=0; i<tam; i++){
    cout << arr[i] << " ";
  }
  cout << endl;
}
