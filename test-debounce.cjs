const sim=require('./debounce.js'),frame=require('./model.js'),assert=require('node:assert/strict');
const run=keys=>sim(keys,frame);
const valid=[30,29,27,23,15],first=[0xfe,0x7f,0x7e,0x55,0xfe];
for(let prior=0;prior<32;prior++)for(let next=0;next<32;next++){
  const rows=run([prior,prior,prior,next,next,next,next]);
  const [a,b,c,d,e,f,g]=rows;
  assert.equal(a.stable,31);assert.equal(b.stable,31);
  assert.equal(c.stable,prior);assert.equal(d.stable,prior);
  assert.equal(e.stable,prior);assert.equal(f.stable,next);
  assert.equal(f.event==='accept',prior!==next && valid.includes(next));
  assert.equal(g.event,'hold');
  const expected=valid.includes(next)?valid.indexOf(next):Math.max(0,valid.indexOf(prior));
  assert.equal(f.mode,expected);assert.equal(f.p1,first[expected]);
}
const bounce=run([31,29,31,29,29,31,29,29,29,29,31,31,31]);
assert.deepEqual(bounce.filter(r=>r.event==='accept').map(r=>r.ms),[90]);
assert.equal(bounce.at(-1).event,'released');
const held=run(Array(166).fill(23));
assert.equal(held.filter(r=>r.event==='accept').length,1);
assert.equal(held[21].phase,0);assert.equal(held[22].phase,1);
assert.equal(held[162].phase,0);
assert.throws(()=>run([32]));assert.throws(()=>run([-1]));
console.log('PASS | 1024 pairs, bounce, release, held key, 8-frame wrap');
