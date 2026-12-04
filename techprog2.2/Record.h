#pragma once
#include <iostream>
#include <string>

class Record {
protected:
    int id;
public:
    Record();
    Record(int id);
    Record(const Record& other);
    virtual ~Record();

    int getId() const;
    void setId(int id);

    virtual void input(std::istream& in) = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual Record* clone() const = 0;
    virtual std::string sortKey() const = 0;
};

std::istream& operator>>(std::istream& in, Record& r);
std::ostream& operator<<(std::ostream& out, const Record& r);