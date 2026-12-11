! ==========================================================================
!  dnd_world.h  -  "Le Segrete di Rocca Corvina": luoghi, oggetti, mostri
! ==========================================================================

Global puzzle_step = 0;
Global puzzle_solved = 0;
Global sigillo_intatto = 1;
Global malvo_dead = 0;
Global herbs_done = 0;



! ==================================================================
Stanza sentiero "Sentiero sotto il monastero"
  with name 'sentiero',
       description "Il sentiero di pietra si arrampica tra rovi e ginepri fino alle mura del monastero di Rocca
           Corvina, abbandonato da trent'anni. Un portale ad arco, senza più battenti, si apre a nord sul cortile.
           A sud, la valle e il villaggio di Pietrabianca, dove ti aspettano notizie della Reliquia rubata.^^
           (Questo è un luogo sicuro: puoi fare un RIPOSO LUNGO.)",
       n_to cortile,
       s_to [; "Non puoi tornare a Pietrabianca senza la Reliquia di San Corvo."; ],
  has  sicuro;

! ==================================================================
!  2. IL CORTILE
! ==================================================================
Stanza cortile "Cortile in rovina"
  with name 'cortile',
       description [;
           print "Erbacce crescono tra le lastre sconnesse del cortile. A nord si erge la facciata della chiesa,
                  con il rosone in frantumi. A est una porta conduce al refettorio, da cui provengono voci rauche;
                  a ovest un arco basso porta al giardino delle erbe. A sud, il portale verso il sentiero.";
           if (goblin_sentinella in self && goblin_sentinella hasnt morto) print " Su un muretto, un goblin con un arco tiene d'occhio il portale.";
           new_line; rtrue;
       ],
       arrival [;
           if (goblin_sentinella notin self || goblin_sentinella has morto) return;
           if (sneaking) {
               print "^Il goblin di sentinella sbadiglia, mezzo addormentato. Avanzi senza far rumore... ";
               if (CheckRoll(SK_FURTIVITA, 0) >= 10) {
                   give goblin_sentinella ignaro;
                   print " Non ti ha notato! Puoi attaccarlo di sorpresa o sgattaiolare oltre.^";
               } else {
                   give goblin_sentinella ~ignaro;
                   print " Un sasso rotola sotto il tuo piede. Il goblin sobbalza: ~Intruso!~^";
               }
           } else {
               give goblin_sentinella ~ignaro;
               print "^Il goblin di sentinella ti vede e balza in piedi: ~Intruso! INTRUSO!~^";
           }
       ],
       cleared [;
           if (self.done == 0) { self.done = 1; print "^Il cortile è libero.^"; AddTriumph(); }
       ],
       n_to navata, e_to refettorio, w_to giardino, s_to sentiero;

Mostro goblin_sentinella "goblin di sentinella" cortile
  with name 'goblin' 'sentinella',
       description "Una creaturina verdastra dalle orecchie a punta, con un arco corto e una scimitarra arrugginita.",
       mhp 10, mmaxhp 10, mac 15, mspeed 30, mdist 30, mpp 9, minit 2,
       msaves (-1) 2 0 0 (-1) (-1),
       att_name "la scimitarra", att_bonus 4, att_n 1, att_d 6, att_dmg 2, att_type DT_TAGLIENTE,
       r_name "l'arco corto", r_bonus 4, r_n 1, r_d 6, r_dmg 2, r_type DT_PERFORANTE,
       mfuga_agile 1, mmorale 1,
  has  ostile umanoide ignaro;


! ==================================================================
!  3. IL REFETTORIO
! ==================================================================
Stanza refettorio "Refettorio"
  with name 'refettorio',
       description [;
           print "Un lungo tavolo di quercia, sfregiato da coltellate, occupa la sala. Ossa di pollo e boccali
                  rovesciati ingombrano il pavimento. Il camino è freddo. Una porta a nord conduce al
                  dormitorio dei monaci; a ovest torni al cortile.";
           new_line; rtrue;
       ],
       n_to dormitorio, w_to cortile;

Object dadi "dadi d'osso" refettorio
  with name 'dadi' 'dado' 'osso',
       description "Tre dadi d'osso, truccati. Tipico.",
  has  pluralname;

Mostro goblin_grasso "goblin grasso" refettorio
  with name 'goblin' 'grasso',
       description "Un goblin panciuto con un coltellaccio da cucina e una cotta di cuoio troppo stretta.",
       mhp 10, mmaxhp 10, mac 15, mspeed 30, mdist 20, mpp 9, minit 2,
       msaves (-1) 2 0 0 (-1) (-1),
       att_name "il coltellaccio", att_bonus 4, att_n 1, att_d 6, att_dmg 2, att_type DT_TAGLIENTE,
       mfuga_agile 1, mmorale 1,
       soc_saluto "I due goblin balzano in piedi rovesciando i dadi. Quello grasso brandisce un coltellaccio:
           ~Ehi! Chi sei? Grisk non ha detto niente di visite!~",
       soc_ira "~Basta chiacchiere!~ ringhia il goblin grasso. I due si lanciano su di te!",
       soc_fuga "I goblin si guardano, impallidiscono, e se la danno a gambe dalla finestra.",
       soc_info "~Va bene, va bene~ borbotta il goblin grasso. ~Noi siamo pagati per stare qui, mica per morire.
           Il capo, Grisk, dorme di là, nel dormitorio: ha lui la chiave della sacrestia. Il prete pazzo,
           Malvo, sta giù nella cripta con i suoi morti che camminano. Sotto l'altare della chiesa c'è un
           passaggio, ma si apre solo con il trucco delle statue: prima la luce, dice lui, sempre prima la luce...~
           I due tornano ai loro dadi, ignorandoti.",
       soc_parla "~Te l'abbiamo già detto: Grisk di là, Malvo giù nella cripta. E prima la luce. Ora lasciaci giocare.~",
       soc_cd_intim 13, soc_cd_pers 15, soc_cd_ingan 13, soc_prezzo 10,
       mdeath [; print "^Il goblin grasso stramazza sul tavolo, rovesciando l'ultimo boccale."; ],
  has  guardingo umanoide;

Mostro goblin_smilzo "goblin smilzo" refettorio
  with name 'goblin' 'smilzo' 'magro',
       description "Un goblin ossuto e nervoso, con un arco corto a tracolla.",
       mhp 10, mmaxhp 10, mac 15, mspeed 30, mdist 25, mpp 9, minit 2,
       msaves (-1) 2 0 0 (-1) (-1),
       att_name "la scimitarra", att_bonus 4, att_n 1, att_d 6, att_dmg 2, att_type DT_TAGLIENTE,
       r_name "l'arco corto", r_bonus 4, r_n 1, r_d 6, r_dmg 2, r_type DT_PERFORANTE,
       mfuga_agile 1, mmorale 1,
  has  guardingo umanoide;


! ==================================================================
!  4. IL DORMITORIO (Grisk)
! ==================================================================
Stanza dormitorio "Dormitorio dei monaci"
  with name 'dormitorio',
       description "File di brande sfondate, coperte ammuffite e un forte odore di goblin. In fondo, il letto del
           priore è stato trasformato in un trono di pellicce. Una rastrelliera è appesa alla parete:
           guardaci, potrebbe esserci qualcosa di utile. L'unica uscita è a sud.",
       arrival [;
           if (grisk in self && grisk has ostile) {
               if (sneaking) { ArrivalStealth(); }
               if (grisk hasnt ignaro)
                   print "^Un goblin più grosso degli altri, con un elmo cornuto, si alza dal trono di pellicce:
                          ~Io sono GRISK! E tu sei MORTO!~^";
           }
       ],
       s_to refettorio;

Object rastrelliera "rastrelliera" dormitorio
  with name 'rastrelliera',
       description [; print "Una rastrelliera di legno"; if (martello in self) " su cui è appeso un martello da guerra."; ", vuota."; ],
  has  scenery female supporter;


Mostro grisk "Grisk, capo dei goblin" dormitorio
  with name 'grisk' 'capo' 'goblin',
       description "Un goblin muscoloso, con un elmo cornuto e due scimitarre alla cintola. Porta una chiave al collo.",
       mhp 21, mmaxhp 21, mac 17, mspeed 30, mdist 20, mpp 9, minit 2, mcr 1,
       msaves 0 2 0 0 (-1) 0,
       att_name "la scimitarra", att_bonus 4, att_n 1, att_d 6, att_dmg 2, att_type DT_TAGLIENTE,
       matt_count 2,
       r_name "un giavellotto", r_bonus 4, r_n 1, r_d 6, r_dmg 2, r_type DT_PERFORANTE,
       mturn [;
           if (self.mused == 0 && self.mdist > 5) {
               self.mused = 1;
               "batte le scimitarre una contro l'altra e ruggisce una sfida, gonfiando il petto. (Perde il turno a pavoneggiarsi!)";
           }
           rfalse;
       ],
       mdeath [;
           print "^Grisk crolla con un ultimo ringhio. Al collo porta ancora una grossa chiave di ferro.";
       ],
  has  ostile umanoide proper;

Chiave chiave_sacrestia "chiave di ferro" grisk
  with name 'chiave' 'ferro',
       description "Una grossa chiave di ferro con un corvo inciso sull'impugnatura."
  has  female;


! ==================================================================
!  5. IL GIARDINO
! ==================================================================
Stanza giardino "Giardino delle erbe"
  with name 'giardino',
       description "Le aiuole che un tempo i monaci curavano con amore sono diventate una giungla di salvia,
           ruta e malva selvatica. Al centro c'è un vecchio pozzo di pietra. L'arco a est riporta al cortile.",
       magehand [;
           if (fiala_argento in pozzo_obj) {
               move fiala_argento to player;
               "Una mano spettrale scende nel pozzo e risale stringendo una fiala d'argento. La afferri al volo!";
           }
           "Una mano spettrale fruga nel pozzo, ma non trova altro.";
       ],
       e_to cortile,
       d_to [; <<Enter pozzo_obj>>; ];

Object erbe "erbe medicinali" giardino
  with name 'erbe' 'erba' 'salvia' 'ruta' 'malva' 'aiuole' 'aiuola',
       description "Tra le erbacce riconosci piante medicinali... o almeno ti sembra. (Prova a RACCOGLIERE le erbe.)",
       before [ n;
         Take, Search, Pull:
           if (herbs_done) "Hai già raccolto tutto quello che serviva.";
           herbs_done = 1;
           print "Ti chini tra le aiuole cercando le piante giuste. ";
           if (SkillBonus(SK_NATURA) > SkillBonus(SK_MEDICINA)) n = SkillCheck(SK_NATURA, 12, 0);
           else n = SkillCheck(SK_MEDICINA, 12, 0);
           if (n) {
               move impiastro to player;
               "Raccogli malva e achillea e le pesti in un impiastro curativo (USA IMPIASTRO per curarti di 2d4+2 PF).";
           }
           "Le piante si somigliano tutte: non ti fidi a usarle.";
       ],
  has  scenery pluralname female;

Object impiastro "impiastro di erbe"
  with name 'impiastro' 'erbe',
       description "Un impasto verde e profumato, avvolto in una foglia. Cura 2d4+2 PF (USA IMPIASTRO).",
       before [  n;
         Use, Eat, Rub:
           if (in_combat) { if (~~UseAction()) rtrue; }
           remove self;
           n = TiraMostra(2, 4, 2);
           HealPlayer(n);
           print "Spalmi l'impiastro sulle ferite: brucia, poi dà sollievo. +", n, " PF (", (PrintHP) 0, ").^";
           AfterCombatCommand(); rtrue;
       ];

Object pozzo_obj "pozzo" giardino
  with name 'pozzo' 'fondo',
       description [;
           print "Un pozzo profondo una decina di metri, con una vecchia corda marcita.";
           if (fiala_argento in self) print " Sul fondo, tra il fango, qualcosa luccica: una fiala d'argento?";
           new_line; rtrue;
       ],
       before [;
         Enter, Climb:
           if (fiala_argento notin self) "Non c'è più niente laggiù.";
           print "Ti cali lungo le pareti viscide del pozzo. ";
           if (SkillCheck(SK_ATLETICA, 12, 0)) {
               move fiala_argento to player;
               "Raggiungi il fondo, afferri la fiala d'argento e risali con fatica. Fatto!";
           }
           print "La pietra è troppo scivolosa: cadi sul fondo fangoso! ";
           PlayerTakeDamage(TiraMostra(1, 6, 0), DT_CONTUNDENTE);
           if (p_hp > 0) { move fiala_argento to player; "^Ammaccato, recuperi comunque la fiala e risali."; }
           rtrue;
         Search: <<Examine self>>;
       ],
  has  scenery container open;

Pozione fiala_argento "fiala d'argento" pozzo_obj
  with name 'fiala' 'argento' 'pozione' 'superiore',
       description "Una fiala d'argento sigillata con la cera: una pozione di guarigione superiore (4d4+4 PF).",
       heal_n 4, heal_d 4, heal_b 4
  has  female;

! ==================================================================
!  6. LA NAVATA (enigma delle statue)
! ==================================================================
Stanza navata "Navata della chiesa"
  with name 'navata' 'chiesa',
       description [;
           print "La luce filtra dal rosone spezzato e disegna macchie colorate sul pavimento. In fondo alla
                  navata c'è l'altare di pietra, con un'iscrizione incisa sul fronte. Lungo l'abside si
                  ergono tre statue: un santo che regge una lanterna, una santa con un libro aperto e un
                  monaco con il dito sulle labbra.";
           if (puzzle_solved) print " L'altare è scivolato di lato, rivelando una scala che scende nel buio.";
           print " A est c'è la porta della sacrestia";
           if (porta_sacrestia has locked) print " (chiusa a chiave)";
           print "; a sud torni al cortile.^";
           rtrue;
       ],
       s_to cortile,
       e_to porta_sacrestia,
       d_to [; if (puzzle_solved) return cripta; "L'altare blocca ogni passaggio verso il basso."; ];

Object altare "altare" navata
  with name 'altare' 'pietra',
       description "Un blocco di pietra grigia. Sul fronte è incisa un'iscrizione (LEGGI ISCRIZIONE).",
       before [; Push, Pull: if (puzzle_solved) "L'altare è già spostato."; "Pesa tonnellate: non si muove di un millimetro."; ],
  has  scenery;

Object iscrizione "iscrizione" navata
  with name 'iscrizione' 'scritta' 'incisione',
       description [;
           print "Le lettere, consumate, recitano:^^
                  ~Prima viene la luce che scaccia la notte,^ poi la parola che la memoria custodisce,^
                  infine il silenzio che veglia sui morti.~^";
           if (self hasnt general) {
               give self general;
               print "^Ti soffermi sul significato. ";
               if (SkillBonus(SK_STORIA) > SkillBonus(SK_RELIGIONE)) {
                   if (SkillCheck(SK_STORIA, 12, 0, 1)) "Ricordi che i monasteri di questa regione nascondevano le cripte dietro meccanismi legati alle statue dei santi: luce, parola e silenzio sono le tre statue dell'abside. Forse vanno premute in quell'ordine.";
               } else {
                   if (SkillCheck(SK_RELIGIONE, 12, 0, 1)) "È una preghiera dei monaci di San Corvo: le tre statue rappresentano proprio luce, parola e silenzio. Forse vanno premute in quell'ordine.";
               }
           }
           rtrue;
       ],
  has  scenery female;

Object statue_gruppo "statue" navata
  with name 'statue' 'tre' 'santi' 'abside',
       description "Tre statue di pietra, una accanto all'altra lungo l'abside:^
           - la STATUA DEL SANTO con la lanterna (San Lucerio), che solleva una lanterna verso il cielo;^
           - la STATUA DELLA SANTA con il libro (Santa Memoria), che tiene aperto un libro di pietra;^
           - la STATUA DEL MONACO con il dito sulle labbra, che invita al silenzio.^
           Alla base di ognuna la pietra è consumata, come se in passato fossero state spinte molte volte.",
       before [; Push, Pull, Turn, Touch: "Quale statua? Quella del santo, quella della santa o quella del monaco?"; ],
  has  scenery female pluralname;

Object scala_obj "scala"
  with name 'scala' 'scale' 'gradini' 'scalinata',
       found_in [; if (location == cripta) rtrue; if (location == navata && puzzle_solved) rtrue; rfalse; ],
       description [;
           if (location == navata) "Gradini di pietra consumati scendono nel buio della cripta. (SCENDI LE SCALE)";
           "Una stretta scala di pietra risale verso la navata. (SALI LE SCALE)";
       ],
       before [; Climb, Enter: if (location == navata) <<Go d_obj>>; <<Go u_obj>>; ],
  has  scenery female;

Class Statua
  with ordine 0,
       before [;
         Push, Touch, Turn, Pull:
           if (puzzle_solved) "Le statue non si muovono più.";
           if (self.ordine == puzzle_step + 1) {
               puzzle_step++;
               print "Premi ", (the) self, ": con uno scatto la statua ruota leggermente e resta inclinata.^";
               if (puzzle_step == 3) {
                   puzzle_solved = 1; MoveFloatingObjects();
                   print "^Un rombo profondo scuote la chiesa! L'altare scivola di lato con un gemito di pietra,
                          rivelando una scala che scende nell'oscurità della cripta.^";
                   AddTriumph();
               }
               rtrue;
           }
           puzzle_step = 0;
           "Premi ", (the) self, ". Un clangore di catene: tutte le statue tornano nella posizione originale.";
       ],
  has  scenery female;

Statua statua_lanterna "statua del santo con la lanterna" navata
  with name 'statua' 'santo' 'san' 'lucerio' 'lanterna' 'luce', ordine 1,
       description "San Lucerio solleva una lanterna di pietra verso il cielo.";

Statua statua_libro "statua della santa con il libro" navata
  with name 'statua' 'santa' 'memoria' 'libro' 'parola', ordine 2,
       description "Santa Memoria tiene aperto un libro di pietra su cui è incisa la parola VERBUM.";

Statua statua_silenzio "statua del monaco con il dito sulle labbra" navata
  with name 'statua' 'monaco' 'fra' 'dito' 'labbra' 'silenzio', ordine 3,
       description "Un monaco incappucciato si porta un dito alle labbra, invitando al silenzio.";

Porta porta_sacrestia "porta della sacrestia"
  with name 'porta' 'sacrestia',
       description [; print "Una porta di quercia rinforzata con il ferro."; if (self has locked) " È chiusa a chiave."; new_line; rtrue; ],
       found_in navata sacrestia,
       lato_a navata, dir_a e_to, dir_b w_to,
       with_key chiave_sacrestia, cd_scasso 15, cd_sfondare 17
  has  locked;

! ==================================================================
!  7. LA SACRESTIA
! ==================================================================
Stanza sacrestia "Sacrestia"
  with name 'sacrestia',
       description "Una stanzetta silenziosa, protetta da una porta robusta. Armadi di legno scuro, un inginocchiatoio
           e un'aria di quiete che i goblin non sono riusciti a guastare. È un buon posto per un RIPOSO LUNGO.
           La porta a ovest dà sulla navata.",
       w_to porta_sacrestia,
  has  sicuro;

Object armadio "armadio" sacrestia
  with name 'armadio' 'armadi',
       description "Armadi pieni di paramenti tarlati.",
       cd_rompere 10, rompi_tentato 0, rompi_rumore 1,
       testo_rotto "Le ante tarlate cedono con uno schianto e l'armadio crolla in un mucchio di assi e paramenti.",
  has  static container openable;

AcquaSanta acqua1 "fiala di acqua santa" armadio;
AcquaSanta acqua2 "fiala di acqua santa" armadio;

Pozione pozione2 "pozione di guarigione" armadio
  with name 'pozione' 'guarigione' 'rossa',
       description "Una pozione di guarigione (2d4+2 PF)."
  has  female;

Object diario_priore "diario del priore" sacrestia
  with name 'diario' 'priore',
       description [;
           "Le ultime pagine, scritte con mano tremante: ~...Fratello Malvo è stato cacciato. Studiava i
            libri proibiti nella cripta. Ha giurato che sarebbe tornato a prendersi la Reliquia per usarla
            in un rito di risveglio. Che San Corvo ci protegga. Il passaggio della cripta si apre come
            insegna la preghiera: luce, parola, silenzio. L'acqua santa che conserviamo qui brucia ogni
            creatura che non dovrebbe camminare.~";
       ];

! ==================================================================
!  8. LA CRIPTA (scheletri)
! ==================================================================
Stanza cripta "Cripta superiore"
  with name 'cripta',
       description [;
           print "Una volta a botte, bassa e soffocante. Lungo le pareti si aprono decine di nicchie colme di ossa.";
           if (scheletro1 in self && scheletro1 has dormiente)
               print " In due nicchie più grandi giacciono due scheletri quasi intatti, con armi arrugginite tra le mani.";
           print " Una scala sale alla navata; a nord, uno stretto corridoio prosegue tra le ossa.^";
           rtrue;
       ],
       arrival [;
           if (scheletro1 hasnt dormiente) return;
           if (PassivePerception() >= 12)
               print "^(Percezione passiva) Nelle orbite dei due scheletri brilla una debolissima luce verde. Non sono semplici ossa...^";
       ],
       room_turn [;
           if (scheletro1 hasnt dormiente || in_combat) return;
           if (turns_in_room >= 2) WakeDormant(0);
       ],
       on_wake [ surprised;
           if (surprised) rtrue;
           print "^Uno scricchiolio secco riempie la cripta. Gli scheletri si sollevano dalle nicchie, le orbite accese di
                  fuoco verde, e alzano le armi contro di te!^";
       ],
       u_to navata,
       n_to [;
           if (scheletro1 has dormiente) {
               if (sneaking) {
                   print "Scivoli lungo la parete, oltre le nicchie... ";
                   if (CheckRoll(SK_FURTIVITA, 0) >= 12) {
                       print " Gli scheletri non si muovono.^";
                       if (self.done == 0) { self.done = 1; AddTriumph(); }
                       return ossario;
                   }
                   print "^";
               }
               WakeDormant(0); StartCombat();
               rtrue;
           }
           return ossario;
       ];


Mostro scheletro1 "scheletro arciere" cripta
  with describe [; if (self has dormiente) rtrue; return self.Mostro::describe(); ],
       name 'scheletro' 'arciere' 'scheletri',
       description "Uno scheletro con un arco corto e una spada corta arrugginita.",
       mhp 13, mmaxhp 13, mac 14, mspeed 30, mdist 20, mpp 9, minit 2,
       msaves 0 2 2 (-4) (-1) (-3),
       mvul B_CONT, mimm B_VELENO,
       att_name "la spada corta", att_bonus 5, att_n 1, att_d 6, att_dmg 3, att_type DT_PERFORANTE,
       r_name "l'arco corto", r_bonus 5, r_n 1, r_d 6, r_dmg 3, r_type DT_PERFORANTE,
       mdeath [; print "^Lo scheletro si sfascia in un mucchio di ossa e polvere."; ],
       mresti "è ridotto a un mucchio di ossa e polvere",
  has  nonmorto dormiente;

Mostro scheletro2 "scheletro monco" cripta
  with describe [; if (self has dormiente) rtrue; return self.Mostro::describe(); ],
       name 'scheletro' 'monco' 'scheletri',
       description "Uno scheletro a cui manca il braccio sinistro. Nel destro stringe una spada corta.",
       mhp 9, mmaxhp 9, mac 14, mspeed 30, mdist 15, mpp 9, minit 2,
       msaves 0 2 2 (-4) (-1) (-3),
       mvul B_CONT, mimm B_VELENO,
       att_name "la spada corta", att_bonus 5, att_n 1, att_d 6, att_dmg 3, att_type DT_PERFORANTE,
       mdeath [; print "^Lo scheletro monco crolla, e il suo teschio rotola ai tuoi piedi."; ],
       mresti "è ridotto a un mucchio di ossa",
  has  nonmorto dormiente;

! ==================================================================
!  9. L'OSSARIO (trappola)
! ==================================================================
Stanza ossario "Corridoio dell'ossario"
  with name 'ossario' 'corridoio',
       description [;
           print "Un corridoio stretto, con le pareti fatte di teschi e femori incastrati nella calce. Il pavimento
                  è lastricato di pietre quadrate";
           if (piastra.trovata && piastra.risolta == 0) print "; una di esse, a metà corridoio, è leggermente rialzata: una piastra a pressione!";
           else print ".";
           print " A nord il corridoio prosegue verso una luce verdastra; a est una porta socchiusa;
                  a sud torni alla cripta.^";
           rtrue;
       ],
       n_to sigillo_sala,
       e_to laboratorio,
       s_to cripta;

Trappola piastra "piastra a pressione" ossario
  with name 'fori' 'pietre',
       trap_dir n_to, cd_perc 13, cd_disinnesco 13, cd_ts 13, ts_car DES,
       dmg_n 2, dmg_d 4, dmg_t DT_PERFORANTE, cd_veleno 11,
       testo_trovata "Ti fermi di colpo: una lastra del pavimento è leggermente sollevata, e nei teschi della
           parete ci sono dei fori sospetti. Una trappola!",
       testo_scatto "La lastra si abbassa con un clic: dai fori tra i teschi schizzano dardi avvelenati!";

! ==================================================================
!  10. IL LABORATORIO
! ==================================================================
Stanza laboratorio "Laboratorio del necromante"
  with name 'laboratorio',
       description "Candele nere illuminano un tavolo ingombro di alambicchi, ossa etichettate e pergamene. Su un
           leggio c'è un diario rilegato in pelle scura. L'uscita è a ovest.",
       w_to ossario;

Object diario_malvo "diario di Malvo" laboratorio
  with name 'diario' 'malvo' 'leggio' 'pergamene',
       description [;
           if (self hasnt general) { give self general; p_inspiration = 1; }
           "Scrittura fitta e febbrile: ~...Il Sigillo Nero sull'altare lega i morti alla mia volontà. Finché
            resta intatto, i miei servitori si rialzeranno e il mio dardo d'ombra colpirà con tutta la forza
            della notte. Quando la Reliquia di San Corvo sarà fusa nel sigillo, il rito sarà compiuto e
            un esercito di ossa marcerà su Pietrabianca...~^^Ora sai che distruggere il Sigillo Nero lo
            indebolirebbe! (Ottieni l'Ispirazione eroica.)";
       ];

FuocoAlchimista fuoco_alchimista "fuoco dell'alchimista" laboratorio;

Pozione pozione3 "pozione di guarigione" laboratorio
  with name 'pozione' 'guarigione' 'rossa',
       description "Una pozione di guarigione (2d4+2 PF)."
  has  female;

! ==================================================================
!  11. LA SALA DEL SIGILLO (boss)
! ==================================================================
Stanza sigillo_sala "Sala del Sigillo"
  with name 'sala',
       description [;
           print "Una sala circolare illuminata da fiamme verdi che ardono senza consumare nulla. Al centro, su
                  un altare d'ossidiana, è inciso il Sigillo Nero";
           if (sigillo_intatto == 0) print ", ora spaccato in due";
           print ".";
           if (reliquia in self) print " Accanto al sigillo, avvolta in un drappo rosso, c'è la Reliquia di San Corvo.";
           print " L'unica uscita è a sud.^";
           rtrue;
       ],
       arrival [;
           if (malvo in self && self.done == 0) {
               self.done = 1;
               print "^Un uomo magro, avvolto in un saio nero sbrindellato, si volta verso di te. Ha gli occhi cerchiati e
                      un sorriso storto. ~Un eroe! Che tempismo. Mi serviva proprio un ultimo corpo per il rito.~^
                      Alza una mano scheletrica e dal buio avanza barcollando uno zombi. Sull'altare, il Sigillo
                      Nero pulsa di luce verde a ogni passo del morto.^";
               give malvo ~ignaro; give zombi1 ~ignaro;
           }
       ],
       cleared [;
           if (malvo notin self || malvo has morto) {
               print "^La sala è silenziosa. Sull'altare, la Reliquia di San Corvo aspetta solo di essere presa.^";
           }
       ],
       s_to [; if (in_combat) rfalse; return ossario; ];

Object sigillo "Sigillo Nero" sigillo_sala
  with name 'sigillo' 'nero' 'altare' 'ossidiana',
       hp 10,
       description [;
           if (sigillo_intatto == 0) "Il sigillo è spaccato: la sua magia è spezzata.";
           "Un cerchio di rune incise nell'ossidiana che pulsa di luce verde, come un cuore malato. (Puoi ATTACCARE
            il sigillo, oppure SPEZZARE IL SIGILLO con la forza o con la conoscenza arcana.)";
       ],
       before [;
         Attack: return BreakSeal(1);
         Rub, Push, Turn, Touch: return BreakSeal(2);
       ],
       spezza [; return BreakSeal(2);
       ],
  has  static proper;

[ BreakSeal how  ok w hit r tot dmg;
    if (sigillo_intatto == 0) "Il sigillo è già spezzato.";
    if (~~EnsureCombat()) rtrue;
    if (~~UseAction()) rtrue;
    t_attacked = 1; if (p_cond & PC_IRA) rage_ext = 1;
    if (how == 1) {
        w = arma_impugnata;
        hit = AbilMod(WeaponAbility(w)) + ProfBonus();
        print "Colpisci il Sigillo Nero (CA 12): ";
        r = D20PlayerAdv(0); tot = r + hit;
        print " ", (PrintSigned) hit, " = ", tot;
        if (r == 1 || (tot < 12 && r ~= 20)) { print ": mancato!^"; AfterCombatCommand(); rtrue; }
        if (w) dmg = Roll(w.dmg_n, w.dmg_d) + AbilMod(WeaponAbility(w)); else dmg = 1 + AbilMod(FOR);
        if (dmg < 1) dmg = 1;
        sigillo.hp = sigillo.hp - dmg;
        print ": colpito! Le rune si crepano (", dmg, " danni).^";
        if (sigillo.hp <= 0) ok = 1;
    } else {
        print "Posi le mani sul sigillo e cerchi di spezzarne la trama magica. ";
        if (abil-->INT >= abil-->FOR) ok = SkillCheck(SK_ARCANO, 14, 0);
        else ok = SkillCheck(SK_ATLETICA, 14, 0);
    }
    if (ok) SealBroken();
    AfterCombatCommand();
    rtrue;
];

[ SealBroken  o;
    sigillo_intatto = 0;
    print "^Con un urlo di vetro che si spezza, il Sigillo Nero si spacca in due! Le fiamme verdi tremano.^";
    objectloop (o ofclass Mostro)
        if (o in location && o has nonmorto && o.mhp > 0) {
            print (The) o, " crolla a terra, privo della volontà che lo animava.^";
            KillQuiet(o);
        }
    if (malvo in location && malvo hasnt morto) {
        malvo.r_n = 1;
        print "~NO! Che cosa hai fatto?!~ grida Malvo. Il suo potere vacilla visibilmente.^";
    }
];

Mostro malvo "Fratello Malvo" sigillo_sala
  with name 'malvo' 'fratello' 'necromante' 'monaco' 'prete',
       description "Un ex monaco smunto, con un saio nero e le dita macchiate d'inchiostro e di sangue.",
       mhp 27, mmaxhp 27, mac 12, mspeed 30, mdist 40, mpp 11, minit 2, mcr 2,
       msaves (-1) 2 1 4 2 0,
       att_name "il pugnale", att_bonus 4, att_n 1, att_d 4, att_dmg 2, att_type DT_PERFORANTE,
       testo_sconfitta "Mentre giaci inerme, Fratello Malvo si china su di te con un sorriso. Il tuo corpo diventerà il primo servitore del suo nuovo esercito...",
       r_name "un dardo d'ombra", r_bonus 5, r_n 2, r_d 6, r_dmg 0, r_type DT_NECROTICO,
       mused2 0, mused3 0,
       mturn [;
           if (self.mused == 0 && sigillo_intatto && zombi2 notin location) {
               self.mused = 1;
               print "solleva le braccia e salmodia: dal mucchio di ossa nell'angolo si rialza un secondo zombi!^";
               move zombi2 to location; give zombi2 ostile; zombi2.mdist = 20;
               AddToInitiative(zombi2);
               rtrue;
           }
           if (self.mdist <= 5) {
               if (self.mused3 < 2 && random(3) == 1) {
                   self.mused3++;
                   print "arretra sibilando una formula (Passo nebbioso) e riappare dall'altra parte della sala. ";
                   self.mdist = 30;
                   MonsterRanged(self); rtrue;
               }
               rfalse;
           }
           if (self.mused2 == 0) {
               self.mused2 = 1;
               print "punta l'indice verso di te: un raggio verde e nauseabondo (Raggio di infermità)! ";
               if (PlayerSave(COS, 12, 0, DT_VELENO)) { print "Resisti alla nausea. "; PlayerTakeDamage(TiraMostra(2, 6, 0) / 2, DT_VELENO); }
               else {
                   PlayerTakeDamage(TiraMostra(2, 6, 0), DT_VELENO);
                   if (p_hp > 0) { p_cond = p_cond | PC_AVVELENATO; poison_t = 2; print "Sei AVVELENATO fino alla fine del tuo prossimo turno!"; }
               }
               new_line; rtrue;
           }
           MonsterRanged(self); rtrue;
       ],
       mdeath [;
           malvo_dead = 1;
           print "^Fratello Malvo barcolla, guarda incredulo la ferita e crolla sull'altare. ~Il rito... era quasi...~
                  Le fiamme verdi si spengono una dopo l'altra.";
           if (sigillo_intatto) {
               sigillo_intatto = 0;
               print " Senza il suo padrone, il Sigillo Nero si crepa con un sibilo.";
           }
           if (zombi1 in location && zombi1 hasnt morto) { KillQuiet(zombi1); print " Lo zombi crolla, finalmente in pace."; }
           if (zombi2 in location && zombi2 hasnt morto) { KillQuiet(zombi2); print " Anche il secondo zombi si accascia."; }
           AddTriumph();
       ],
  has  ostile umanoide proper;

Mostro zombi1 "zombi" sigillo_sala
  with name 'zombi' 'zombie' 'morto' 'cadavere',
       description "Un cadavere gonfio con il saio dei monaci, che avanza lentamente con le braccia tese.",
       mhp 15, mmaxhp 15, mac 8, mspeed 20, mdist 20, mpp 8, minit (-2),
       msaves 1 (-2) 3 (-4) 0 (-3),
       mimm B_VELENO, mfortitude 1,
       att_name "un pugno marcio", att_bonus 3, att_n 1, att_d 8, att_dmg 1, att_type DT_CONTUNDENTE,
       mresti "giace immobile, finalmente in pace",
  has  ostile nonmorto;

Mostro zombi2 "secondo zombi"
  with name 'zombi' 'zombie' 'secondo' 'morto' 'cadavere',
       description "Un altro cadavere rianimato, ancora coperto di polvere d'ossa.",
       mhp 15, mmaxhp 15, mac 8, mspeed 20, mdist 20, mpp 8, minit (-2),
       msaves 1 (-2) 3 (-4) 0 (-3),
       mimm B_VELENO, mfortitude 1,
       att_name "un pugno marcio", att_bonus 3, att_n 1, att_d 8, att_dmg 1, att_type DT_CONTUNDENTE,
       mresti "giace immobile, finalmente in pace",
  has  nonmorto;



! --- Bottino dei nemici ---------------------------------------------
Monete borsa_grisk "borsa di monete" grisk
  with name 'borsa' 'cuoio', valore 25,
       description "Una borsa di cuoio piena di monete: 25 mo."
  has  female ~pluralname;
Monete monete_sent "monete" goblin_sentinella with valore 3;
Monete monete_grasso "monete" goblin_grasso with valore 4;
Monete monete_smilzo "monete" goblin_smilzo with valore 2;
Monete monete_malvo "monete" malvo with valore 12;
Pozione pozione4 "pozione di guarigione" malvo
  with name 'pozione' 'guarigione' 'rossa',
       description "Una pozione di guarigione (2d4+2 PF)."
  has  female;
Object amuleto_malvo "amuleto di ossidiana" malvo
  with name 'amuleto' 'ossidiana',
       description "Un amuleto di ossidiana inciso con le stesse rune del Sigillo Nero. Ora è freddo e spento: senza Malvo non è che un ninnolo inquietante."
  has  male;

Object reliquia "Reliquia di San Corvo" sigillo_sala
  with name 'reliquia' 'drappo' 'corvo' 'reliquiario',
       description "Un piccolo reliquiario d'argento a forma di corvo, avvolto in un drappo rosso. Emana un tepore rassicurante.",
       before [;
         Take:
           if (malvo in location && malvo.mhp > 0) "Malvo ti si para davanti: prima devi sconfiggerlo!";
           move self to player;
           print "Sollevi la Reliquia di San Corvo. Un tepore dolce ti risale lungo le braccia, e per un attimo
                  ti sembra di sentire un battito d'ali sopra la tua testa.^";
           Victory();
           rtrue;
       ],
  has  female proper;

[ Epilogo;
    print "^^Risali le scale, attraversi la navata silenziosa e il cortile, e scendi lungo il sentiero verso
           Pietrabianca. All'alba le campane del villaggio suonano a festa: la Reliquia è tornata, e la notte
           di Fratello Malvo è finita per sempre.^";
];
