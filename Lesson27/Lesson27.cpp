#include <iostream>
#include "models.h" 
using namespace std;

int main() {
    Dictionary<int, string> dict;

    dict.add(1, "Apple");
    // dict[1] = "Apple";
    cout << dict[1] << endl;

    dict[1] = "Banana";
    cout << dict[1] << endl;

    dict.add(2, "Orange");
    cout << dict[2] << endl;

    cout << "Size: " << dict.size() << endl;
    cout << "Capacity: " << dict.capacity() << endl;

    cout << "Has key 1: " << dict.hasKey(1) << endl;
    cout << "Has key 10: " << dict.hasKey(10) << endl;

    cout << "Has value Banana: " << dict.hasValue("Banana") << endl;

    cout << "Erase key 1: " << dict.erase(1) << endl;
    cout << "Size after erase: " << dict.size() << endl;

    dict.clearAll();
    cout << "Size after clear: " << dict.size() << endl;

    return 0;
}