import subprocess,select,os,sys,re
TERP=os.environ.get('GLULXE','glulxe')  # glulxe compilato con cheapglk
class Gioco:
    def __init__(s, game, seed):
        s.p=subprocess.Popen([TERP,'-u','-q','--rngseed',str(seed),game],stdin=subprocess.PIPE,stdout=subprocess.PIPE,bufsize=0)
        s.log=[]; s.ultimo=s.rd(); s.log.append(s.ultimo)
    def rd(s,t=0.5):
        b=b''
        while True:
            r,_,_=select.select([s.p.stdout],[],[],t)
            if not r: break
            c=os.read(s.p.stdout.fileno(),65536)
            if not c: break
            b+=c
        return b.decode('utf-8','replace')
    def cmd(s,c):
        s.p.stdin.write((c+'\n').encode()); s.p.stdin.flush()
        o=s.rd(); s.log.append(c+'\n'+o)
        while re.search(r'\(sì/no\)\]\s*$|SI o NO\.>\s*$', o):
            s.p.stdin.write(b'no\n'); s.p.stdin.flush(); o=s.rd(); s.log.append('no\n'+o)
            s.ultimo=o
        s.ultimo=o
        return o
    def combatti(s, bersaglio, max=12):
        for i in range(max):
            o=s.cmd('attacca '+bersaglio)
            if "Ti resta l'azione bonus" in o: o=o+s.cmd('passa')
            if 'combattimento è finito' in o or 'Non c\'è più bisogno' in o or 'non è qui' in o.lower() or 'SEI MORTO' in o.upper(): break
