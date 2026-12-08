#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    if (argc == 1) {
        random_device rd;
        rnd.setSeed(static_cast<long long>(rd()));
    }

    for (int i = 0; i < 10; ++i) {
        cout << rnd.next(1, 1000000) << ' ';
    }
    cout << '\n';
}