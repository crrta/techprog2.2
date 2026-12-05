#include "Registry.h"
#include "Aeroflot.h"
#include "ExpressAeroflot.h"
#include "Exceptions.h"

static int toInt(const std::string& s) {
    try { return std::stoi(s); }
    catch (...) { throw InputError("ожидалось целое число"); }
}

Registry::Registry() : data(nullptr), size(0), capacity(0), nextId(1) {
    std::cout << "[Registry] конструктор без параметров\n";
}
Registry::Registry(int initialCapacity) : data(nullptr), size(0), capacity(0), nextId(1) {
    if (initialCapacity <= 0) throw InputError("емкость должна быть > 0");
    capacity = initialCapacity;
    data = new Record * [capacity];
    std::cout << "[Registry] конструктор с параметрами (емкость=" << capacity << ")\n";
}
Registry::Registry(const Registry& other) : data(nullptr), size(0), capacity(0), nextId(other.nextId) {
    deepCopyFrom(other);
    std::cout << "[Registry] конструктор копирования\n";
}
Registry& Registry::operator=(const Registry& other) {
    if (this == &other) return *this;
    release();
    nextId = other.nextId;
    deepCopyFrom(other);
    std::cout << "[Registry] operator=\n";
    return *this;
}
Registry::~Registry() {
    release();
    std::cout << "[Registry] деструктор\n";
}

void Registry::release() {
    for (int i = 0; i < size; ++i) delete data[i];
    delete[] data;
    data = nullptr;
    size = capacity = 0;
}
void Registry::deepCopyFrom(const Registry& other) {
    capacity = other.capacity > 0 ? other.capacity : 1;
    size = other.size;
    data = new Record * [capacity];
    for (int i = 0; i < size; ++i) data[i] = other.data[i]->clone();
}
void Registry::grow() {
    int newCap = capacity == 0 ? 4 : capacity * 2;
    Record** nd = new Record * [newCap];
    for (int i = 0; i < size; ++i) nd[i] = data[i];
    delete[] data;
    data = nd;
    capacity = newCap;
}

int Registry::getSize() const { return size; }
bool Registry::isEmpty() const { return size == 0; }

void Registry::insertAt(int pos, Record* rec) {
    if (pos < 0 || pos > size)
        throw InvalidIndexError("позиция вне диапазона [0.." + std::to_string(size) + "]");
    if (size == capacity) grow();
    for (int i = size; i > pos; --i) data[i] = data[i - 1];
    rec->setId(nextId++);
    data[pos] = rec;
    ++size;
}
void Registry::removeAt(int pos) {
    if (isEmpty()) throw EmptyRegistryError();
    if (pos < 0 || pos >= size) throw InvalidIndexError("позиция вне диапазона");
    delete data[pos];
    for (int i = pos; i < size - 1; ++i) data[i] = data[i + 1];
    --size;
}
void Registry::editAt(int pos) {
    if (isEmpty()) throw EmptyRegistryError();
    if (pos < 0 || pos >= size) throw InvalidIndexError("позиция вне диапазона");

    std::cout << "Тип записи (1 - Aeroflot, 2 - ExpressAeroflot): ";
    std::string line;
    std::getline(std::cin, line);
    int t = toInt(line);

    Record* rec = nullptr;
    if (t == 1) rec = new Aeroflot();
    else if (t == 2) rec = new ExpressAeroflot();
    else throw InputError("неизвестный тип записи");

    try {
        rec->input(std::cin);
    }
    catch (...) {
        delete rec;
        throw;
    }
    rec->setId(data[pos]->getId());
    delete data[pos];
    data[pos] = rec;
}
Record* Registry::getAt(int pos) const {
    if (pos < 0 || pos >= size) throw InvalidIndexError("позиция вне диапазона");
    return data[pos];
}
Record* Registry::operator[](int pos) const { return getAt(pos); }

void Registry::sortByDestination() {
    for (int i = 0; i < size - 1; ++i)
        for (int j = 0; j < size - i - 1; ++j)
            if (data[j]->sortKey() > data[j + 1]->sortKey()) {
                Record* tmp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
}

void Registry::findByAircraftType(const std::string& type, std::ostream& out) const {
    if (isEmpty()) throw EmptyRegistryError();
    bool found = false;
    for (int i = 0; i < size; ++i) {
        Aeroflot* a = dynamic_cast<Aeroflot*>(data[i]);
        if (a && a->getAircraftType() == type) {
            if (!found) { out << "Найдено:\n"; found = true; }
            out << "  Пункт: " << a->getDestination()
                << ", рейс: " << a->getFlightNumber() << "\n";
        }
    }
    if (!found) throw NotFoundError("рейсов на тип '" + type + "' нет");
}

void Registry::printAll(std::ostream& out) const {
    if (isEmpty()) { out << "(реестр пуст)\n"; return; }
    for (int i = 0; i < size; ++i) {
        out << "[" << i << "] ";
        data[i]->print(out);
        out << "\n";
    }
}