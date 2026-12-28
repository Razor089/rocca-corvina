# Strumenti di prova (Linux, macOS o WSL)

Servono `glulxe` compilato con **cheapglk** (interprete a riga di comando) e il gioco compilato.

```bash
# una volta: glulxe + cheapglk
git clone https://github.com/erkyrath/cheapglk && make -C cheapglk
git clone https://github.com/erkyrath/glulxe && cd glulxe
make GLKINCLUDEDIR=../cheapglk GLKLIBDIR=../cheapglk GLKMAKEFILE=Make.cheapglk
export GLULXE=$PWD/glulxe

# compila il gioco
inform6 -G -Cu '$DICT_WORD_SIZE=12' +language_name=forgialingua +include_path=src/,lib/inform612/,lib/forgialingua/ src/rocca.inf rocca.ulx
```

- `bot.py <classe 1-10> <seed>`: gioca la Rocca fino in fondo con una classe. Riferimento (seed 1) su cui confrontare ogni modifica al motore:
  1 → `('FINE', ['2','3','4'], (19, 35))`, 2 → (2, 24), 3 → (2, 31), 4 → (2, 27), 5 → (7, 23), 6 → (3, 37), 7 → (13, 27).
  Ranger, warlock e monaco (8, 9 e 10) sono arrivati dopo: devono finire la partita senza errori di Inform.
- `gioco.py`: classe `Gioco(file_ulx, seed)` con `cmd("comando")` (risponde "no" alle domande sì/no) e `combatti(bersaglio)`,
  per script di prova su qualunque gioco Glulx, anche quelli di Forgia.

Usano `select` sulle pipe: su Windows vanno lanciati in WSL.
