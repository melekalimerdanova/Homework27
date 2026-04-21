#include <iostream>
#include <cassert>

using namespace std;

class Airplane {
    int _id;
    char* _model = nullptr;
    char* _color = nullptr;
    double _engine;
    int _capacity;

public:
    static int staticId;
    static int MAXCOUNT;

    Airplane() : _id(++staticId), _engine(0), _capacity(0) {
        _model = nullptr;
        _color = nullptr;
    }

    Airplane(const char* model, const char* color, double engine, int capacity)
        : _id(++staticId), _engine(engine), _capacity(capacity)
    {
        assert(model != nullptr && "Model null ola bilməz!");
        assert(capacity > 0 && "Tutumu 0-dan böyük olmalıdır!");

        this->_model = new char[strlen(model) + 1];
        strcpy_s(this->_model, strlen(model) + 1, model);

        this->_color = new char[strlen(color) + 1];
        strcpy_s(this->_color, strlen(color) + 1, color);
    }

    int getId() const { return _id; }
    int getCapacity() const { return _capacity; }
    const char* getColor() const { return _color; }

    static int getMaxCount() {
        return MAXCOUNT;
    }

    void print() {
        cout << "ID: " << _id << " | Model: " << (_model ? _model : "N/A")
            << " | Engine: " << _engine << " | Capacity: " << _capacity << endl;
    }

    ~Airplane() {
        delete[] _model;
        delete[] _color;
    }
};

int Airplane::staticId = 0;
int Airplane::MAXCOUNT = 50;

class Garage {
private:
    Airplane** airplanes = nullptr;
    size_t _count = 0;
    char* _name = nullptr;
    char* _address = nullptr;

public:
    explicit Garage(const char* name, const char* address) {
        assert(name != nullptr && "Qaraj adi bos ola bilmez");

        _name = new char[strlen(name) + 1];
        strcpy_s(_name, strlen(name) + 1, name);

        _address = new char[strlen(address) + 1];
        strcpy_s(_address, strlen(address) + 1, address);
    }

    void addAirplane(Airplane* airplane) {
        assert(airplane != nullptr);

        Airplane** newAirplanes = new Airplane * [_count + 1];
        for (size_t i = 0; i < _count; i++) {
            newAirplanes[i] = airplanes[i];
        }
        newAirplanes[_count] = airplane;

        delete[] airplanes; 
        airplanes = newAirplanes;
        _count++;
    }

    Airplane* getAirplaneById(int id) {
        for (size_t i = 0; i < _count; i++) {
            if (airplanes[i]->getId() == id) return airplanes[i];
        }
        return nullptr;
    }

    Airplane** getAirplanesCapacityGreaterThan(int capacity) {
        assert(capacity >= 0);

        return airplanes;
    }

    void print() {
        cout << "--- Garage: " << _name << " (" << _address << ") ---" << endl;
        for (size_t i = 0; i < _count; i++) {
            airplanes[i]->print();
        }
    }

    ~Garage() {
        delete[] _name;
        delete[] _address;

        for (size_t i = 0; i < _count; i++) {
            delete airplanes[i];
        }
        delete[] airplanes;
    }
};

int main() 
{
    Garage* myGarage = new Garage("Skyport", "Baku, AZ");

    myGarage->addAirplane(new Airplane("Boeing 747", "White", 4.5, 416));
    myGarage->addAirplane(new Airplane("Airbus A320", "Blue", 3.2, 150));

    myGarage->print();

    cout << endl;
    cout << "Searching for ID 2..." << endl;
    int searchId = 2; 
    Airplane* found = myGarage->getAirplaneById(searchId);

    if (found != nullptr) 
    {
        found->print();
    }
    else 
    {
        cout << "Xeta: ID " << searchId << " olan teyyare tapilmadi!" << endl;
    }

    delete myGarage;

    return 0;
}