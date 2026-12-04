#include "Aeroflot.h"
#include "Exceptions.h"

static int toInt(const std::string& s) {
    try { return std::stoi(s); }
    catch (...) { throw InputError("ожидалось целое число"); }
}

Aeroflot::Aeroflot() : Record(), flightNumber(0) {
    std::cout << "[Aeroflot] конструктор без параметров, this=" << (void*)this << "\n";
}
Aeroflot::Aeroflot(int id, const std::string& d, int n, const std::string& t)
    : Record(id), destination(d), flightNumber(n), aircraftType(t) {
    if (n <= 0) throw InputError("номер рейса должен быть > 0");
    std::cout << "[Aeroflot] конструктор с параметрами, this=" << (void*)this << "\n";
}
Aeroflot::Aeroflot(const Aeroflot& other)
    : Record(other), destination(other.destination),
    flightNumber(other.flightNumber), aircraftType(other.aircraftType) {
    std::cout << "[Aeroflot] конструктор копировани€, this=" << (void*)this << "\n";
}
Aeroflot::~Aeroflot() {
    std::cout << "[Aeroflot] деструктор, this=" << (void*)this << "\n";
}

const std::string& Aeroflot::getDestination() const { return destination; }
int Aeroflot::getFlightNumber() const { return flightNumber; }
const std::string& Aeroflot::getAircraftType() const { return aircraftType; }

void Aeroflot::setDestination(const std::string& v) {
    if (v.empty()) throw InputError("пустой пункт назначени€");
    destination = v;
}
void Aeroflot::setFlightNumber(int v) {
    if (v <= 0) throw InputError("номер рейса должен быть > 0");
    flightNumber = v;
}
void Aeroflot::setAircraftType(const std::string& v) {
    if (v.empty()) throw InputError("пустой тип самолета");
    aircraftType = v;
}

void Aeroflot::input(std::istream& in) {
    std::string line;
    std::cout << "ѕункт назначени€: ";
    std::getline(in, line);
    setDestination(line);

    std::cout << "Ќомер рейса: ";
    std::getline(in, line);
    setFlightNumber(toInt(line));

    std::cout << "“ип самолета: ";
    std::getline(in, line);
    setAircraftType(line);
}
void Aeroflot::print(std::ostream& out) const {
    out << "ID=" << id
        << " | ѕункт: " << destination
        << " | –ейс: " << flightNumber
        << " | “ип: " << aircraftType;
}
Record* Aeroflot::clone() const { return new Aeroflot(*this); }
std::string Aeroflot::sortKey() const { return destination; }