
#include "Candidat.h"
#include "Exceptii.h"

#include <string>
#include <iostream>

int Candidat::nextId = 1;

Candidat::Candidat() : nume(""), prenume(""), varsta(0), medie_bac(0) {
    id = nextId++;
}

Candidat::Candidat(const std::string& n, const std::string& p, const int v, const float m)
    : nume(n), prenume(p), varsta(v), medie_bac(m) {

    //date valide
    if (v < 14 || v > 100) {
        throw VarstaInvalidaException("Varsta candidatului este invalida.");
    }
    if (m < 1 || m > 10) {
        throw NotaInvalidaException("Media de bac trebuie sa fie intre 1 si 10.");
    }

    // ID unic
    id = nextId++;

}

Candidat::Candidat(const Candidat& c) {
    nume = c.nume;
    prenume = c.prenume;
    varsta = c.varsta;
    medie_bac = c.medie_bac;
    id = c.id;
}

Candidat& Candidat::operator=(const Candidat& c) {
    if (this != &c) {
        nume = c.nume;
        prenume = c.prenume;
        varsta = c.varsta;
        medie_bac = c.medie_bac;
    }
    return *this;
}

Candidat::~Candidat() {}

void Candidat::citire() {
    std::cout << "Introduceti numele si prenumele candidatului: ";
    std::cin >> nume >> prenume;

    std::cout << "Introduceti varsta candidatului: ";
    std::cin >> varsta;

    if (varsta < 14 || varsta > 100) {
        throw VarstaInvalidaException("Varsta candidatului este invalida.");
    }

    std::cout << "Introduceti media de bac a candidatului: ";
    std::cin >> medie_bac;

    if (medie_bac < 1 || medie_bac > 10) {
        throw NotaInvalidaException("Media de bac trebuie sa fie intre 1 si 10.");
    }
}

std::ostream& operator<<(std::ostream& out, const Candidat& c) {
    out << "ID: " << c.id << "\n";
    out << "Nume: " << c.nume << " " << c.prenume << '\n';
    out << "Varsta: " << c.varsta << '\n';
    out << "Medie BAC: " << c.medie_bac << '\n';
    return out;
}
