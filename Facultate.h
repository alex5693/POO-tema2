#pragma once

#include <iostream>
#include <string>

// retine datele unei facultati
class Facultate {
    std::string nume;
    std::string specializare;
    std::string materie_examen;
    int nr_locuri;
    std::string tip_examen;

public:
    Facultate();

    Facultate(const std::string& n, const std::string& sp, const std::string& me, const int nr, const std::string& tip);

    //getteri
    std::string getNume() const;
    std::string getMaterie_examen() const;
    std::string getSpecializare() const;
    int getNr_locuri() const;
    std::string getTip_examen() const;

    friend std::ostream& operator<<(std::ostream& out, const Facultate& f);
};