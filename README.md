# Tema proiectului: Admitere Universitate
## a) Enunțul problemei

Se consideră un sistem software pentru gestionarea procesului de admitere la mai multe facultăți. Aplicația este realizată folosind concepte de programare orientată pe obiecte și permite modelarea entităților implicate în procesul de admitere.

Clasele principale ale aplicației sunt:

clasa Candidat, care conține informații despre un candidat (nume, prenume, vârstă, media de la bacalaureat), precum și un identificator unic generat automat
clasa Facultate, care reține numele facultății, specializarea, materia de examen, numărul de locuri disponibile și tipul examenului (DOSAR, GRILA sau SCRIS)
clasa Examen, clasă de bază pentru tipurile de examen, din care derivă clasele ExamenDosar, ExamenGrila și ExamenScris, fiecare având date specifice
clasa Admitere, care asociază un candidat cu o facultate și un examen, calculând rezultatul final al admiterii

Aplicația trebuie să citească datele din fișiere, să creeze obiectele corespunzătoare, să sorteze candidații în funcție de nota finală și să stabilească rezultatul fiecăruia (admis sau respins), în funcție de numărul de locuri disponibile.

De asemenea, aplicația trebuie să permită afișarea rezultatelor pe ecran sau salvarea acestora într-un fișier, prin intermediul unui meniu interactiv.

---

## b) Modul de rezolvare

Rezolvarea problemei s-a realizat utilizând conceptele fundamentale ale programării orientate pe obiecte.

Au fost definite clase separate pentru fiecare entitate din problemă, respectând principiul încapsulării. Relația dintre tipurile de examen a fost modelată prin moștenire, folosind o clasă de bază Examen și clase derivate pentru fiecare tip concret. Pentru tratarea unitară a examenelor s-a utilizat polimorfismul, prin intermediul pointerilor la clasa de bază (std::shared_ptr).

Datele au fost stocate în structuri de tip vector, iar pentru fiecare candidat s-a creat un obiect Admitere care conține toate informațiile necesare procesării. Candidatii au fost sortati, în funcție de nota finală obținută.

Stabilirea rezultatelor s-a făcut prin parcurgerea candidaților sortați și ocuparea locurilor disponibile pentru fiecare facultate și specializare. Programul utilizează excepții pentru tratarea erorilor (fișiere inexistente, date invalide etc.).

Aplicația include un meniu interactiv, care permite: citirea candidaților din fișier, afișarea rezultatelor pe ecran si salvarea rezultatelor într-un fișier

Implementarea respectă cerințele de evaluare, utilizând clase, moștenire, polimorfism, operatori supraincărcați și tratarea excepțiilor.