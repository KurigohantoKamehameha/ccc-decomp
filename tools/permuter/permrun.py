#!/usr/bin/env python3
import argparse
import glob
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FAST = os.path.join(ROOT, 'tools', 'permuter', 'linux', 'compile_fast.sh')
PERM = os.environ.get('CCC_PERMUTER', os.path.expanduser('~/ccc/permuter/permuter.py'))
PERM_PY = os.environ.get('CCC_PERM_PY', '/usr/bin/python3')
MODES = {'': '-O2', 'C': '-O2', 'CPP': '-O2 CPP', 'XC': '-O2 -Xc=cp'}


def log(msg):
    print(time.strftime('%H:%M:%S'), msg, flush=True)


def matched_names():
    asm = open(os.path.join(ROOT, 'asm', '0.s')).read()
    a2n = {}
    for m in re.finditer(r'^glabel (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8})', asm, re.M):
        a2n[m.group(2)] = m.group(1)
    names = set()
    for line in open(os.path.join(ROOT, 'symbols', 'matches.tsv')):
        p = line.split('\t')
        if len(p) > 1 and p[1] in a2n:
            names.add(a2n[p[1]])
    return names, asm


N32 = {'a4': '8', 'a5': '9', 'a6': '10', 'a7': '11', 't0': '12', 't1': '13', 't2': '14', 't3': '15'}


def numeric_regs(text):
    return re.sub(r'\$(a[4-7]|t[0-3])\b', lambda m: '$' + N32[m.group(1)], text)


def target_s(fn, asm):
    m = re.search(r'^glabel %s\n(.*?)^endlabel %s' % (re.escape(fn), re.escape(fn)), asm, re.M | re.S)
    if not m:
        return None
    body = []
    for l in m.group(1).split('\n'):
        l = re.sub(r'/\*.*?\*/', '', l).rstrip()
        if l.strip():
            body.append(numeric_regs(re.sub(r'\s*(jlabel|alabel)\s+(\S+)', r'\2:', l)))
    return ('.set noreorder\n.set noat\n.text\n.globl %s\n.type %s, @function\n%s:\n%s\n.size %s, . - %s\n'
            % (fn, fn, fn, '\n'.join(body), fn, fn))


def to_plain_c(s):
    s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    s = re.sub(r'//[^\n]*', '', s)
    while 'extern "C" {' in s:
        i = s.index('extern "C" {')
        s = s[:i] + s[i + len('extern "C" {'):]
        j = s.rstrip().rfind('}')
        s = s[:j] + s[j + 1:]
    s = s.replace('extern "C" ', 'extern ')
    if re.search(r'\b(template|class|operator|virtual|new|delete|this|public|private)\b|::', s):
        return None
    names = [n for n in re.findall(r'\bstruct (\w+) \{', s) if not re.search(r'typedef struct %s \{' % n, s)]
    s = ''.join('typedef struct %s %s;\n' % (n, n) for n in dict.fromkeys(names)) + s
    if 'typedef unsigned char bool;' not in s:
        s = re.sub(r'\bbool\b', 'int', s).replace('true', '1').replace('false', '0')
    return s


def write_job(jobs, fn, src, flags, start, asm):
    t = target_s(fn, asm)
    c = to_plain_c(src)
    if not t or c is None:
        return False
    d = os.path.join(jobs, fn)
    if os.path.isdir(d):
        shutil.rmtree(d)
    os.makedirs(d)
    open(os.path.join(d, 'target.s'), 'w').write(t)
    open(os.path.join(d, 'base.c'), 'w').write(c)
    open(os.path.join(d, 'flags.txt'), 'w').write(flags + '\n')
    open(os.path.join(d, 'settings.toml'), 'w').write(
        'func_name = "%s"\ncompiler_type = "base"\nobjdump_command = "mips-linux-gnu-objdump -drz -m mips:4000"\n' % fn)
    rows = [l for l in read_index(jobs) if l[0] != fn] + [(fn, start, flags)]
    with open(os.path.join(jobs, 'index.txt'), 'w') as fh:
        for f, s, fl in sorted(rows, key=lambda r: r[1]):
            fh.write('%s %d 0 %s\n' % (f, s, fl))
    return True


def read_index(jobs):
    p = os.path.join(jobs, 'index.txt')
    rows = []
    if os.path.exists(p):
        for line in open(p):
            x = line.split()
            if len(x) >= 2:
                rows.append((x[0], int(x[1]), ' '.join(x[3:]) or '-O2'))
    return rows


def cmd_add(a):
    names, asm = matched_names()
    text = open(a.batch).read()
    parts = re.split(r'^//== (\S+)(?: (.*))?$', text, flags=re.M)
    common = parts[0]
    os.makedirs(a.jobs, exist_ok=True)
    for i in range(1, len(parts), 3):
        fn, mode, body = parts[i], (parts[i + 1] or '').strip(), parts[i + 2]
        if fn in names:
            log('%s is matched already, skipped' % fn)
            continue
        src = re.sub(r'<<<(.*?)\|\|\|.*?>>>', r'\1', common + body, flags=re.S)
        src = re.sub(r'<<<(.*?)>>>', r'\1', src, flags=re.S)
        ok = write_job(a.jobs, fn, src, MODES.get(mode, '-O2'), a.start, asm)
        log('%s %s' % (fn, 'added' if ok else 'skipped (C++ only or no asm)'))


def best_output(d):
    best = None
    for o in glob.glob(os.path.join(d, 'output-*')):
        m = re.match(r'output-(\d+)-(\d+)$', os.path.basename(o))
        if m and os.path.exists(os.path.join(o, 'source.c')):
            k = (int(m.group(1)), -os.path.getmtime(o))
            if best is None or k < best[0]:
                best = (k, o)
    return (best[0][0], best[1]) if best else (None, None)


def prepare(d):
    shutil.copy(FAST, os.path.join(d, 'compile.sh'))
    os.chmod(os.path.join(d, 'compile.sh'), 0o755)
    tgt = os.path.join(d, 'target.o')
    ts = os.path.join(d, 'target.s')
    text = open(ts).read()
    fixed = numeric_regs(text)
    if fixed != text:
        open(ts, 'w').write(fixed)
        if os.path.exists(tgt):
            os.remove(tgt)
    if not os.path.exists(tgt):
        subprocess.run(['mips-linux-gnu-as', '-EL', '-mips2', '-32', '-o', tgt, os.path.join(d, 'target.s')], check=True)
    sc, o = best_output(d)
    if o and sc > 0:
        if not os.path.exists(os.path.join(d, 'base.orig.c')):
            shutil.copy(os.path.join(d, 'base.c'), os.path.join(d, 'base.orig.c'))
        shutil.copy(os.path.join(o, 'source.c'), os.path.join(d, 'base.c'))
    for x in glob.glob(os.path.join(d, 'output-*')):
        shutil.rmtree(x, ignore_errors=True)


def base_score(d):
    try:
        s = open(os.path.join(d, 'perm.log')).read()
        m = re.search(r'base score = (\d+)', s) or re.search(r'\(\d+ vs (\d+)\)', s)
        return int(m.group(1)) if m else None
    except OSError:
        return None


def verify(fn, d, acc, bt_id):
    sc, o = best_output(d)
    if sc != 0:
        return False
    fl = open(os.path.join(d, 'flags.txt')).read().split()
    mode = ' CPP' if 'CPP' in fl else ' XC' if '-Xc=cp' in fl else ''
    path = os.path.join(d, 'verify.c')
    open(path, 'w').write('//== %s%s\n%s' % (fn, mode, open(os.path.join(o, 'source.c')).read()))
    env = dict(os.environ, BT_ID=str(bt_id), BT_ACC=acc)
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'bt.py'), path], cwd=ROOT, env=env,
                       capture_output=True, text=True)
    return '  OK ' in r.stdout


def stop(p):
    try:
        os.killpg(p.pid, signal.SIGINT)
        p.wait(10)
    except (ProcessLookupError, subprocess.TimeoutExpired):
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        p.wait()


def cmd_run(a):
    names, _ = matched_names()
    jobs = os.path.realpath(a.jobs)
    acc = os.path.realpath(a.acc)
    os.makedirs(acc, exist_ok=True)
    state_p = os.path.join(jobs, 'permrun.json')
    state = json.load(open(state_p)) if os.path.exists(state_p) else {}
    queue = []
    for fn, start, fl in read_index(jobs):
        d = os.path.join(jobs, fn)
        st = state.get(fn, {})
        if fn in names or start > a.max_start or not os.path.exists(os.path.join(d, 'target.s')):
            continue
        if st.get('result') == 'match' or (st.get('result') and not a.again):
            continue
        queue.append((fn, st.get('branch', False)))
    if a.only:
        queue = [q for q in queue if q[0] in a.only.split(',')]
    log('%d jobs queued, %d at once, stall %ds, limit %ds' % (len(queue), a.n, a.stall, a.limit))
    env = dict(os.environ, CCC_SNC=os.environ.get('CCC_SNC', os.path.expanduser('~/ccc/snc')),
               CCC_WIBO=os.environ.get('CCC_WIBO', os.path.expanduser('~/ccc/wibo')))
    running = {}

    def save():
        json.dump(state, open(state_p, 'w'), indent=1, sort_keys=True)

    ctl = os.path.join(jobs, 'permrun.n')
    try:
        loop(a, jobs, acc, queue, running, state, save, ctl, env)
    except KeyboardInterrupt:
        for fn, r in running.items():
            stop(r['p'])
            st = state.setdefault(fn, {})
            st['best'] = r['best']
        save()
        log('interrupted; %d running jobs stopped' % len(running))
        return
    log('done: %d verified matches in %s' % (sum(1 for s in state.values() if s.get('result') == 'match'), acc))


def loop(a, jobs, acc, queue, running, state, save, ctl, env):
    while queue or running:
        try:
            n = int(open(ctl).read().split()[0])
            if n != a.n:
                log('concurrency %d -> %d' % (a.n, n))
                a.n = n
        except (OSError, ValueError, IndexError):
            pass
        while queue and len(running) < a.n:
            fn, branch = queue.pop(0)
            d = os.path.join(jobs, fn)
            try:
                prepare(d)
            except (OSError, subprocess.CalledProcessError) as e:
                state.setdefault(fn, {})['result'] = 'setup'
                log('%s: setup failed (%s)' % (fn, e))
                save()
                continue
            cmd = ['nice', '-n', str(a.nice), PERM_PY, PERM, d, '--stop-on-zero', '--best-only', '--quiet', '-j1']
            if branch:
                cmd.append('--no-ignore-branch-targets')
            p = subprocess.Popen(cmd, stdout=open(os.path.join(d, 'perm.log'), 'w'), stderr=subprocess.STDOUT,
                                 env=env, start_new_session=True)
            now = time.time()
            running[fn] = {'p': p, 't0': now, 'tb': now, 'best': None, 'branch': branch}
        time.sleep(a.poll)
        for fn in list(running):
            r = running[fn]
            d = os.path.join(jobs, fn)
            if r['best'] is None:
                r['best'] = base_score(d)
                r['base'] = r['best']
            sc, _ = best_output(d)
            if sc is not None and (r['best'] is None or sc < r['best']):
                r['best'], r['tb'] = sc, time.time()
            now = time.time()
            done = r['p'].poll() is not None
            killed = False
            if not done and (now - r['tb'] > a.stall or now - r['t0'] > a.limit):
                stop(r['p'])
                done = killed = True
            if not done:
                continue
            del running[fn]
            st = state.setdefault(fn, {})
            st.update(base=r.get('base'), best=r['best'], secs=int(now - r['t0']) + st.get('secs', 0))
            if r['best'] == 0:
                if verify(fn, d, acc, a.bt_id):
                    st['result'] = 'match'
                    log('MATCH %s (verified, saved to %s)' % (fn, acc))
                elif not r['branch']:
                    st['branch'] = True
                    for o in glob.glob(os.path.join(d, 'output-0-*')):
                        shutil.rmtree(o, ignore_errors=True)
                    queue.insert(0, (fn, True))
                    log('%s: zero only with branch targets ignored, retrying with them' % fn)
                    save()
                    continue
                else:
                    st['result'] = 'false0'
                    log('%s: zero did not verify' % fn)
            else:
                st['result'] = 'stalled' if killed else 'error' if r['best'] is None else 'exit%s' % r['p'].returncode
                log('%s: %s -> %s after %ds' % (fn, r.get('base'), r['best'], int(now - r['t0'])))
            save()


def main():
    ap = argparse.ArgumentParser(description='Run decomp-permuter jobs with stall detection and verification')
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('jobs')
    r.add_argument('-n', type=int, default=max(1, (os.cpu_count() or 2) - 1))
    r.add_argument('--max-start', type=int, default=5)
    r.add_argument('--stall', type=int, default=600)
    r.add_argument('--limit', type=int, default=3600)
    r.add_argument('--acc', default=os.path.join(ROOT, 'build', 'permacc'))
    r.add_argument('--bt-id', type=int, default=9)
    r.add_argument('--nice', type=int, default=10)
    r.add_argument('--poll', type=int, default=5)
    r.add_argument('--again', action='store_true')
    r.add_argument('--only')
    ad = sub.add_parser('add')
    ad.add_argument('batch')
    ad.add_argument('jobs')
    ad.add_argument('--start', type=int, default=1)
    a = ap.parse_args()
    {'run': cmd_run, 'add': cmd_add}[a.cmd](a)


if __name__ == '__main__':
    main()
