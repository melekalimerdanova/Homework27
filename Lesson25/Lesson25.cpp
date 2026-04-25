#include <iostream>
#include <cassert>

using namespace std;

class Vector {
private:
    int* _array;
    size_t _size;
    size_t _capacity;

    void resize() {
        _capacity += 10;
        int* temp = new int[_capacity];
        for (size_t i = 0; i < _size; i++)
            temp[i] = _array[i];

        delete[] _array;
        _array = temp;
    }

public:
    Vector() : _size(0), _capacity(15) {
        _array = new int[_capacity];
    }

    Vector(size_t cap) : _size(0) {
        _capacity = (cap > 0) ? cap : 15;
        _array = new int[_capacity];
    }

    Vector(const Vector& other) {
        _size = other._size;
        _capacity = other._capacity;
        _array = new int[_capacity];

        for (size_t i = 0; i < _size; i++)
            _array[i] = other._array[i];
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] _array;

            _size = other._size;
            _capacity = other._capacity;
            _array = new int[_capacity];

            for (size_t i = 0; i < _size; i++)
                _array[i] = other._array[i];
        }
        return *this;
    }

    ~Vector() {
        delete[] _array;
    }

    void push_back(int value) {
        if (_size >= _capacity)
            resize();

        _array[_size++] = value;
    }

    void push_front(int value) {
        if (_size >= _capacity)
            resize();

        for (size_t i = _size; i > 0; i--)
            _array[i] = _array[i - 1];

        _array[0] = value;
        _size++;
    }

    void pop_back() {
        if (_size > 0)
            _size--;
    }

    void pop_front() {
        if (_size > 0) {
            for (size_t i = 0; i < _size - 1; i++)
                _array[i] = _array[i + 1];
            _size--;
        }
    }

    void print() const {
        for (size_t i = 0; i < _size; i++)
            cout << _array[i] << " ";
        cout << endl;
    }

    void operator()() const {
        print();
    }

    int& operator[](size_t index) {
        assert(index < _size);
        return _array[index];
    }

    Vector operator+(const Vector& other) const {
        Vector result(_size + other._size);

        for (size_t i = 0; i < _size; i++)
            result.push_back(_array[i]);

        for (size_t i = 0; i < other._size; i++)
            result.push_back(other._array[i]);

        return result;
    }

    bool operator==(const Vector& other) const {
        if (_size != other._size)
            return false;

        for (size_t i = 0; i < _size; i++)
            if (_array[i] != other._array[i])
                return false;

        return true;
    }

    bool operator!=(const Vector& other) const {
        return !(*this == other);
    }

    Vector& operator++() {
        for (size_t i = 0; i < _size; i++)
            ++_array[i];
        return *this;
    }

    Vector operator++(int) {
        Vector temp = *this;
        ++(*this);
        return temp;
    }

    Vector& operator--() {
        for (size_t i = 0; i < _size; i++)
            --_array[i];
        return *this;
    }

    Vector operator--(int) {
        Vector temp = *this;
        --(*this);
        return temp;
    }
};

int main() {
    Vector v1;
    v1.push_back(5);
    v1.push_back(15);

    Vector v2;
    v2.push_back(25);
    v2.push_back(35);

    cout << "V1: "; v1();
    cout << "V2: "; v2();

    Vector v3 = v1 + v2;
    cout << "V3: "; v3();

    ++v3;
    cout << "Artdi: "; v3();

    v3--;
    cout << "Azaldi: "; v3();

    return 0;
}