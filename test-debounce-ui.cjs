const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
const html=fs.readFileSync(require('node:path').join(__dirname,'debounce.html'),'utf8');
const els={}, buttons=Array.from({length:5},()=>({setAttribute(){}}));
for(const [,id] of html.matchAll(/id="(\w+)"/g))
  els[id]={getBoundingClientRect:()=>({left:0}),querySelector:()=>({focus(){},getBoundingClientRect:()=>({left:100})})};
vm.runInNewContext(html.match(/<script>([\s\S]*?)<\/script>/)[1],{
  document:{getElementById:id=>els[id],querySelectorAll:()=>buttons},
  frame:require('./model.js'),simulate:require('./debounce.js')
});
assert.equal(els.grid.innerHTML.match(/data-bit/g).length,80);
assert.equal(els.led.textContent,'右移 / 7F');
assert.match(els.note.textContent,/90 ms/);
els.grid.onclick({target:{dataset:{n:'5',bit:'1'}}});
assert.match(els.note.textContent,/60 ms/);
buttons[1].onclick();assert.equal(els.led.textContent,'左移 / FE');
buttons[2].onclick();assert.match(els.note.textContent,/多个键/);
buttons[3].onclick();assert.equal(els.led.textContent,'累积 / FE');
buttons[4].onclick();assert.equal(els.raw.textContent,'11111');
console.log('PASS | 80 editable samples, 5 presets, trigger moved 90 to 60 ms');
