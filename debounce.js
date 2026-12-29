'use strict';
// A row represents the values visible at P1 immediately before ++ticks in main.c.
function simulate(inputs, frameFn) {
  let stable=31,last=31,repeats=0,mode=0,ticks=0,phase=0;
  return inputs.map((keys,i)=>{
    if(!Number.isInteger(keys)||keys<0||keys>31)throw RangeError('需要五位端口值');
    repeats=keys===last ? Math.min(3,repeats+1) : 1;
    last=keys;
    let event='waiting';
    if(repeats===3){
      event='hold';
      if(stable!==keys){
        stable=keys;
        const next=[30,29,27,23,15].indexOf(keys);
        if(next>=0){mode=next;phase=ticks=0;event='accept'}
        else event=keys===31?'released':'multiple';
      }
    }
    const p1=(~frameFn(mode,phase))&255;
    const result={ms:(i+1)*10,keys,repeats,stable,event,mode,phase,p1};
    if(++ticks===20){ticks=0;phase=(phase+1)%8}
    return result;
  });
}
if(typeof module!=='undefined')module.exports=simulate;
