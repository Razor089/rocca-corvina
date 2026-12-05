! ==========================================================================
!  dnd_world.h  -  "Le Segrete di Rocca Corvina": luoghi, oggetti, mostri
! ==========================================================================

Attribute sicuro;

Global turns_in_room = 0;
Global puzzle_step = 0;
Global puzzle_solved = 0;
Global sigillo_intatto = 1;
Global malvo_dead = 0;
Global trap_found = 0;
Global trap_done = 0;
Global herbs_done = 0;
Global goblins_talked = 0;


Class Stanza
  with cant_go "Non puoi andare da quella parte.",
       done 0,
  has  light;

! ==================================================================
!  Prova di Furtività all'arrivo in un luogo con nemici
! ==================================================================
[ StealthArmorAdv  o;
    objectloop (o in player) if (o ofclass Armatura && o has worn && (o.ca_tipo == 3 || o == corazza_scaglie)) return -1;
    return 0;
];

[ ArrivalStealth  o best tot adv n;
    objectloop (o ofclass Mostro)
        if (o in location && o has ostile && o.mhp > 0) { n++; if (o.mpp > best) best = o.mpp; }
    if (n == 0) return;
    if (sneaking == 0) {
        objectloop (o ofclass Mostro) if (o in location && o has ostile) give o ~ignaro;
        return;
    }
    adv = StealthArmorAdv();
    print "^Avanzi furtivamente... ";
    tot = CheckRoll(SK_FURTIVITA, adv);
    if (tot >= best) {
        objectloop (o ofclass Mostro) if (o in location && o has ostile) give o ignaro;
        print " Nessuno si è accorto di te! Puoi attaccare con il vantaggio della sorpresa, oppure proseguire.^";
    } else {
        objectloop (o ofclass Mostro) if (o in location && o has ostile) give o ~ignaro;
        print " Un rumore ti tradisce: ti hanno visto!^";
    }
];

! ==================================================================
!  OGGETTI DELL'EQUIPAGGIAMENTO (fuori scena all'inizio)
! ==================================================================
Arma spada_lunga "spada lunga"
  with name 'spada' 'lunga',
       dmg_n 1, dmg_d 8, dmg_t DT_TAGLIENTE, wprops WP_VERSATILE | WP_GUERRA, vers_d 10, mastery MA_PROSC
  has  female;

Arma ascia_bipenne "ascia bipenne"
  with name 'ascia' 'bipenne',
       dmg_n 1, dmg_d 12, dmg_t DT_TAGLIENTE, wprops WP_PESANTE | WP_DUEMANI | WP_GUERRA, mastery MA_DOPPIO
  has  female;

Arma asce_lancio "asce da lancio"
  with name 'asce' 'ascia' 'accetta' 'accette' 'lancio',
       dmg_n 1, dmg_d 6, dmg_t DT_TAGLIENTE, wprops WP_LEGGERA | WP_LANCIO, mastery MA_VESSAZIONE,
       quanti 4, quanti_max 4
  has  female pluralname;

Arma spada_corta "spada corta"
  with name 'spada' 'corta',
       dmg_n 1, dmg_d 6, dmg_t DT_PERFORANTE, wprops WP_ACCURATA | WP_LEGGERA | WP_GUERRA, mastery MA_VESSAZIONE
  has  female;

Arma pugnale "pugnale"
  with name 'pugnale',
       dmg_n 1, dmg_d 4, dmg_t DT_PERFORANTE, wprops WP_ACCURATA | WP_LEGGERA | WP_LANCIO, mastery MA_GRAFFIO,
       quanti 1, quanti_max 1;

Arma arco_corto "arco corto"
  with name 'arco' 'corto',
       dmg_n 1, dmg_d 6, dmg_t DT_PERFORANTE, wprops WP_DISTANZA | WP_DUEMANI, mastery MA_VESSAZIONE;

Arma mazza "mazza"
  with name 'mazza',
       dmg_n 1, dmg_d 6, dmg_t DT_CONTUNDENTE, wprops 0, mastery MA_PROSC
  has  female;

Arma bastone "bastone ferrato"
  with name 'bastone' 'ferrato',
       dmg_n 1, dmg_d 6, dmg_t DT_CONTUNDENTE, wprops WP_VERSATILE, vers_d 8, mastery MA_ROVESC;

Arma balestra "balestra leggera"
  with name 'balestra' 'leggera',
       dmg_n 1, dmg_d 8, dmg_t DT_PERFORANTE, wprops WP_DISTANZA | WP_DUEMANI, mastery MA_LENTEZZA
  has  female;

Arma giavellotti "giavellotti"
  with name 'giavellotti' 'giavellotto',
       dmg_n 1, dmg_d 6, dmg_t DT_PERFORANTE, wprops WP_LANCIO, mastery MA_LENTEZZA,
       quanti 4, quanti_max 4
  has  pluralname;

Arma martello "martello da guerra"
  with name 'martello' 'guerra',
       dmg_n 1, dmg_d 8, dmg_t DT_CONTUNDENTE, wprops WP_VERSATILE | WP_GUERRA, vers_d 10, mastery MA_SPINTA;

Arma scimitarra "scimitarra"
  with name 'scimitarra',
       dmg_n 1, dmg_d 6, dmg_t DT_TAGLIENTE, wprops WP_ACCURATA | WP_LEGGERA | WP_GUERRA, mastery MA_GRAFFIO
  has  female;

Armatura cuoio "armatura di cuoio"
  with name 'armatura' 'cuoio', ca_base 11, ca_dexmax (-1), ca_tipo 1
  has  female;

Armatura giaco_maglia "giaco di maglia"
  with name 'giaco' 'maglia' 'armatura', ca_base 13, ca_dexmax 2, ca_tipo 2;

Armatura corazza_scaglie "corazza di scaglie"
  with name 'corazza' 'scaglie' 'armatura', ca_base 14, ca_dexmax 2, ca_tipo 2
  has  female;

Armatura cotta_maglia "cotta di maglia"
  with name 'cotta' 'maglia' 'armatura', ca_base 16, ca_dexmax 0, ca_tipo 3
  has  female;

Object fiaccola "fiaccola"
  with name 'fiaccola' 'torcia',
       description [; if (self has light) "Una fiaccola accesa, che scoppietta."; "Una fiaccola spenta. (ACCENDI FIACCOLA)"; ],
       after [;
         SwitchOn: give self light; "Accendi la fiaccola: una luce calda e tremolante ti circonda.";
         SwitchOff: give self ~light; "Spegni la fiaccola.";
       ]
  has  female switchable;

Pozione pozione1 "pozione di guarigione"
  with name 'pozione' 'guarigione' 'rossa',
       description "Una fiala di liquido rosso. Ti fa recuperare 2d4+2 punti ferita (berla è un'azione bonus)."
  has  female;

Object simbolo_sacro "simbolo sacro"
  with name 'simbolo' 'sacro',
       description "Il simbolo del tuo dio, consumato dalle preghiere: ti serve per lanciare i tuoi incantesimi.";

Object libro_incantesimi "libro degli incantesimi"
  with name 'libro' 'incantesimi',
       description "Il tuo libro degli incantesimi, fitto di formule e diagrammi. (Scrivi INCANTESIMI.)";

Object strumenti_scasso "strumenti da scasso"
  with name 'strumenti' 'scasso' 'grimaldelli' 'grimaldello',
       description "Grimaldelli, uno specchietto e una lima sottile."
  has  pluralname;

Object strumenti_inventore "strumenti da inventore"
  with name 'strumenti' 'inventore' 'attrezzi',
       description "Pinze, ingranaggi e un focus arcano incastonato in un guanto di rame: il tuo laboratorio portatile."
  has  pluralname;

! ==================================================================
!  1. IL SENTIERO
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
           if (self.done == 0 && (goblin_sentinella notin self || goblin_sentinella has morto)) { self.done = 1; print "^Il cortile è libero.^"; AddTriumph(); }
       ],
       n_to navata, e_to refettorio, w_to giardino, s_to sentiero;

Mostro goblin_sentinella "goblin di sentinella" cortile
  with name 'goblin' 'sentinella',
       description "Una creaturina verdastra dalle orecchie a punta, con un arco corto e una scimitarra arrugginita.",
       mhp 10, mmaxhp 10, mac 15, mspeed 30, mdist 30, mpp 9, minit 2,
       msaves (-1) 2 0 0 (-1) (-1),
       att_name "la scimitarra", att_bonus 4, att_n 1, att_d 6, att_dmg 2, att_type DT_TAGLIENTE,
       r_name "l'arco corto", r_bonus 4, r_n 1, r_d 6, r_dmg 2, r_type DT_PERFORANTE,
       mturn [; return GoblinAI(self); ],
  has  ostile umanoide ignaro;

[ GoblinsHere  o n;
    objectloop (o ofclass Mostro) if (o in location && o has ostile && o.mhp > 0 && o.mcr == 0 && o hasnt nonmorto) n++;
    return n;
];

[ GoblinAI m;
    if (m.mhp <= 3 && GoblinsHere() == 1) {
        print "getta l'arma e fugge urlando nel buio";
        if (child(m)) { print ", perdendo per strada qualcosa"; while (child(m)) move child(m) to location; }
        print "!^";
        give m ~ostile; remove m;
        rtrue;
    }
    if (m.mdist <= 5) {
        if (m.mhp * 2 < m.mmaxhp && m.r_bonus) {
            print "salta indietro con un balzo (Fuga agile: si disimpegna come azione bonus), poi ";
            m.mdist = 30;
            MonsterRanged(m);
            rtrue;
        }
        rfalse;
    }
    if (m.r_bonus) { MonsterRanged(m); rtrue; }
    rfalse;
];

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
       arrival [  o;
           if (goblins_talked) return;
           if (~~GoblinsWary()) return;
           if (sneaking) {
               print "^Due goblin sono chini sul tavolo, assorti in una partita a dadi. Avanzi senza fare rumore... ";
               if (CheckRoll(SK_FURTIVITA, StealthArmorAdv()) >= 9) {
                   give goblin_grasso ignaro; give goblin_smilzo ignaro;
                   print " Non si sono accorti di te! Puoi coglierli di sorpresa (ATTACCA), sgattaiolare oltre
                          verso nord, oppure farti avanti e parlare (INTIMIDISCI, PERSUADI, INGANNA, PAGA).^";
                   return;
               }
               print " Uno sgabello scricchiola sotto il tuo piede.^";
           }
           give goblin_grasso ~ignaro; give goblin_smilzo ~ignaro;
           objectloop (o ofclass Mostro) if (o in self && o has guardingo) {
               print "^I due goblin balzano in piedi rovesciando i dadi. Quello grasso brandisce un coltellaccio:
                      ~Ehi! Chi sei? Grisk non ha detto niente di visite!~^
                      (Puoi PARLARE con loro, INTIMIDIRLI, PERSUADERLI, INGANNARLI, PAGARLI... oppure ATTACCARE.)^";
               return;
           }
       ],
       room_turn [  o;
           if (goblins_talked || in_combat) return;
           if (goblin_grasso has ignaro) { turns_in_room = 0; return; }
           if (turns_in_room < 2) return;
           objectloop (o ofclass Mostro) if (o in self && o has guardingo) {
               print "^~Basta chiacchiere!~ ringhia il goblin grasso. I due si lanciano su di te!^";
               MakeGroupHostile(o);
               return;
           }
       ],
       cleared [;
           if (self.done == 0) { self.done = 1; AddTriumph(); }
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
       mturn [; return GoblinAI(self); ],
       mdeath [; print "^Il goblin grasso stramazza sul tavolo, rovesciando l'ultimo boccale."; ],
  has  guardingo umanoide;

Mostro goblin_smilzo "goblin smilzo" refettorio
  with name 'goblin' 'smilzo' 'magro',
       description "Un goblin ossuto e nervoso, con un arco corto a tracolla.",
       mhp 10, mmaxhp 10, mac 15, mspeed 30, mdist 25, mpp 9, minit 2,
       msaves (-1) 2 0 0 (-1) (-1),
       att_name "la scimitarra", att_bonus 4, att_n 1, att_d 6, att_dmg 2, att_type DT_TAGLIENTE,
       r_name "l'arco corto", r_bonus 4, r_n 1, r_d 6, r_dmg 2, r_type DT_PERFORANTE,
       mturn [; return GoblinAI(self); ],
  has  guardingo umanoide;

[ GoblinsWary  o;
    objectloop (o ofclass Mostro) if (o in location && o has guardingo) rtrue;
    rfalse;
];

[ GoblinsPacified how;
    goblins_talked = 1;
    give goblin_grasso ~guardingo; give goblin_smilzo ~guardingo;
    switch (how) {
      1: print "^I goblin si guardano, impallidiscono, e se la danno a gambe dalla finestra, lasciando lì dadi e monete.^";
         remove goblin_grasso; remove goblin_smilzo; p_gold = p_gold + 6;
         print "(Raccogli 6 monete d'oro dal tavolo.)^";
      2, 3: print "^~Va bene, va bene~ borbotta il goblin grasso. ~Noi siamo pagati per stare qui, mica per morire.
         Il capo, Grisk, dorme di là, nel dormitorio: ha lui la chiave della sacrestia. Il prete pazzo,
         Malvo, sta giù nella cripta con i suoi morti che camminano. Sotto l'altare della chiesa c'è un
         passaggio, ma si apre solo con il trucco delle statue: prima la luce, dice lui, sempre prima la luce...~^
         I due tornano ai loro dadi, ignorandoti.^";
         give goblin_grasso ~ostile; give goblin_smilzo ~ostile;
    }
    if (refettorio.done == 0) { refettorio.done = 1; AddTriumph(); }
];

! Con i verbi senza complemento ("intimidirli") il bersaglio sono i goblin
[ SocialTarget  o;
    if (noun ofclass Mostro) return noun;
    objectloop (o ofclass Mostro) if (o in location && o has guardingo) return o;
    return 0;
];

! Se i goblin non ti avevano notato, ora ti vedono (resta guardinghi)
[ RevealToGoblins;
    if (goblin_grasso has ignaro || goblin_smilzo has ignaro) {
        give goblin_grasso ~ignaro; give goblin_smilzo ~ignaro;
        print "Esci dall'ombra. I due goblin balzano in piedi, rovesciando i dadi! ";
    }
];

[ TalkGoblinsSub;
    if (~~GoblinsWary()) rfalse;
    RevealToGoblins();
    "~Parla in fretta, umano!~ (Prova con INTIMIDISCI GOBLIN, PERSUADI GOBLIN, INGANNA GOBLIN o PAGA GOBLIN.)";
];

[ IntimidateSub;
    noun = SocialTarget();
    if (noun == 0) "Con chi?";
    if (in_combat) "Non è il momento delle parole!";
    if (noun has guardingo) {
        RevealToGoblins();
        print "Ti pianti davanti a loro e li fissi negli occhi. ";
        if (SkillCheck(SK_INTIMIDIRE, 13, (p_cond & PC_IRA) ~= 0 || p_class == CL_BARBARO)) { GoblinsPacified(1); rtrue; }
        print "~Ah! Ci vuole ben altro!~^"; MakeGroupHostile(noun); rtrue;
    }
    print_ret (The) noun, " non sembra disposto ad ascoltarti.";
];

[ PersuadeSub;
    noun = SocialTarget();
    if (noun == 0) "Con chi?";
    if (in_combat) "Non è il momento delle parole!";
    if (noun has guardingo) {
        RevealToGoblins();
        print "Alzi le mani in segno di pace e proponi di parlarne. ";
        if (SkillCheck(SK_PERSUASIONE, 15, 0)) { GoblinsPacified(2); rtrue; }
        print "~Bella storia. Peccato che Grisk ci paghi per bucare chi entra.~^"; MakeGroupHostile(noun); rtrue;
    }
    print_ret (The) noun, " non sembra disposto ad ascoltarti.";
];

[ DeceiveSub;
    noun = SocialTarget();
    if (noun == 0) "Con chi?";
    if (in_combat) "Non è il momento delle parole!";
    if (noun has guardingo) {
        RevealToGoblins();
        print "~Mi manda Fratello Malvo~ dici con aria seccata. ~E non ha tempo da perdere.~ ";
        if (SkillCheck(SK_INGANNO, 13, 0)) { GoblinsPacified(3); rtrue; }
        print "~Malvo non manda nessuno. Bugiardo!~^"; MakeGroupHostile(noun); rtrue;
    }
    print_ret (The) noun, " non sembra disposto ad ascoltarti.";
];

[ BribeGoblins;
    if (~~GoblinsWary()) rfalse;
    RevealToGoblins();
    if (p_gold < 10) "~Tutto qui? Neanche per una birra!~ (Servono almeno 10 monete d'oro.)";
    p_gold = p_gold - 10;
    print "Fai tintinnare dieci monete d'oro sul tavolo. Gli occhi dei goblin si illuminano.^";
    GoblinsPacified(2);
    rtrue;
];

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
       cleared [;
           if (self.done == 0 && (grisk notin self || grisk has morto)) { self.done = 1; AddTriumph(); }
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

Class Chiave;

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
           n = Roll(2, 4) + 2;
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
           PlayerTakeDamage(Roll(1, 6), DT_CONTUNDENTE);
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

Object porta_sacrestia "porta della sacrestia"
  with name 'porta' 'sacrestia',
       description [; print "Una porta di quercia rinforzata con il ferro."; if (self has locked) " È chiusa a chiave."; new_line; rtrue; ],
       found_in navata sacrestia,
       door_to [; if (location == navata) return sacrestia; return navata; ],
       door_dir [; if (location == navata) return e_to; return w_to; ],
       with_key chiave_sacrestia,
       before [;
         Attack:
           if (self hasnt locked) "È già aperta.";
           print "Prendi la rincorsa e ti scagli contro la porta. ";
           if (SkillCheck(SK_ATLETICA, 17, 0)) { give self ~locked; give self open; "La serratura cede con uno schianto!"; }
           print "Rimbalzi indietro con una spalla dolorante. ";
           PlayerTakeDamage(1, DT_CONTUNDENTE); new_line; rtrue;
         Unlock:
           if (self hasnt locked) { if (self hasnt open) { give self open; "Non era chiusa a chiave: la apri."; } "È già aperta."; }
           if (second == chiave_sacrestia) {
               give self ~locked open;
               "Infili la chiave di ferro nella serratura: gira con uno scatto secco. Spingi la porta, che si apre cigolando.";
           }
           if (second ofclass Chiave) "La chiave non entra nella serratura.";
           if (second == strumenti_scasso) {
               print "Armeggi con i grimaldelli nella serratura... ";
               if (SkillCheck(SK_RAPIDITA, 15, 0)) { give self ~locked open; "Clic! La serratura cede e la porta si apre."; }
               "La serratura resiste. Puoi riprovare.";
           }
       ],
  has  scenery door openable lockable locked female;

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
  has  static container openable;

Class AcquaSanta
  with name 'acqua' 'santa' 'fiala' 'fiale' 'santo',
       plural "fiale di acqua santa",
       description "Una fiala di acqua santa. Lanciala contro un non morto (LANCIA ACQUA SANTA CONTRO ...):
           deve superare un TS su Destrezza o subire 2d8 danni radianti.",
       lancio_speciale [ tgt n;
           remove self;
           print "Scagli la fiala di acqua santa contro ", (the) tgt, ". ";
           t_attacked = 1;
           if (tgt hasnt nonmorto) { print "Si infrange innocua: ", (the) tgt, " non è un non morto.^"; return; }
           if (MonsterSave(tgt, DES, 8 + AbilMod(DES) + ProfBonus(), 0)) { print "La schiva!^"; return; }
           n = Roll(2, 8);
           print "L'acqua sfrigola sulla carne morta! ";
           DamageMonster(tgt, n, DT_RADIANTE, 0); new_line;
       ],
  has  female;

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
           if (scheletro1 in self && skeletons_awake == 0)
               print " In due nicchie più grandi giacciono due scheletri quasi intatti, con armi arrugginite tra le mani.";
           print " Una scala sale alla navata; a nord, uno stretto corridoio prosegue tra le ossa.^";
           rtrue;
       ],
       arrival [;
           if (skeletons_awake || scheletro1 notin self) return;
           give scheletro1 ignaro; give scheletro2 ignaro;
           if (PassivePerception() >= 12)
               print "^(Percezione passiva) Nelle orbite dei due scheletri brilla una debolissima luce verde. Non sono semplici ossa...^";
       ],
       room_turn [;
           if (skeletons_awake || scheletro1 notin self || in_combat) return;
           if (turns_in_room >= 2) WakeSkeletons();
       ],
       cleared [;
           if (self.done == 0) { self.done = 1; AddTriumph(); }
       ],
       u_to navata,
       n_to [;
           if (skeletons_awake == 0 && scheletro1 in self) {
               if (sneaking) {
                   print "Scivoli lungo la parete, oltre le nicchie... ";
                   if (CheckRoll(SK_FURTIVITA, 0) >= 12) {
                       print " Gli scheletri non si muovono.^";
                       if (self.done == 0) { self.done = 1; AddTriumph(); }
                       return ossario;
                   }
                   print "^";
               }
               WakeSkeletons();
               rtrue;
           }
           return ossario;
       ];

[ WakeSkeletons;
    skeletons_awake = 1;
    print "^Uno scricchiolio secco riempie la cripta. Gli scheletri si sollevano dalle nicchie, le orbite accese di
           fuoco verde, e alzano le armi contro di te!^";
    give scheletro1 ~ignaro; give scheletro2 ~ignaro;
    give scheletro1 ostile; give scheletro2 ostile;
    StartCombat();
];

Mostro scheletro1 "scheletro arciere" cripta
  with describe [; if (skeletons_awake == 0) rtrue; return self.Mostro::describe(); ],
       name 'scheletro' 'arciere' 'scheletri',
       description "Uno scheletro con un arco corto e una spada corta arrugginita.",
       mhp 13, mmaxhp 13, mac 14, mspeed 30, mdist 20, mpp 9, minit 2,
       msaves 0 2 2 (-4) (-1) (-3),
       mvul B_CONT, mimm B_VELENO,
       att_name "la spada corta", att_bonus 5, att_n 1, att_d 6, att_dmg 3, att_type DT_PERFORANTE,
       r_name "l'arco corto", r_bonus 5, r_n 1, r_d 6, r_dmg 3, r_type DT_PERFORANTE,
       mdeath [; print "^Lo scheletro si sfascia in un mucchio di ossa e polvere."; ],
       mresti "è ridotto a un mucchio di ossa e polvere",
  has  nonmorto;

Mostro scheletro2 "scheletro monco" cripta
  with describe [; if (skeletons_awake == 0) rtrue; return self.Mostro::describe(); ],
       name 'scheletro' 'monco' 'scheletri',
       description "Uno scheletro a cui manca il braccio sinistro. Nel destro stringe una spada corta.",
       mhp 9, mmaxhp 9, mac 14, mspeed 30, mdist 15, mpp 9, minit 2,
       msaves 0 2 2 (-4) (-1) (-3),
       mvul B_CONT, mimm B_VELENO,
       att_name "la spada corta", att_bonus 5, att_n 1, att_d 6, att_dmg 3, att_type DT_PERFORANTE,
       mdeath [; print "^Lo scheletro monco crolla, e il suo teschio rotola ai tuoi piedi."; ],
       mresti "è ridotto a un mucchio di ossa",
  has  nonmorto;

! ==================================================================
!  9. L'OSSARIO (trappola)
! ==================================================================
Stanza ossario "Corridoio dell'ossario"
  with name 'ossario' 'corridoio',
       description [;
           print "Un corridoio stretto, con le pareti fatte di teschi e femori incastrati nella calce. Il pavimento
                  è lastricato di pietre quadrate";
           if (trap_found && trap_done == 0) print "; una di esse, a metà corridoio, è leggermente rialzata: una piastra a pressione!";
           else print ".";
           print " A nord il corridoio prosegue verso una luce verdastra; a est una porta socchiusa;
                  a sud torni alla cripta.^";
           rtrue;
       ],
       arrival [;
           if (trap_done || trap_found) return;
           if (PassivePerception() >= 13) {
               trap_found = 1;
               print "^(Percezione passiva) Ti fermi di colpo: una lastra del pavimento è leggermente sollevata, e nei
                      teschi della parete ci sono dei fori sospetti. Una trappola!^";
           }
       ],
       n_to [;
           if (trap_done == 0) { if (~~PassTrap()) rtrue; }
           return sigillo_sala;
       ],
       e_to laboratorio,
       s_to cripta;

[ PassTrap  n;
    if (trap_found) {
        print "Scavalchi con cautela la piastra a pressione. ";
        if (SkillCheck(SK_ACROBAZIA, 10, 0)) { trap_done = 1; AddTriumph(); rtrue; }
        print "Perdi l'equilibrio e il tuo piede sfiora la lastra! ";
    } else print "Fai un passo e senti la lastra sotto i piedi abbassarsi con un clic! ";
    trap_done = 1;
    print "Dai fori tra i teschi schizzano dardi avvelenati!^";
    if (PlayerSave(DES, 13, 0, 0)) print "Ti butti a terra e i dardi ti sibilano sopra la testa.^";
    else {
        n = Roll(2, 4);
        PlayerTakeDamage(n, DT_PERFORANTE); new_line;
        if (deadflag) rtrue;
        if (~~PlayerSave(COS, 11, 0, DT_VELENO)) {
            p_cond = p_cond | PC_AVVELENATO;
            print "Il veleno ti brucia nelle vene: sei AVVELENATO (svantaggio ai tiri per colpire e alle prove) fino al prossimo riposo.^";
        }
    }
    AddTriumph();
    rtrue;
];

Object piastra "piastra a pressione" ossario
  with name 'piastra' 'lastra' 'lastre' 'pietre' 'trappola' 'fori',
       description [;
           if (trap_done) "La trappola è scattata o disinnescata: non è più un pericolo.";
           if (trap_found) "Una lastra rialzata collegata a un meccanismo nei muri. Puoi DISINNESCARE la trappola o SCAVALCARLA (andando a nord).";
           print "Esamini con attenzione il pavimento... ";
           if (SkillCheck(SK_INDAGARE, 13, 0)) { trap_found = 1; "Una delle lastre è una piastra a pressione! Nei teschi ci sono fori per i dardi."; }
           "Ti sembra un normale pavimento di pietra.";
       ],
       before [;
         Search: <<Examine self>>;
       ],
  has  static female concealed;

[ SearchTrapsSub;
    if (location == ossario) <<Examine piastra>>;
    print "Ti guardi attorno con attenzione... ";
    if (SkillCheck(SK_PERCEZIONE, 10, 0, 1)) "Non trovi trappole, qui.";
    "Non noti nulla di sospetto.";
];

[ DisarmSub;
    if (location ~= ossario || trap_done) "Non vedi trappole da disinnescare.";
    if (trap_found == 0) "Non hai individuato nessuna trappola. (Prova a ESAMINARE il pavimento.)";
    print "Infili una lama sottile sotto la lastra per bloccare il meccanismo. ";
    if (SkillCheck(SK_RAPIDITA, 13, -(strumenti_scasso notin player))) {
        trap_done = 1; print "Il meccanismo si blocca con un clic sommesso. Trappola disinnescata!^";
        AddTriumph(); rtrue;
    }
    "Il meccanismo resiste. Meglio non insistere troppo... (puoi riprovare o scavalcare la piastra).";
];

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

Object fuoco_alchimista "fuoco dell'alchimista" laboratorio
  with name 'fuoco' 'alchimista' 'ampolla' 'bomba',
       description "Un'ampolla di liquido appiccicoso che prende fuoco a contatto con l'aria. Lanciala contro un nemico:
           se fallisce un TS su Destrezza subisce 1d4 danni da fuoco e continua a bruciare.",
       lancio_speciale [ tgt;
           remove self;
           print "Scagli l'ampolla contro ", (the) tgt, "! ";
           t_attacked = 1;
           if (MonsterSave(tgt, DES, 8 + AbilMod(DES) + ProfBonus(), 0)) { print "Si scansa e l'ampolla si infrange contro il muro.^"; return; }
           tgt.mcond = tgt.mcond | MC_INFIAMMATO;
           print "Prende fuoco! ";
           DamageMonster(tgt, random(4), DT_FUOCO, 0); new_line;
       ];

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
               if (PlayerSave(COS, 12, 0, DT_VELENO)) { print "Resisti alla nausea. "; PlayerTakeDamage(Roll(2, 6) / 2, DT_VELENO); }
               else {
                   PlayerTakeDamage(Roll(2, 6), DT_VELENO);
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

[ AddToInitiative m  i;
    if (init_count >= 12) return;
    for (i = init_count : i > cur_turn + 1 : i--) { init_list-->i = init_list-->(i-1); init_vals-->i = init_vals-->(i-1); }
    init_list-->(cur_turn + 1) = m; init_vals-->(cur_turn + 1) = 0;
    init_count++;
];

[ KillQuiet m;
    m.mhp = 0;
    give m ~ostile ~animate morto container open;
    m.mcond = 0;
];

! --- Bottino dei nemici ---------------------------------------------
Class Monete
  with name 'monete' 'moneta' 'oro' 'manciata',
       valore 1,
       description [; "Una manciata di monete: ", self.valore, " mo."; ],
       before [; Take: remove self; p_gold = p_gold + self.valore; "Intaschi ", self.valore, " monete d'oro."; ]
  has  female pluralname;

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

[ Victory;
    print "^^Risali le scale, attraversi la navata silenziosa e il cortile, e scendi lungo il sentiero verso
           Pietrabianca. All'alba le campane del villaggio suonano a festa: la Reliquia è tornata, e la notte
           di Fratello Malvo è finita per sempre.^^";
    print "Il viaggio di "; PrintPCName(); print ", ", (PrintSpeciesName) p_species, " ", (PrintClassName) p_class,
          " di ", p_level, "° livello, si chiude con ", p_trionfi, " traguardi raggiunti e ", p_gold, " monete d'oro.^";
    deadflag = 2;
];
