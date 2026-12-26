function frame(mode,p){
  const a=1<<p,b=128>>p
  return [a,b,a|b,p%2?85:170,(2<<p)-1][mode]
}
if(typeof module!=='undefined')module.exports=frame
