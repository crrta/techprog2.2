#pragma once
#include "Aeroflot.h"

// наследник добавляет поле "класс обслуживания" и метод isPremium.
class ExpressAeroflot : public Aeroflot {
    std::string serviceClass; // economy / business / first
public:
    ExpressAeroflot();
    ExpressAeroflot(int id, const std::string& destination, int flightNumber,
        const std::string& aircraftType, const std::string& serviceClass);
    ExpressAeroflot(const ExpressAeroflot& other);
    ~ExpressAeroflot() override;

    const std::string& getServiceClass() const;
    void setServiceClass(const std::string& v);
    bool isPremium() const;

    void input(std::istream& in) override;
    void print(std::ostream& out) const override;
    Record* clone() const override;
};