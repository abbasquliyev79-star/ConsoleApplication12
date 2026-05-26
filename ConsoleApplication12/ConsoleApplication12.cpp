#include <iostream>
#include <string>
#include <cassert>

using namespace std;

template <typename PairTKey, typename PairTValue>
class KeyValuePair {
public:
    PairTKey key;
    PairTValue value;

    KeyValuePair()
        : key(), value() {
    }

    KeyValuePair(const PairTKey key,
        const PairTValue value)
        : key(key), value(value) {
    }

    PairTValue& operator[](PairTKey k) {

        assert(k == key);

        return value;
    }
};


template <typename TKey, typename TValue>
class Dictionary {
private:
    KeyValuePair<TKey, TValue>* _pairs = nullptr;
    size_t _count = 0;
    size_t _capacity = 5;

    void expand() {

        _capacity *= 2;

        KeyValuePair<TKey, TValue>* temp =
            new KeyValuePair<TKey, TValue>[_capacity];

        for (size_t i = 0; i < _count; i++) {
            temp[i] = _pairs[i];
        }

        delete[] _pairs;

        _pairs = temp;
    }

public:

    Dictionary() {

        _pairs = new KeyValuePair<TKey, TValue>[_capacity];
    }

    ~Dictionary() {

        delete[] _pairs;
    }

    TValue& item(const TKey key) {

        for (size_t i = 0; i < _count; i++) {

            if (_pairs[i].key == key)
                return _pairs[i].value;
        }

        throw exception("Key tapilmadi!");
    }

    TValue& operator[](const TKey key) {

        for (size_t i = 0; i < _count; i++) {

            if (_pairs[i].key == key)
                return _pairs[i][key];
        }

        if (_count >= _capacity) {
            expand();
        }

        _pairs[_count] = KeyValuePair<TKey, TValue>(key, TValue());

        _count++;

        return _pairs[_count - 1].value;
    }

    void add(const KeyValuePair<TKey, TValue> pair) {

        if (_count >= _capacity) {
            expand();
        }

        _pairs[_count++] = pair;
    }

    void add(const TKey key, const TValue value) {

        if (_count >= _capacity) {
            expand();
        }

        _pairs[_count++] = { key, value };
    }

    size_t count() const {
        return _count;
    }

    size_t capacity() const {
        return _capacity;
    }

    TKey* keys() {

        TKey* arr = new TKey[_count];

        for (size_t i = 0; i < _count; i++) {
            arr[i] = _pairs[i].key;
        }

        return arr;
    }

    TValue* values() {

        TValue* arr = new TValue[_count];

        for (size_t i = 0; i < _count; i++) {
            arr[i] = _pairs[i].value;
        }

        return arr;
    }

    KeyValuePair<TKey, TValue>* items() {

        return _pairs;
    }

    void clear() {

        delete[] _pairs;

        _count = 0;
        _capacity = 5;

        _pairs = new KeyValuePair<TKey, TValue>[_capacity];
    }

    bool containsKey(const TKey key) const {

        for (size_t i = 0; i < _count; i++) {

            if (_pairs[i].key == key)
                return true;
        }

        return false;
    }

    bool containsValue(const TValue value) const {

        for (size_t i = 0; i < _count; i++) {

            if (_pairs[i].value == value)
                return true;
        }

        return false;
    }

    bool remove(const TKey key) {

        for (size_t i = 0; i < _count; i++) {

            if (_pairs[i].key == key) {

                for (size_t j = i; j < _count - 1; j++) {
                    _pairs[j] = _pairs[j + 1];
                }

                _count--;

                return true;
            }
        }

        return false;
    }
};


int main() {

    Dictionary<int, string> dict;

    dict.add(1, "Apple");

    cout << dict[1] << endl;

    dict[1] = "Banana";

    cout << dict[1] << endl;

    dict[2] = "Orange";

    cout << dict[2] << endl;

    cout << "Count: " << dict.count() << endl;

    if (dict.containsKey(1)) {
        cout << "Key movcuddur" << endl;
    }

    if (dict.containsValue("Orange")) {
        cout << "Value movcuddur" << endl;
    }

    dict.remove(1);

    cout << "Yeni count: " << dict.count() << endl;

    return 0;
}