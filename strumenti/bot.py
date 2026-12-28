#!/usr/bin/env python3
"""Bot di playtest: gioca Le Segrete di Rocca Corvina con una classe data."""
import subprocess, select, sys, time, os, re

GAME = os.environ.get('ROCCA_ULX', os.path.join(os.path.dirname(__file__), '..', 'rocca.ulx'))
TERP = os.environ.get('GLULXE', 'glulxe')  # glulxe compilato con cheapglk

class Game:
    def __init__(self, seed, log):
        self.p = subprocess.Popen([TERP, '-u', '-q', '--rngseed', str(seed), GAME],
                                  stdin=subprocess.PIPE, stdout=subprocess.PIPE, bufsize=0)
        self.log = log
        self.out = self.read()

    def read(self, timeout=0.6):
        buf = b''
        while True:
            r, _, _ = select.select([self.p.stdout], [], [], timeout)
            if not r:
                break
            ch = os.read(self.p.stdout.fileno(), 65536)
            if not ch:
                break
            buf += ch
            if buf.rstrip().endswith(b'>'):
                timeout = 0.15
        s = buf.decode('utf-8', 'replace')
        self.log.write(s)
        return s

    def cmd(self, c):
        out = self._cmd(c)
        while self.alive() and self.out.endswith('> ') and 'RICOMINCIA' not in self.out:
            self.log.write('[menu->1]\n')
            self.p.stdin.write(b'1\n'); self.p.stdin.flush(); self.out = self.read()
        return self.out

    def cmd_quiet(self, c):
        return self._cmd(c)

    def _cmd(self, c):
        self.log.write('[' + c + ']\n')
        self.p.stdin.write((c + '\n').encode('utf-8'))
        self.p.stdin.flush()
        self.out = self.read()
        return self.out

    def alive(self):
        return self.p.poll() is None

COMBAT_CMDS = {
    1: ['ira', 'attacca'],
    2: ['lancia benedizione', 'lancia dardo tracciante', 'attacca'],
    3: ['attacca'],
    4: ['attacca'],
    5: ['lancia dardo incantato', 'lancia dardo di fuoco'],
    6: ['attacca'],
    7: ['crea cannone', 'attacca'],
    8: ['lancia marchio del cacciatore', 'attacca'],
    9: ['lancia sortilegio', 'lancia deflagrazione occulta'],
    10: ['attacca'],
}

def used_potions(used):
    return len([u for u in used if u.startswith('pot')])

def in_combat(text):
    i = text.rfind('è il tuo turno')
    j = text.rfind('combattimento è finito')
    return i > j

def hp_of(text):
    m = re.findall(r'PF (\d+)/(\d+)', text)
    return (int(m[-1][0]), int(m[-1][1])) if m else (99, 99)

def fight(g, cls, maxturns=60):
    used = set()
    acc = g.out
    for _ in range(maxturns):
        t = g.out
        acc = acc[-3000:]
        if 'sì/no' in t[-200:]:
            g.cmd('si'); acc += g.out; continue
        if not g.alive() or 'avventura finisce' in t or 'eroe è caduto' in t:
            return False
        if 'Ti resta l\'azione bonus' in t[-300:]:
            hp, mx = hp_of(t)
            if hp < mx // 2 and 'pozione' not in used:
                used.add('pozione'); g.cmd('bevi pozione di guarigione'); acc += g.out; continue
            if cls == 7 and 'spara' not in used:
                g.cmd('spara'); used.add('spara'); acc += g.out; continue
            if cls == 10:
                g.cmd('assalto'); acc += g.out
                if "Ti resta l'azione bonus" not in g.out[-300:]: continue
            g.cmd('passa'); acc += g.out; continue
        if not in_combat(acc):
            return True
        hp, mx = hp_of(t)
        if hp <= mx * 2 // 5 and used_potions(used) < 3 and 'pozione' in g.cmd_quiet('inventario'):
            used.add('pot%d' % used_potions(used)); g.cmd('bevi pozione'); acc += g.out
            if 'Ti resta' not in g.out and 'Hai già' not in g.out: continue
        if hp <= mx // 3 and 'cura' not in used:
            used.add('cura')
            if cls == 3: g.cmd('recupera energie'); acc += g.out; continue
            if cls == 2: g.cmd('lancia cura ferite'); acc += g.out; continue
            if cls == 6: g.cmd('imponi le mani'); acc += g.out; continue
        cmds = COMBAT_CMDS[cls]
        c = None
        for x in cmds:
            if x not in used and x != cmds[-1]:
                c = x; used.add(x); break
        if c is None: c = cmds[-1]
        if cls == 5 and 'Non hai slot' in t[-300:]:
            c = 'lancia dardo di fuoco'
        if cls == 7 and 'cannone' in c and 'spara' not in used:
            pass
        g.cmd(c); acc += g.out
        if 'esaurito il movimento' in g.out:
            g.cmd('scatta'); acc += g.out
            if 'Ti resta' in g.out or 'Hai già usato' in g.out: g.cmd('passa'); acc += g.out
        if 'Non hai slot' in g.out or 'Non c\'è nessun bersaglio' in g.out or 'Non conosci' in g.out:
            g.cmd(cmds[-1])
    return True

def play(cls, seed, quick='1', species='3'):
    cartella = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'log')
    os.makedirs(cartella, exist_ok=True)
    log = open(os.path.join(cartella, f'play_{cls}_{seed}.txt'), 'w')
    g = Game(seed, log)
    for c in ['Eroe', species, str(cls)]:
        g._cmd(c)
    g.cmd(quick)
    steps = ['n', 'FIGHT', 'e', 'intimidisci goblin grasso', 'FIGHT', 'n', 'FIGHT', 'prendi chiave', 'prendi borsa',
             'prendi martello', 's', 'w', 'w', 'raccogli erbe', 'esamina pozzo', 'scendi nel pozzo', 'e',
             'n', 'leggi iscrizione', 'premi statua del santo', 'premi statua della santa',
             'premi statua del monaco', 'sblocca porta con chiave', 'apri porta', 'e',
             'apri armadio', 'prendi tutto dall\'armadio', 'leggi diario', 'riposo lungo', 'lancia armatura magica' if cls == 5 else 'scheda', 'w', 'giu',
             'accendi fiaccola', 'guarda', 'lancia benedizione' if cls in (2, 6) else 'aspetta', 'aspetta', 'FIGHT', 'riposa', 'n', 'cerca trappole', 'disinnesca',
             'n', 'e', 'leggi diario', 'prendi tutto', 'w', 'n', 'FIGHT', 'prendi reliquia']
    if cls == 5: steps.insert(0, 'lancia armatura magica')
    for s in steps:
        if not g.alive() or 'RICOMINCIA' in g.out: break
        if s == 'FIGHT':
            if in_combat(g.out) or 'sì/no' in g.out[-200:]:
                ok = fight(g, cls)
                if not ok: break
            hp, mx = hp_of(g.cmd('scheda'))
            if hp < mx * 7 // 10: g.cmd('riposa')
            continue
        if s == 'e' and 'chiusa a chiave' in g.out:
            for k in range(4):
                g.cmd('scassina porta' if cls == 4 or cls == 7 else 'sfonda porta')
                if 'cede' in g.out: break
        g.cmd(s)
        while 'sì/no' in g.out[-200:] and g.alive():
            g.cmd('no')
        if in_combat(g.out):
            if not fight(g, cls): break
    res = 'VITTORIA' if 'campane del villaggio' in open(log.name).read() else 'FINE'
    if g.alive(): g.p.kill()
    log.close()
    txt = open(log.name).read()
    m = re.findall(r'SALI AL (\d)', txt)
    return res, m, hp_of(txt)

if __name__ == '__main__':
    os.makedirs('/home/claude/game/logs', exist_ok=True)
    cls = int(sys.argv[1]); seed = int(sys.argv[2])
    sp = sys.argv[3] if len(sys.argv) > 3 else '3'
    print(cls, seed, play(cls, seed, species=sp))
