#include <iostream>
#include "cryptmanager.h"

using namespace std;

int main()
{
    std::string test = "aFoxIsRunningDog";
    cout << "Original str: " << test << endl;

    CryptManager manager;

    std::string codedStr = manager.code(test);
    cout << "Coded: " << codedStr << endl;

    string decoded = manager.decode(codedStr);
    cout << "Decoded: " << decoded << endl;

    return 0;
}
