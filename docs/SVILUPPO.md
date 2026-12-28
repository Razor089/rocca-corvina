# Le Segrete di Rocca Corvina

Avventura testuale in solitaria con le regole di **Dungeons & Dragons 2024 (5.5)**.
È scritta in **Inform 6** con la libreria standard **6.12.8** e **Forgia Lingua** (libreria italiana) e gira su piattaforma **Glulx**.

Un monaco rinnegato, Fratello Malvo, ha rubato la Reliquia di San Corvo e si è rintanato con dei goblin mercenari nel monastero in rovina di Rocca Corvina. Il tuo eroe sale da solo a riprenderla.

## Come giocare (Windows)

1. Installa un interprete Glulx. Quello consigliato è **Gargoyle** (https://github.com/garglk/garglk/releases). In alternativa vanno bene Windows Glulxe o Lectrote.
2. Apri `rocca.ulx` con l'interprete.
3. All'inizio crei il personaggio. Con la creazione *rapida* le scelte sono già consigliate per la classe; con quella *completa* scegli tutto tu.
4. Durante il gioco scrivi `AIUTO` per l'elenco completo dei comandi.

`SALVA`, `CARICA` e `ANNULLA` funzionano in ogni momento. In un gioco in solitaria con dadi veri, **salvare prima di ogni porta è una buona abitudine**.

## Ricompilare

Il compilatore Mac che hai in `D:\Interactive Fiction\Inform\Lib\Base` (PowerPC) non funziona su Windows. Ti serve `inform6.exe` (versione 6.36 o successiva):

- scaricalo dall'IF Archive (cartella `infocom/compilers/inform6/executables`), oppure
- prendilo dall'installazione di Inform 7, che lo contiene nella cartella dei compilatori.

Mettilo nella cartella del progetto (o nel PATH) e lancia `compila.bat`. Il comando completo è:

```
inform6 -G -Cu $DICT_WORD_SIZE=12 +language_name=forgialingua +include_path=src\,lib\inform612\,lib\forgialingua\ src\rocca.inf rocca.ulx
```

Servono tutte e tre le opzioni:

| Opzione | Perché serve |
|---|---|
| `-G` | Compila per Glulx: lo Z-code sarebbe troppo piccolo per il motore di regole. |
| `-Cu` | I sorgenti sono in UTF-8, quindi le accentate escono corrette. |
| `$DICT_WORD_SIZE=12` | Il motore e Forgia Lingua usano verbi lunghi come `arrampicati` e `trascrizione`. Con i 9 caratteri di default parole diverse verrebbero confuse. |

La cartella `lib` contiene la libreria 6.12.8 e Forgia Lingua (vedi `lib/README.md`), così il progetto è autosufficiente.

## Struttura del codice

| File | Contenuto |
|---|---|
| `rocca.inf` | File principale: include, punti d'ingresso (`Initialise`, `TimePasses`, `GamePreRoutine`), barra di stato, aiuto, grammatica |
| `dnd_core.h` | Caratteristiche, abilità, dadi (vantaggio/svantaggio, Fortuna halfling), prove, tiri salvezza, CA, stato del PG |
| `dnd_items.h` | Classi `Arma` e `Armatura` (proprietà 2024 e padronanza), scudo, pozioni |
| `dnd_combat.h` | Classe `Mostro`, iniziativa, ciclo dei turni, attacchi dei mostri, danni/resistenze, tiri contro la morte, concentrazione |
| `dnd_actions.h` | Azioni del PG: attacco con armi, padronanze, azioni standard, privilegi di classe e di specie |
| `dnd_spells.h` | Classe `Incantesimo`, slot, comando `LANCIA`, 28 incantesimi (altri 5 in `dnd_sottoclassi.h`) |
| `dnd_char.h` | Creazione del personaggio, scheda, riposi |
| `dnd_sottoclassi.h` | Livelli 1-6, le 28 sottoclassi, Attacco extra, slot fino al 3° livello, 5 incantesimi di 2°-3° livello. Costanti per l'avventura: `LIVELLO_INIZIALE` (livello di partenza), `AVANZAMENTO` (0 traguardi, 1 tappe, 2 fisso) e `TRAG_L2`…`TRAG_L6` (traguardi per livello). Tappe: proprietà `livello_su` di stanze (1 all'arrivo, 2 quando superata), mostri e oggetti, o la routine `SaliDiLivello()`; `traguardi` di una stanza ne regola il valore |
| `dnd_classi.h` | Ranger, warlock e monaco: privilegi 1-6, 12 sottoclassi, suppliche occulte, punti concentrazione, i loro incantesimi e le voci di `INFO`. Le altre parti del motore li chiamano con funzioni `…Classi()` |
| `dnd_magici.h` | Classe `Magico` (proprietà `mg_*`, dichiarate in `dnd_core.h`): scheda, sintonia, bonus passivi, cariche ed effetti con `USA`. Si aggiunge agli altri oggetti con `class Magico`. La Rocca non ne contiene, ma il modulo è condiviso con Forgia |
| `dnd_info.h` | Comando `INFO`: voci su caratteristiche, abilità, regole, condizioni, privilegi, sottoclassi, specie, talenti, padronanze, più incantesimi ed equipaggiamento |
| `dnd_mondo.h` | Kit generico per costruire avventure: classi `Stanza`, `Porta`, `Trappola`, `Forziere`, `Monete`, `AcquaSanta`, `FuocoAlchimista`, mostri guardinghi/dormienti/pacifici, sistema sociale, equipaggiamento base, `Victory()` |
| `dnd_main.h` | Ciclo di gioco generico: riga di stato, `TimePasses`, `GamePreRoutine`, verbi d'uso (usa, scassina, spezza, rompi/forza gli oggetti distruttibili, parla, paga, aiuto) |
| `dnd_grammar.h` | Grammatica italiana del motore (va incluso dopo `forgialinguag`) |
| `dnd_motore.h` | Include unico del motore: un'avventura nuova fa `Include "dnd_motore.h";`, poi le sue stanze, poi `Include "forgialinguag"; Include "dnd_grammar.h";` |
| `dnd_world.h` | Solo i contenuti di Rocca Corvina: le 11 stanze, oggetti, mostri, enigma, boss, `Epilogo` |

Per aggiungere un mostro basta un oggetto della classe `Mostro` con le sue statistiche (`mhp`, `mac`, `att_bonus`, `att_n`/`att_d`/`att_dmg`, `msaves`…). Il comportamento speciale va in `mturn`, come fanno `GoblinAI` e Fratello Malvo.

## Regole implementate

**Personaggio**
- **Specie:** Umano, Elfo, Nano, Halfling, Dragonide, Orco, con i loro tratti 2024.
- **Classi, livelli 1-6:** Barbaro, Chierico, Guerriero, Ladro, Mago, Paladino, Artefice, Ranger, Warlock, Monaco.
- **Sottoclassi al 3° livello:** Cammino del Berserker, Dominio della Vita, Campione, Furfante, Evocatore, Giuramento di Devozione, Artigliere.
- **Background:** Accolito, Contadino, Criminale, Saggio, Soldato, con +2/+1 alle caratteristiche, talento d'origine e abilità.
- **Talenti d'origine:** Aggressore Selvaggio, Allerta, Robusto, Iniziato alla Magia (chierico/mago).
- **Caratteristiche:** schieramento standard 15-14-13-12-10-8; PF secondo le regole 2024 (massimo del dado al 1° livello, poi la media).

**Combattimento**
- Iniziativa, sorpresa (svantaggio all'iniziativa), economia di azione / azione bonus / reazione / movimento.
- Distanze in metri; attacchi di opportunità e Disimpegno.
- Vantaggio e svantaggio da: nascosto, prono, irruento, Schivata, avvelenato, attacchi a distanza in mischia, armi pesanti.
- Critici (19-20 per il Campione; automatici contro bersagli privi di sensi o paralizzati in mischia), resistenze, vulnerabilità, immunità.
- **Padronanza d'armi 2024:** Doppio fendente, Colpo di striscio, Lentezza, Prosciugamento, Rovesciamento, Spinta, Vessazione.
- **Condizioni:** prono, avvelenato, incapacitato, privo di sensi, paralizzato, spaventato.
- Concentrazione con TS su Costituzione; tiri salvezza contro la morte; stabilizzazione; Ispirazione eroica.

**Fuori dal combattimento**
- Riposo breve (Dadi vita, Recupero arcano) e riposo lungo.
- Furtività contro la Percezione passiva; prove sociali; scassinare e sfondare; trappole.

## Semplificazioni rispetto al regolamento

- Gli incantatori conoscono e preparano automaticamente tutti gli incantesimi di classe presenti nel gioco: la lista è ridotta, quindi non serve gestire la preparazione.
- La mappa del combattimento è astratta: conta la distanza di ogni nemico da te, non le posizioni sulla griglia. Le aree, come il cono di Mani brucianti, colpiscono i nemici entro la distanza indicata.
- Niente combattimento con due armi (Graffio non ha effetto), lotta, munizioni contate o ingombro.
- L'Artefice è quello del *Calderone di Tasha* (2014), il PDF che hai, adattato al sistema 2024.
- Si avanza per **traguardi** (la *milestone* della Guida del DM), non per PE: secondo livello dopo 2 traguardi, terzo dopo 4.
- Un solo riposo lungo nell'avventura (c'è un rituale da fermare) e due riposi brevi tra un riposo lungo e l'altro.
- Se sei a 0 PF e ti stabilizzi, i nemici comuni ti derubano e se ne vanno. Fratello Malvo invece no: contro di lui la sconfitta è definitiva.

## Idee per sviluppi futuri

- **Livelli 4-5:** Aumento dei punteggi di caratteristica, talenti generali, Attacco Extra e incantesimi di 3° livello. Il bonus di competenza passa già tutto da `ProfBonus()`, quindi basta aggiornare quella funzione.
- **Preparazione degli incantesimi:** un comando `PREPARA` durante il riposo lungo, con il limite reale per classe.
- **Combattimento con due armi e lotta:** due azioni nuove in `dnd_actions.h`, che renderebbero utile Graffio.
- **Un compagno PNG** con il suo turno d'iniziativa: la lista dell'iniziativa supporta già inserimenti dinamici (vedi `AddToInitiative`).
- **Generatore di dungeon:** stanze e incontri casuali bilanciati con il budget di PE della Guida del DM 2024.
- **Blorb con copertina e metadati:** si costruisce con `inblorb` o `bres`.

## Soluzione (spoiler)

<details>
<summary>Apri solo se sei bloccato</summary>

- **Cortile:** la sentinella si può aggirare con `NASCONDITI` prima di entrare, oppure attaccare di sorpresa.
- **Refettorio:** i goblin si possono intimidire (CD 13), persuadere (CD 15), ingannare (CD 13) o pagare (10 mo). Se li convinci, ti rivelano l'indizio dell'enigma.
- **Dormitorio:** Grisk ha la chiave della sacrestia. Sulla rastrelliera c'è un martello da guerra.
- **Giardino:** puoi `RACCOGLIERE LE ERBE` e prendere la fiala d'argento dal pozzo (`SCENDI NEL POZZO` o `LANCIA MANO MAGICA`).
- **Navata:** `PREMI` le statue nell'ordine **lanterna → libro → monaco**.
- **Sacrestia:** la apri con la chiave, `SCASSINA PORTA` o `SFONDA PORTA`. Dentro trovi acqua santa, una pozione e il diario. È il posto giusto per il riposo lungo. L'armadio si può anche sfasciare (`ROMPI ARMADIO`, prova di Atletica CD 10, un solo tentativo): le fiale e la pozione hanno il 50% di probabilità di rompersi.
- **Cripta:** gli scheletri sono vulnerabili ai danni contundenti.
- **Ossario:** `CERCA TRAPPOLE`, poi `DISINNESCA` o scavalca andando a nord.
- **Laboratorio:** il diario di Malvo rivela il punto debole del rito e ti dà l'Ispirazione eroica.
- **Sala del Sigillo:** `SPEZZA IL SIGILLO` (o attaccalo) e gli zombi crollano. L'acqua santa infligge 2d8 radianti ai non morti. Sconfiggi Malvo e prendi la Reliquia.

</details>
