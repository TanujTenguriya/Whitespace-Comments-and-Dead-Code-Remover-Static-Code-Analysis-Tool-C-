#include <iostream>
using namespace std;

int unusedVar1 = 10;
int usedVar1 = 5;

int unusedFunction() {
    int a = 10;
    return a;
}
int f2(){
    
}
int f1(){
    f2();
}
int usedFunction(int x) {
    if (x > 5) { 



    }
    if (x > 5) { }
    if (x > 5) { }
    if (x > 5) { }
    return x * 2;
}

int main() {
    int a           = 10;      // space in between
    int b = 20;      
    int c = b ; // unused
    int temp = 1;
    for(int i = 0; i < 100; i++){ while(1) {
        
    } } 
    cout << usedVar1 << endl;
    usedFunction(a);
    return 0;
}
