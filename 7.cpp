#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

int main(){
    srand(time(0));

    int N, T;
    cout << "Введите кол-во элементов N: ";
    cin >> N;
    cout << "Введите число T: ";
    cin >> T;

    vector<int> v;
    for (int i=0; i<N; i++){
        int x =rand()%101-50;
        v.push_back(x);
    }
    cout << "Исходный вектор: ";
    for (int x: v) {
        cout << x << " ";
    }
    cout << endl;
    vector <int> filtered;
    for (int x:v){
        if (abs(x)>=T){
            filtered.push_back(x);
        }
    }
    v=filtered;

    cout << "После удаления (|x|<T):";
    for (int x:v){
        cout << x << " ";
    }
    cout << endl;

    int even_count=0;
    int odd_count=0;
    for (int x:v){
        if (x%2==0){
            even_count++;
        }
        else{
            odd_count++;
        }
    }
    cout <<"Четных: "<< even_count <<",нечетных: "<< odd_count << endl;
    int n=v.size();
    for (int i=0; i<n/2; i++){
        int temp=v[i];
        v[i]=v[n-1-i];
        v[n-1-i]=temp;
    }
    cout<<"Перевернутый вектор: ";
    for (int x:v) {
        cout << x << " ";
    }
    cout<<endl;
    return 0;
}
