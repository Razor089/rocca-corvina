# Le Segrete di Rocca Corvina — istruzioni per Claude Code

Avventura testuale in **Inform 6.12 + Forgia Lingua** (Glulx) con le regole della **quinta edizione 2024**, eroe in solitaria.
Autore: Nemo (Davide). Si scrive e si risponde **in italiano**, in modo conciso e diretto; onestà tecnica prima del consenso.

## Prima configurazione (cloni git affiancati)
I due repository vanno clonati **uno accanto all'altro** nella stessa cartella (es. `MyProjects`), perché il motore si sincronizza tra i due:
```bash
git clone https://github.com/Razor089/forgia-avventure.git Forgia
git clone https://github.com/Razor089/rocca-corvina.git RoccaCorvina
```
Se le cartelle `Forgia` o `RoccaCorvina` esistono già ma non sono cloni git (non contengono `.git`), rinominarle prima
(es. `Forgia-vecchio`) e clonare da capo; non mescolare file. La cartella `Forgia-prove` contiene solo build scaricate: non toccarla.
Per lavorare sui due repo nella stessa sessione: aprire Claude Code in `Forgia` e aggiungere l'altro con `/add-dir ../RoccaCorvina`.

## Struttura
- `src/rocca.inf` — file principale; `src/dnd_world.h` — stanze, oggetti, PNG della Rocca.
- `src/dnd_*.h` — **motore D&D condiviso con Forgia** (`Razor089/forgia-avventure`, cartella `motore/`): core, char, combat, items,
  mondo, actions, grammar, main, info, avanzati. **Ogni modifica al motore va copiata identica nell'altro repo.**
- `lib/inform612` — libreria Inform 6.12.8 (non modificarla). `lib/forgialingua` — libreria italiana Forgia Lingua (MIT),
  **copia di `Forgia/motore/forgialingua`**: si modifica in Forgia e si copia identica qui.
- `lectrote/` — file per le app Lectrote (Windows/macOS) costruite dalla CI; `lectrote/package.json` porta la versione.
- `docs/` — `SVILUPPO.md` (soluzione e note), `NOTE-RELEASE.md` (testo delle release, sezione "Novità" in cima).
- `strumenti/` — bot di prova e harness Python (vedi `strumenti/LEGGIMI.md`).

## Compilare e provare
```bash
inform6 -G -Cu '$DICT_WORD_SIZE=12' +language_name=forgialingua +include_path=src/,lib/inform612/,lib/forgialingua/ src/rocca.inf rocca.ulx
```
(su Windows c'è `compila.bat`). Regressione obbligatoria dopo ogni modifica al motore: `strumenti/bot.py <1-10> 1` per le 10 classi,
i risultati devono restare quelli di riferimento in `strumenti/LEGGIMI.md` (salvo cambi voluti, da spiegare).

## Regole di contenuto
- **Solo contenuti dell'SRD 5.2.1 (CC-BY 4.0)** nel repository pubblico. Classi, sottoclassi e privilegi fuori dall'SRD (es. Artefice)
  sono reinterpretazioni originali, senza testi ufficiali. Mai usare "Dungeons & Dragons" come marchio: si dice "compatibile con la quinta edizione".
- Restare fedeli alle regole 2024 (PHB/DMG/SRD): CD standard 5/10/15/20/25/30, vantaggio/svantaggio, azioni in combattimento.

## Release
Si pubblica una **release GitHub con un nuovo tag `vX.Y.Z`** (aggiornare prima `lectrote/package.json` e `docs/NOTE-RELEASE.md`):
la CI (`.github/workflows/release.yml`) compila e allega le app Windows/macOS e il `.ulx`.
