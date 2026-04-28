#include "Facultate.h"
#include "Exceptii.h"

#include <iostream>
#include <string>


Facultate::Facultate() : nr_locuri(0), tip_examen("SCRIS") {}

// constructor cu parametri
Facultate::Facultate(const std::string& n, const std::string& sp, const std::string& me,const int nr,const std::string& tip)
    : nume(n), specializare (sp), materie_examen(me), nr_locuri(nr), tip_examen(tip) {
    if (nr <= 0) {
        throw LocuriInvalideException("Numarul de locuri trebuie sa fie pozitiv.");
    }

    // verific tipul examenului
    if (tip_examen != "DOSAR" &&
        tip_examen != "GRILA" &&
        tip_examen != "SCRIS") {
        throw AdmitereException("Tip examen invalid. Foloseste DOSAR, GRILA sau SCRIS.");
    }
}

// getteri
std::string Facultate::getNume() const { return nume; }
std::string Facultate::getMaterie_examen() const { return materie_examen; }
std::string Facultate::getSpecializare() const { return specializare; }
int Facultate::getNr_locuri() const { return nr_locuri; }
std::string Facultate::getTip_examen() const { return tip_examen;}


std::ostream& operator<<(std::ostream& out, const Facultate& f) {
    out << "Facultate: " << f.getNume() << " - " << f.getSpecializare() << "\n";
    return out;
}

