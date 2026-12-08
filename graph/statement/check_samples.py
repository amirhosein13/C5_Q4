# Verifies that the sample blocks in the statements equal the sample test files exactly.
import sys, os
here = os.path.dirname(os.path.abspath(__file__))
def blocks(path):
    res, cur, inb = [], [], False
    for line in open(path, encoding='utf-8'):
        if line.startswith('```'):
            if inb: res.append(''.join(cur)); cur = []
            inb = not inb
        elif inb: cur.append(line)
    return res
tin = open(os.path.join(here, '../tests/00-01.in')).read()
tout = ''.join(open(os.path.join(here, '../tests/00-01.out')).readlines()[2:])  # drop grader secret + OK lines
pub_in = open(os.path.join(here, '../public/examples/01.in')).read()
pub_out = open(os.path.join(here, '../public/examples/01.out')).read()
ok = True
for lang in ['fa', 'en']:
    b = blocks(os.path.join(here, f'statement-{lang}.md'))
    good = tin in b and tout in b and pub_in == tin and pub_out == tout
    print(lang, 'OK' if good else 'MISMATCH'); ok &= good
sys.exit(0 if ok else 1)
