#pragma once

#include <iostream>
#include <memory>
#include <string>

// clasa abstracta de baza pentru toate tipurile de examen
class Examen {
protected:
    std::string materie;
    float nota;

    // functie virtuala folosita pentru afisare polimorfica
    virtual void afisare(std::ostream& out) const;

public:
    Examen();
    Examen(const std::string& m, const float n);

    virtual ~Examen();

    virtual void citire();

    static bool notaValida(float nota);

    // calculeaza nota finala diferit pentru fiecare tip de examen
    virtual float calculeazaNotaFinala() const = 0;

    // cloneaza obiectul curent
    virtual std::shared_ptr<Examen> clone() const = 0;

    friend std::ostream& operator<<(std::ostream& out, const Examen& e);
};


// examen de tip dosar
class ExamenDosar : public Examen {
    float medieBac;

protected:
    // afisare specifica 
    void afisare(std::ostream& out) const override;

public:
    ExamenDosar();
    ExamenDosar(const std::string& m, const float n, const float mb);

    void citire() override;

    float calculeazaNotaFinala() const override;

    std::shared_ptr<Examen> clone() const override;
};


// examen de tip grila
class ExamenGrila : public Examen {
    int nrIntrebari;

protected:
    // afisare specifica 
    void afisare(std::ostream& out) const override;

public:
    ExamenGrila();
    ExamenGrila(const std::string& m, const float n, const int nr);

    void citire() override;

    float calculeazaNotaFinala() const override;
    std::shared_ptr<Examen> clone() const override;
};


// examen de tip redactare
class ExamenScris : public Examen {
    int durata;

protected:
    // afisare specifica 
    void afisare(std::ostream& out) const override;

public:
    ExamenScris();
    ExamenScris(const std::string& m, const float n, const int d);

    void citire() override;

    float calculeazaNotaFinala() const override;
    std::shared_ptr<Examen> clone() const override;
};