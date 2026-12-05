#pragma once
#include "Record.h"

class Registry {
    Record** data;
    int size;
    int capacity;
    int nextId;

    void grow();
    void deepCopyFrom(const Registry& other);
    void release();
public:
    Registry();
    explicit Registry(int initialCapacity);
    Registry(const Registry& other);
    Registry& operator=(const Registry& other);
    ~Registry();

    int getSize() const;
    bool isEmpty() const;

    void insertAt(int pos, Record* rec);
    void removeAt(int pos);
    void editAt(int pos);
    Record* getAt(int pos) const;
    Record* operator[](int pos) const;

    void sortByDestination();
    void findByAircraftType(const std::string& type, std::ostream& out) const;
    void printAll(std::ostream& out) const;
};