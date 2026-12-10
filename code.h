#ifndef CODE_H
#define CODE_H

typedef enum TCODE {
  /*--- Kellerbefehle ---*/
  puValVrLocl, /* 0x00 (int Displ)       Kellern Wert lokale Variable */
  puValVrMain, /* 0x01 (int Displ)       Kellern Wert Main Variable */
  puValVrGlob, /* 0x02 (int Displ, int Proc) Kellern Wert globale Variable */
  puAdrVrLocl, /* 0x03 (int Displ)       Kellern Adresse lokale Variable */
  puAdrVrMain, /* 0x04 (int Displ) Kellern Adresse Main Variable */
  puAdrVrGlob, /* 0x05 (int Displ, int Proc)       Kellern Adresse globale Variable */
  puConst,     /* 0x06 (int Index)       Kellern einer Konstanten */
  storeVal,    /* 0x07 ()                Speichern Wert -> Adresse, beides aus
                  Keller */
  putVal, /* 0x08 ()                Ausgabe eines Wertes aus Keller nach stdout
           */
  getVal, /* 0x09 ()                Eingabe eines Wertes von stdin -> Adr. im
             Keller */

  /*--- arithmetische Befehle ---*/
  vzMinus, /* 0x0A ()                Vorzeichen - */
  odd,     /* 0x0B ()                ungerade -> 0/1 */

  /*--- binaere Operatoren kellern 2 Operanden aus und das Ergebnis ein ---*/
  Add,   /* 0x0C ()                Addition */
  Sub,   /* 0x0D ()                Subtraktion */
  Mult,  /* 0x0E ()                Multiplikation */
  Div,   /* 0x0F ()                Division */
  cmpEQ, /* 0x10 ()                Vergleich = -> 0/1 */
  cmpNE, /* 0x11 ()                Vergleich # -> 0/1 */
  cmpLT, /* 0x12 ()                Vergleich < -> 0/1 */
  cmpGT, /* 0x13 ()                Vergleich > -> 0/1 */
  cmpLE, /* 0x14 ()                Vergleich <= -> 0/1 */
  cmpGE, /* 0x15 ()                Vergleich >= -> 0/1 */

  /*--- Sprungbefehle ---*/
  call,    /* 0x16 (int ProzNr)      Prozeduraufruf */
  retProc, /* 0x17 ()                Ruecksprung */
  jmp,     /* 0x18 (int RelAdr)      SPZZ innerhalb der Funktion */
  jnot, /* 0x19 (int RelAdr)      SPZZ innerhalb der Funkt.,Beding. aus Keller
         */
  entryProc, /* 0x1A (int lenVar,int ProcIdx) */
  putStrg,   /* 0x1B (char[]) */
  pop,       /* 0x1C */
  swap       /* 0x1D                Austausch Adresse gegen Wert */
} TCode;

#define MAX_LEN_OF_CODE 81

#endif // CODE_H
