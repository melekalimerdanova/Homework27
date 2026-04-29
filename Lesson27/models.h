#pragma once
#include <iostream>
#include <cassert>  

template <typename K, typename V>
class KeyValuePair {
public:
    K key;
    V value;

    KeyValuePair() : key(), value() {}
    KeyValuePair(const K& k, const V& v) : key(k), value(v) {}

    V& get(const K& k) {
        if (k == key)
            return value;

        assert(!"Wrong key!");
    }
};

template <typename K, typename V>
class Dictionary {
private:
    KeyValuePair<K, V>* _pairs = nullptr;
    size_t len = 0;
    size_t cap = 6;

    void expand() {
        cap *= 2;
        KeyValuePair<K, V>* temp = new KeyValuePair<K, V>[cap];

        for (size_t i = 0; i < len; i++)
            temp[i] = _pairs[i];

        delete[] _pairs;
        _pairs = temp;
    }

public:
    Dictionary() {
        _pairs = new KeyValuePair<K, V>[cap];
    }

    void add(const K& k, const V& v) {
        if (hasKey(k))
            assert(!"Key already exists!");

        if (len == cap)
            expand();

        _pairs[len++] = KeyValuePair<K, V>(k, v);
    }

    V& operator[](const K& k) {
        for (size_t i = 0; i < len; i++) {
            if (_pairs[i].key == k)
                return _pairs[i].value;
        }

        add(k, V());
        return _pairs[len - 1].value;
    }

    V& at(const K& k) {
        for (size_t i = 0; i < len; i++) {
            if (_pairs[i].key == k)
                return _pairs[i].value;
        }
        assert(!"Not found!");
    }

    bool hasKey(const K& k) const {
        for (size_t i = 0; i < len; i++)
            if (_pairs[i].key == k)
                return true;
        return false;
    }

    bool hasValue(const V& v) const {
        for (size_t i = 0; i < len; i++)
            if (_pairs[i].value == v)
                return true;
        return false;
    }

    bool erase(const K& k) {
        for (size_t i = 0; i < len; i++) {
            if (_pairs[i].key == k) {
                for (size_t j = i; j < len - 1; j++)
                    _pairs[j] = _pairs[j + 1];

                len--;
                return true;
            }
        }
        return false;
    }

    void clearAll() {
        len = 0;
    }

    size_t size() const { return len; }
    size_t capacity() const { return cap; }

    ~Dictionary() {
        delete[] _pairs;
    }
};