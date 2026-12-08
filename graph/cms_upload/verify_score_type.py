# Checks that every GroupMin regex in score_type.txt matches exactly the intended tests in tests.zip
# (the intended set comes from TPS's tests/mapping, i.e. gen/data with @include).
import json, re, zipfile, os, sys
here = os.path.dirname(os.path.abspath(__file__))
groups = json.load(open(os.path.join(here, 'score_type.txt')))
names = zipfile.ZipFile(os.path.join(here, 'tests.zip')).namelist()
ins = sorted(n[:-3] for n in names if n.endswith('.in'))
outs = sorted(n[:-4] for n in names if n.endswith('.out'))
assert ins == outs, 'every .in needs a matching .out'
assert len(names) == 2 * len(ins), 'unexpected files in zip'
order = ['samples', 'sub1', 'sub2', 'sub3', 'sub4', 'full']
expected = {s: set() for s in order}
for line in open(os.path.join(here, '../tests/mapping')):
    s, t = line.split()
    expected[s].add(t)
subtasks = json.load(open(os.path.join(here, '../subtasks.json')))['subtasks']
ok = True
total = 0
for (score, rx), s in zip(groups, order):
    got = {t for t in ins if re.match(rx, t)}  # CMS uses re.match
    total += score
    good = got == expected[s] and score == subtasks[s]['score']
    ok &= good
    print(f"{s:8s} score={score:3d} regex={rx:22s} matches {len(got):3d} tests  {'OK' if good else 'MISMATCH'}")
print('total score', total, 'tests in zip', len(ins))
ok &= total == 100 and set(ins) == set().union(*expected.values())
sys.exit(0 if ok else 1)
