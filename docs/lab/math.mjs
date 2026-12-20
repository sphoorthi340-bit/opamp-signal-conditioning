export function calculate({temperature,rf,rg,supply,headroom,adcMin=150,adcMax=3100,slope=1000/82,intercept=0,resistance,capacitance,time}) {
  const values=[temperature,rf,rg,supply,headroom,adcMin,adcMax,slope,intercept,resistance,capacitance,time];
  if(!values.every(Number.isFinite)||rg<=0||rf<0||resistance<=0||capacitance<=0||supply<=headroom||headroom<0||slope<=0||time<0)throw Error('Enter finite values, positive resistances/capacitance/calibration and supply above headroom.');
  const sensor=temperature*10,gain=1+rf/rg,ideal=sensor*gain,limit=(supply-headroom)*1000;
  const output=Math.max(0,Math.min(limit,ideal));
  const tau=resistance*capacitance,filtered=output*(1-Math.exp(-time/tau));
  const clipped=output!==ideal,valid=output>=adcMin&&output<=adcMax;
  return {sensor,gain,ideal,output,limit,tau,filtered,clipped,valid,firmware:valid?(output-intercept)/slope:null};
}
