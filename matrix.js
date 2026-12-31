'use strict';
// 从被拉低的列开始，沿每个闭合触点传播低电平，保留首条路径。
function scan(keys, isolated=false){
  if(keys.some(k=>!Number.isInteger(k)||k<0||k>=21))throw RangeError('按键必须在 0–20 之间');
  const links=Array.from({length:10},()=>[]);
  const pressed=new Set(keys);
  for(const i of pressed){
    const c=i%7,r=7+Math.floor(i/7);
    links[c].push(r);
    if(!isolated)links[r].push(c);
  }
  return Array.from({length:7},(_,col)=>{
    const route=[];route[col]=['C'+col];
    const queue=[col];
    for(const node of queue){
      for(const next of links[node]){
        if(route[next])continue;
        route[next]=route[node].concat(next<7?'C'+next:'R'+(next-7));
        queue.push(next);
      }
    }
    const real=[],extra=[],paths=[];
    let bits='';
    for(let j=0;j<3;j++){
      const i=col+j*7;
      paths.push(route[7+j]);
      bits=(route[7+j]?'0':'1')+bits;
      if(pressed.has(i))real.push(i);
      else if(route[7+j])extra.push(i);
    }
    return {bits,real,extra,paths};
  });
}
if(typeof module!=='undefined')module.exports=scan;
