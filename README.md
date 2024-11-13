# ff_final.C

    calcola fake factors a partire da istogrammi in file .root, con diversi trigger e diverse soglie per i pesi MC

    void ff_final(const char *filename, const char *R, const char *Rb, int O, int mumed, const char *trigger)
    quindi input: file con istogrammi, "R=", "Rb=", 0 o 1 per etaincl o ptincl, 0 per media&sigma o 1 per median&width, stringa per il trigger)

![Test Status](https://img.shields.io/badge/status-success-brightgreen)

