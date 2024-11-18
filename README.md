![Static Badge](https://img.shields.io/badge/calculate_fake-factors?style=flat-square&logo=!%5BTest%20Status%5D(https%3A%2F%2Fimg.shields.io%2Fbadge%2Fstatus-success-brightgreen)&logoColor=violet&color=violate)


# ff_final.C

    calcola fake factors a partire da istogrammi in file .root, con diversi trigger e diverse soglie per i pesi MC

    void ff_final(const char *filename, const char *R, const char *Rb, int O, int mumed, const char *trigger)
    quindi input: file con istogrammi, "R=", "Rb=", 0 o 1 per etaincl o ptincl, 0 per media&sigma o 1 per median&width, stringa per il trigger)

![Static Badge](https://img.shields.io/badge/others-brightgreen?style=for-the-badge&logoColor=violet)

# Weight.C

    fa dei plot dei pesi di gammajets e dijets, per confrontarli (peso totale e singoli contributi al peso totale. )

# transverse_mass.C + transverse_mass_CR.C

    plot di diverse variabili in SR (.C) e in CR non-isol (_CR.C) per Monte Carlo e dati. I dati in CR vengono riscalati con i fake factors. 
    Bisogna dare in input: file .root in cui ci siano istogrammi con i fake factors, nome istogramma, int legato alla variabile, nomi di variabili, Nbin e min e max dell'istogramma. 
    Quello in CR sembra non funzionare. 

