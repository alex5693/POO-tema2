#pragma once

#include <iostream>
#include <string>

// retine datele unui candidat
class Candidat {
    std::string nume;
    std::string prenume;
    int varsta;
    float medie_bac;

    // generare automata ID
    static int nextId;
    int id;

public:
    Candidat();
    Candidat(const std::string& n, const std::string& p, const int v, const float m);
    Candidat(const Candidat& c);
    Candidat& operator=(const Candidat& c);
    ~Candidat();

    void citire();

    static int getNrCandidati();

    friend std::ostream& operator<<(std::ostream& out, const Candidat& c);
};
