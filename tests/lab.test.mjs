import {strict as a} from 'node:assert';
import {calculate} from '../docs/lab/math.mjs';
const base={rf:40000,rg:10000,supply:5,headroom:1.5,resistance:10000,capacitance:1e-7,time:.001,slope:1000/82,intercept:0};
for(const [temperature,sensor,output] of [[0,0,0],[25,250,1250],[50,500,2500]]){const r=calculate({...base,temperature});a.equal(r.sensor,sensor);a.equal(r.output,output);}
const r=calculate({...base,temperature:100});a.equal(r.output,3500);a.equal(r.clipped,true);a.equal(r.valid,false);a.equal(r.firmware,null);
a.ok(Math.abs(calculate({...base,temperature:25}).filtered-1250*(1-Math.exp(-1)))<1e-8);
a.throws(()=>calculate({...base,temperature:25,slope:0}));
a.equal(calculate({...base,temperature:30,rf:0}).firmware,24.6);
console.log('7 signal-chain checks passed');
