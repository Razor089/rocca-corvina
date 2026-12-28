# Le Segrete di Rocca Corvina

Avventura testuale **in italiano**, da giocare in solitaria, con le regole di **Dungeons & Dragons 2024 (5.5)**.

Da tre notti le campane di Pietrabianca tacciono: qualcuno ha rubato la Reliquia di San Corvo e tra le rovine del monastero di Rocca Corvina brillano luci verdi. Crei il tuo eroe e sali da solo a riprenderla.

## Scarica e gioca

👉 **[Scarica l'ultima versione](https://github.com/Razor089/rocca-corvina/releases/latest)**

| Sistema | File da scaricare | Come avviarlo |
|---|---|---|
| Windows 10/11 (64 bit) | `RoccaCorvina-…-windows.zip` | scompatta e fai doppio clic su `RoccaCorvina.exe` |
| macOS (Apple Silicon e Intel) | `RoccaCorvina-…-macos.zip` | scompatta e fai doppio clic su `RoccaCorvina.app` |

L'avventura è già dentro l'app: non serve installare né caricare altro.

**Primo avvio.** Le app non sono firmate da un editore registrato, quindi il sistema chiede conferma una volta sola:
- **Windows:** sulla schermata "Windows ha protetto il PC" clicca *Ulteriori informazioni* → *Esegui comunque*.
- **macOS:** apri l'app, chiudi l'avviso, poi vai in *Impostazioni di Sistema → Privacy e sicurezza* e clicca *Apri comunque*. Se macOS dice che l'app è "danneggiata", nel Terminale scrivi `xattr -cr ` seguito dal percorso dell'app.

Hai già un interprete Glulx (Gargoyle, Lectrote, Spatterlight)? Nella release trovi anche il file `.ulx` da solo.

## Cosa c'è nel gioco

- **Creazione del personaggio 2024:** 6 specie, 10 classi (Barbaro, Chierico, Guerriero, Ladro, Mago, Paladino, Artefice, Ranger, Warlock, Monaco) dal 1° al 6° livello con 4 sottoclassi ciascuna (40 in tutto), 5 background con talenti d'origine.
- **Combattimento a turni:** iniziativa, azione / azione bonus / reazione, distanze, attacchi di opportunità, padronanza d'armi, condizioni, concentrazione, tiri contro la morte.
- **33 incantesimi** (fino al 3° livello), prove di abilità, furtività, dialoghi, un enigma, una trappola e un boss.

Scrivi `AIUTO` nel gioco per tutti i comandi e `INFO <argomento>` per sapere cosa fa un privilegio, un incantesimo o una regola.

## Per sviluppatori

Il gioco è scritto in **Inform 6** con la libreria 6.12.8 e **Forgia Lingua** (libreria italiana), per piattaforma **Glulx**.

```
src/              sorgenti del gioco (rocca.inf + moduli dnd_*.h)
lib/              libreria Inform 6.12.8 e Forgia Lingua (vedi lib/README.md)
lectrote/         configurazione dell'app autonoma (Lectrote)
docs/SVILUPPO.md  struttura del codice, regole implementate, soluzione
```

**Compilare** (Inform 6.36 o successivo):

```
inform6 -G -Cu $DICT_WORD_SIZE=12 +language_name=forgialingua +include_path=src/,lib/inform612/,lib/forgialingua/ src/rocca.inf rocca.ulx
```

Su Windows c'è `compila.bat`.

**Pubblicare una nuova versione:** aggiorna `version` in `lectrote/package.json`, poi crea e invia un tag:

```
git tag v1.1.0
git push origin v1.1.0
```

GitHub Actions compila il gioco con Inform 6.44, costruisce le app per Windows e macOS con [Lectrote](https://github.com/erkyrath/lectrote) e le pubblica nella release.

## Crediti e licenze

- Gioco: Nemo (Davide).
- Interprete delle app: [Lectrote](https://github.com/erkyrath/lectrote) di Andrew Plotkin (licenza MIT), con il motore Glulx Quixe.
- Inform Library 6.12.8 © Graham Nelson, David Griffith e altri (Artistic License 2.0); Forgia Lingua © Cosimo Davide Viggiano (MIT). Vedi `lib/`.
- This work includes material from the System Reference Document 5.2.1 ("SRD 5.2.1") by Wizards of the Coast LLC, available at https://www.dndbeyond.com/srd. The SRD 5.2.1 is licensed under the Creative Commons Attribution 4.0 International License, available at https://creativecommons.org/licenses/by/4.0/legalcode.
- L'Artefice non fa parte dell'SRD: nel gioco è una reinterpretazione originale delle sue meccaniche, senza testi ufficiali.

Questo progetto non è affiliato a Wizards of the Coast. *Dungeons & Dragons* è un marchio di Wizards of the Coast LLC.
