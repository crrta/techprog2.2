#include "ExpressAeroflot.h"
#include "Exceptions.h"

ExpressAeroflot::ExpressAeroflot() : Aeroflot() {
    std::cout << "[ExpressAeroflot] конструктор без параметров, this=" << (void*)this << "\n";
}
ExpressAeroflot::ExpressAeroflot(int id, const std::string& d, int n,
    const std::string& t, const std::string& c)
    : Aeroflot(id, d, n, t), serviceClass(c) {
    if (c.empty()) throw InputError("пустой класс обслуживания");
    std::cout << "[ExpressAeroflot] конструктор с параметрами, this=" << (void*)this << "\n";
}
ExpressAeroflot::ExpressAeroflot(const ExpressAeroflot& other)
    : Aeroflot(other), serviceClass(other.serviceClass) {
    std::cout << "[ExpressAeroflot] конструктор копирования, this=" << (void*)this << "\n";
}
ExpressAeroflot::~ExpressAeroflot() {
    std::cout << "[ExpressAeroflot] деструктор, this=" << (void*)this << "\n";
}

const std::string& ExpressAeroflot::getServiceClass() const { return serviceClass; }
void ExpressAeroflot::setServiceClass(const std::string& v) {
    if (v.empty()) throw InputError("пустой класс обслуживания");
    serviceClass = v;
}
bool ExpressAeroflot::isPremium() const {
    return serviceClass == "business" || serviceClass == "first";
}

void ExpressAeroflot::input(std::istream& in) {
    Aeroflot::input(in);
    std::string line;
    std::cout << "Класс обслуживания (economy/business/first): ";
    std::getline(in, line);
    setServiceClass(line);
}
void ExpressAeroflot::print(std::ostream& out) const {
    Aeroflot::print(out);
    out << " | Класс: " << serviceClass << (isPremium() ? " (премиум)" : "");
}
Record* ExpressAeroflot::clone() const { return new ExpressAeroflot(*this); }