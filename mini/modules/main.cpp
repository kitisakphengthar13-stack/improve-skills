#include <iostream>
#include <string>

import mo;

using namespace std;

int my_calculate(int i, int j) {
    int result = i + j;

    return result;
}

void for_loop(int round, int i, int j) {
    int cal = my_calculate(i, j);

    for (int loop = 0; loop < round; loop++, cal++) {
        cout << cal << "\n";
    }
}

void while_loop(int i, string j) {
    int loop = 0;

    while (loop < i) {
        cout << j << "\n";
        loop++;
    }
}

int main() {
    Foo foo;
    cout << foo.get_result() << "\n";
    foo.add(10, 20);
    cout << foo.get_result() << "\n";
    cout << Foo::re_class;

    for_loop(10, 20, 30);
    while_loop(5, "Hello");
    cout << Foo::re_class;
}