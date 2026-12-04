#include "Record.h"

Record::Record() : id(0) {
    std::cout << "[Record] Конструктор без параметров, this=" << (void*)this << "\n";
}
Record::Record(int id) : id(id) {
    std::cout << "[Record] Конструктор с параметрами (id=" << id << "), this=" << (void*)this << "\n";
}
Record::Record(const Record& other) : id(other.id) {
    std::cout << "[Record] Конструктор копирования, this=" << (void*)this
        << " (копия " << (void*)&other << ")\n";
}
Record::~Record() {
    std::cout << "[Record] Деструктор, this=" << (void*)this << "\n";
}

int Record::getId() const { return id; }
void Record::setId(int id) { this->id = id; }

std::istream& operator>>(std::istream& in, Record& r) { r.input(in); return in; }
std::ostream& operator<<(std::ostream& out, const Record& r) { r.print(out); return out; }