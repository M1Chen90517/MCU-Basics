const frame=require('./model'),assert=require('node:assert/strict')
for(let m=0;m<5;m++)for(let p=0;p<8;p++){
  for(let j=0;j<8;j++){
    const lit=[j===p,j===7-p,j===p||j===7-p,(j+p)%2===1,j<=p][m]
    assert.equal((frame(m,p)>>j)&1,+lit)
  }
}
console.log('PASS 320 LED states (JS model)')
