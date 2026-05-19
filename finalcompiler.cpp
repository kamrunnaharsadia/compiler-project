#include <iostream>
#include <string>
using namespace std;

string runDFA(string s) {
    int state = 0; // start at q0

    for (int i = 0; i < s.length(); i++) {
        char c = s[i];

        if (state == 0) {
            if (c == 'a') state = 1;  ///State 1--> q0
            else if (c == 'b') state = 2;  ///State 2-->q1
            else state = 3; ///State 3 ---> Trap/ dead state
        }
        else if (state == 1) {
            if (c == 'a') state = 1;
            else if (c == 'b') state = 2;
            else state = 3;
        }
        else if (state == 2) {
            if (c == 'b') state = 2;
            else state = 3; /// a after b -> dead
        }
        else {
            state = 3; // stay dead
        }
    }

    if (state == 2)
        return "ACCEPTED";
    else
        return "REJECTED";
}

int main() {

    // 5 test cases "ab", "aabbb", "bbb", "aaa", "abba"
    string tests[5];

    for (int i = 0; i < 5; i++) {
        cout<<"Enter a String : ";
            cin>>tests[i];
        string result = runDFA(tests[i]);
        cout << "Test " << i+1 << " : \""
             << tests[i] << "\"  -->  " << result << endl;
    }

    return 0;
}

