(() => {
  const COMPILER = 'pspsnc_1.2.7503.0';
  const csrf = () => (document.cookie.match(/csrftoken=([^;]+)/) || [])[1];
  const post = (url, body) => fetch(url, {
    method: 'POST',
    headers: Object.assign({'Content-Type': 'application/json'}, csrf() ? {'X-CSRFToken': csrf()} : {}),
    body: JSON.stringify(body),
  }).then(r => r.json());

  window.ccInit = async () => {
    if (window.ccSlug) return window.ccSlug;
    const s = await post('/api/scratch', {
      compiler: COMPILER, compiler_flags: '-O2', platform: 'psp', diff_label: 'f',
      target_asm: 'glabel f\njr $ra\nnop\n', context: '', source_code: 'void f(void){}',
    });
    window.ccSlug = s.slug;
    return s.slug;
  };

  window.ccCompile = async (src, flags = '-O2 -Xc=cp') => {
    const j = await post('/api/scratch/' + (await window.ccInit()) + '/compile',
      {compiler: COMPILER, compiler_flags: flags, source_code: src, context: '', diff_flags: []});
    if (!j.diff_output) return {error: (j.compiler_output || JSON.stringify(j)).slice(0, 1500)};
    if (!j.diff_output.rows.some(r => r.current)) return {error: (j.compiler_output || 'no output').slice(0, 1500)};
    const lines = [];
    for (const r of j.diff_output.rows) {
      if (!r.current) continue;
      const t = r.current.text.map(x => x.text).join('');
      const m = t.match(/^[>|<\s]*\s*[0-9a-f]+:\s+(.*)$/);
      if (m) lines.push(m[1].replace(/\s*~>\s*$/, '').replace(/^~>\s*/, '').trim());
    }
    return {lines, warnings: j.compiler_output || ''};
  };

  const num = s => {
    s = s.trim();
    const neg = s.startsWith('-'); if (neg) s = s.slice(1);
    let v = s.startsWith('0x') ? parseInt(s, 16) : parseInt(s, 10);
    return (neg ? -v : v);
  };
  const hx = v => (v < 0 ? '-0x' + (-v).toString(16) : '0x' + v.toString(16));
  const BR = new Set(['beq','bne','beql','bnel','blez','bgtz','bltz','bgez','blezl','bgtzl','bltzl','bgezl','bltzal','bgezal','bc1t','bc1f','bc1tl','bc1fl','b','beqz','bnez','beqzl','bnezl','bal']);
  window.ccNorm = (line, isTarget) => {
    line = line.replace(/\/\*.*?\*\//g, '').trim()
      .replace(/\((0x[0-9A-Fa-f]+)\s*&\s*0xFFFF\)/g, (_, v) => '0x' + (parseInt(v, 16) & 0xffff).toString(16));
    line = line.replace(/%(hi|lo)\(D_([0-9A-Fa-f]+)(?:\s*\+\s*(0x[0-9A-Fa-f]+))?\)/g, (m, k, a, off) => {
      const v = parseInt(a, 16) + (off ? parseInt(off, 16) : 0);
      if (v >= 0x08000000) return m;
      if (k === 'hi') return '0x' + ((v + 0x8000) >>> 16).toString(16);
      const lo = v & 0xffff; return lo >= 0x8000 ? '-0x' + (0x10000 - lo).toString(16) : '0x' + lo.toString(16);
    });
    let [mn, ...rest] = line.split(/\s+/);
    let ops = rest.join('').split(',').filter(x => x.length);
    ops = ops.map(o => o.replace(/\$/g, '').replace(/^\(?(0x[0-9a-fA-F]+)\s*>>\s*16\)?$/, (_, v) => hx(parseInt(v, 16) >>> 16)));
    let tgt = null;
    if (BR.has(mn) && ops.length && /^[0-9a-f]+$/.test(ops[ops.length - 1])) tgt = 'L' + parseInt(ops.pop(), 16).toString(16);
    ops = ops.map(o => {
      const m = o.match(/^(-?(?:0x[0-9a-fA-F]+|\d+))(\(.*\))?$/);
      return m ? hx(num(m[1])) + (m[2] || '') : o;
    });
    if (tgt) ops.push(tgt);
    if (mn === 'li') { const v = num(ops[1]); mn = v < 0 ? 'addiu' : 'ori'; ops = [ops[0], 'zero', hx(v)]; }
    if (mn === 'move') { mn = 'or'; ops = [ops[0], ops[1], 'zero']; }
    if (mn === 'beqz' || mn === 'beqzl') { mn = mn === 'beqz' ? 'beq' : 'beql'; ops = [ops[0], 'zero', ops[1]]; }
    if (mn === 'bnez' || mn === 'bnezl') { mn = mn === 'bnez' ? 'bne' : 'bnel'; ops = [ops[0], 'zero', ops[1]]; }
    if (mn === 'b') { mn = 'beq'; ops = ['zero', 'zero', ops[0]]; }
    if (mn === 'negu') { mn = 'subu'; ops = [ops[0], 'zero', ops[1]]; }
    if (mn === 'not') { mn = 'nor'; ops = [ops[0], ops[1], 'zero']; }
    if (mn === 'nop') ops = [];
    return mn + (ops.length ? ' ' + ops.join(',') : '');
  };

  window.ccMatch = async (target, srcs, flags = '-O2 -Xc=cp') => {
    const want = target.map(l => window.ccNorm(l, true));
    const out = [];
    for (const src of (Array.isArray(srcs) ? srcs : [srcs])) {
      const r = await window.ccCompile(src, flags);
      if (r.error) { out.push({error: r.error}); continue; }
      const got = r.lines.map(l => window.ccNorm(l, false));
      const n = Math.max(want.length, got.length);
      const diffs = [];
      for (let i = 0; i < n; i++) if (want[i] !== got[i]) diffs.push((i * 4).toString(16) + ': want ' + (want[i] || '-') + ' | got ' + (got[i] || '-'));
      out.push({match: diffs.length === 0, mismatches: diffs.length, sizes: [want.length, got.length], first: diffs.slice(0, 8)});
    }
    return out;
  };
  return 'harness ready';
})();
