#include <iostream>
using namespace std;
int usedVar1 = 5;
int usedFunction(int x) {
return x * 2;
}
int main() {
int a = 10;
cout << usedVar1 << endl;
usedFunction(a);
return 0;
}
