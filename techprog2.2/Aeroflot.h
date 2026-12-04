#pragma once
#include "Record.h"

class Aeroflot : public Record {
protected:
    std::string destination;
    int flightNumber;
    std::string aircraftType;
public:
    Aeroflot();
    Aeroflot(int id, const std::string& destination, int flightNumber, const std::string& aircraftType);
    Aeroflot(const Aeroflot& other);
    virtual ~Aeroflot();

    const std::string& getDestination() const;
    int getFlightNumber() const;
    const std::string& getAircraftType() const;

    void setDestination(const std::string& v);
    void setFlightNumber(int v);
    void setAircraftType(const std::string& v);

    void input(std::istream& in) override;
    void print(std::ostream& out) const override;
    Record* clone() const override;
    std::string sortKey() const override;
};