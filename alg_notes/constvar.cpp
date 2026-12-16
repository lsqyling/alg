#include <cstdio>

struct Data {
    const int a{3};
    int b[2]{};
};


int main() {
    Data data;
    printf("data.a = %d\n", data.a); // a = 3;
    data.b[-1] = 2;
    printf("data.a = %d\n", data.a); // a = 2;

    return 0;
}





























