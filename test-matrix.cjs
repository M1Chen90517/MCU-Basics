const assert=require('node:assert/strict');
const scan=require('./matrix');
assert.deepEqual(scan([0,1,7])[1].paths[1],['C1','R0','C0','R1']);
assert.deepEqual(scan([0,1,8,9,16])[0].extra,[7,14]);
let cases=0;
for(let a=0;a<6;a++)for(let b=a+1;b<7;b++)
for(let r=0;r<2;r++)for(let s=r+1;s<3;s++){
 const block=[7*r+a,7*s+a,7*r+b,7*s+b];
 for(let m=0;m<16;m++){
   const keys=block.filter((_,k)=>m>>k&1);
   for(const iso of [true,false]){
     const got=scan(keys,iso);
     const expected=keys.length===3&&!iso?block:keys;
     for(let c=0;c<7;c++){
       const code=[2,1,0].map(j=>expected.includes(j*7+c)?0:1).join('');
       assert.equal(got[c].bits,code);
     }
     cases++;
   }
 }
}
assert.throws(()=>scan([21]));
assert.ok(scan(Array.from({length:21},(_,i)=>i)).every(r=>r.bits==='000'));
console.log('PASS',cases,'rectangle scans, chained path and full matrix');
