#include <iostream>
#include <set>

using namespace std;

int main() {
    string s;
    cin >> s;

    set<char> letters;

    for (char c : s) {
        if (c >= 'a' && c <= 'z') {
            letters.insert(c);
        }
    }

    cout << letters.size() << '\n';

    return 0;
}
