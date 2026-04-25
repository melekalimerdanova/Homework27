#pragma once
#include <iostream>
#include <cassert>
#include <cstring>

class myString {
private:
    size_t _length = 0;
    size_t _capacity = 16;
    char* _text = nullptr;

    void assignText(const char* str); 

public:
    size_t length() const;        
    size_t getCapacity() const;  
    const char* c_str() const;    

    myString();
    myString(const char* str);
    myString(const myString& other);

    ~myString();
    
    myString& operator=(const myString& other);

    char& getChar(size_t idx);   
    void reset();                
    void expand(size_t cap);     
    myString& add(const char* str); 
};