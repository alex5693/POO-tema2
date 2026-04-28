#include "Examen.h"
#include "Exceptii.h"

#include <iostream>
#include <memory>
#include <string>

//EXAMEN

Examen::Examen() : nota(0) {}

Examen::Examen(const std::string& m, const float n)
    : materie(m), nota(n) {
    if (!notaValida(n)) {
        throw NotaInvalidaException("Nota examenului trebuie sa fie intre 1 si 10.");
    }
}

Examen::~Examen() {}

bool Examen::notaValida(float nota) {
    return nota >= 1 && nota <= 10;
}

void Examen::citire() {
    std::cout << "Introduceti materia examenului: ";
    std::cin >> materie;

    std::cout << "Introduceti nota examenului: ";
    std::cin >> nota;

    if (!notaValida(nota)) {
        throw NotaInvalidaException("Nota examenului trebuie sa fie intre 1 si 10.");
    }
}

// afisare date comune tuturor examenelor
void Examen::afisare(std::ostream& out) const {
    out << "Materia: " << materie << '\n';
    out << "Nota finala: " << calculeazaNotaFinala() << '\n';
}

// operator de afisare pentru examen
std::ostream& operator<<(std::ostream& out, const Examen& e) {
    e.afisare(out);
    return out;
}

//EXAMEN DOSAR

ExamenDosar::ExamenDosar() : Examen(), medieBac(0) {}

ExamenDosar::ExamenDosar(const std::string& m, const float n, const float mb)
    : Examen(m, n), medieBac(mb) {
    if (!notaValida(mb)) {
        throw NotaInvalidaException("Media BAC pentru dosar trebuie sa fie intre 1 si 10.");
    }
}

void ExamenDosar::citire() {
    Examen::citire();

    std::cout << "Medie BAC pentru dosar: ";
    std::cin >> medieBac;

    if (!notaValida(medieBac)) {
        throw NotaInvalidaException("Media BAC pentru dosar trebuie sa fie intre 1 si 10.");
    }
}

float ExamenDosar::calculeazaNotaFinala() const {
    return 0.6f * medieBac + 0.4f * nota;
}

// creeaza o copie a obiectului curent
std::shared_ptr<Examen> ExamenDosar::clone() const {
    return std::make_shared<ExamenDosar>(*this);
}

// afisare examen dosar
void ExamenDosar::afisare(std::ostream& out) const {
    out << "Tip examen: Dosar\n";
    Examen::afisare(out);
    out << "Medie BAC dosar: " << medieBac << '\n';
}

// EXAMEN GRILA

ExamenGrila::ExamenGrila() : Examen(), nrIntrebari(0) {}

ExamenGrila::ExamenGrila(const std::string& m, const float n, const int nr)
    : Examen(m, n), nrIntrebari(nr) {
    if (nr <= 0) {
        throw AdmitereException("Numarul de intrebari trebuie sa fie pozitiv.");
    }
}

void ExamenGrila::citire() {
    Examen::citire();

    std::cout << "Numar intrebari: ";
    std::cin >> nrIntrebari;

    if (nrIntrebari <= 0) {
        throw AdmitereException("Numarul de intrebari trebuie sa fie pozitiv.");
    }
}

float ExamenGrila::calculeazaNotaFinala() const {
    return nota;
}

// creeaza o copie a obiectului curent
std::shared_ptr<Examen> ExamenGrila::clone() const {
    return std::make_shared<ExamenGrila>(*this);
}

// afisare examen grila
void ExamenGrila::afisare(std::ostream& out) const {
    out << "Tip examen: Grila\n";
    Examen::afisare(out);
    out << "Numar intrebari: " << nrIntrebari << '\n';
}

// EXAMEN SCRIS

ExamenScris::ExamenScris() : Examen(), durata(0) {}

ExamenScris::ExamenScris(const std::string& m, const float n, const int d)
    : Examen(m, n), durata(d) {
    if (d <= 0) {
        throw AdmitereException("Durata examenului trebuie sa fie pozitiva.");
    }
}

void ExamenScris::citire() {
    Examen::citire();

    std::cout << "Durata examenului: ";
    std::cin >> durata;

    if (durata <= 0) {
        throw AdmitereException("Durata examenului trebuie sa fie pozitiva.");
    }
}

// daca durata este cel putin 120 minute se adauga bonus 0.5
float ExamenScris::calculeazaNotaFinala() const {
    if (durata >= 120) {
        if (nota + 0.5f > 10) {
            return 10;
        }
        return nota + 0.5f;
    }

    return nota;
}

// creeaza o copie a obiectului curent
std::shared_ptr<Examen> ExamenScris::clone() const {
    return std::make_shared<ExamenScris>(*this);
}

// afisare examen scris
void ExamenScris::afisare(std::ostream& out) const {
    out << "Tip examen: Scris\n";
    Examen::afisare(out);
    out << "Durata: " << durata << " minute\n";
}