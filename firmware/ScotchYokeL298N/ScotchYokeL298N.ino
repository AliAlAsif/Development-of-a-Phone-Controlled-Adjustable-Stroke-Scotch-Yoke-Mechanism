#include <WiFi.h>
#include <WebServer.h>

constexpr int ENA = 25, IN1 = 26, IN2 = 27;
constexpr unsigned long TIMEOUT_MS = 2000;
WebServer server(80);
unsigned long lastCommand = 0;
int applied = 0;

const char page[] PROGMEM = R"HTML(
<!doctype html><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Scotch yoke control</title>
<style>body{font:20px system-ui;max-width:440px;margin:48px auto;padding:0 20px}input,button{width:100%;margin:18px 0}button{background:#a32525;color:white;font-size:22px;padding:14px}</style>
<h1>Scotch yoke</h1><label for="speed">Motor duty <output id="value">0%</output></label>
<input id="speed" type="range" min="0" max="100" value="0"><button id="stop">Stop</button>
<label for="supply">Measured motor supply (V)</label>
<input id="supply" type="number" inputmode="decimal" min="0" step="any" placeholder="Enter multimeter reading">
<div>Estimated average motor voltage<br><strong id="volts" style="font: bold 32px system-ui">—</strong></div>
<h2 style="font-size:20px">PWM duty over time</h2>
<svg viewBox="0 0 360 155" style="width:100%" role="img" aria-label="Controller-reported duty over the last 60 seconds">
<g stroke="#d4d9df"><path d="M43 12H345 M43 65H345 M43 118H345"/></g>
<g fill="#344054" font-size="12"><text x="0" y="16">100%</text><text x="8" y="69">50%</text><text x="16" y="122">0%</text><text x="43" y="145">60 s ago</text><text x="320" y="145">Now</text></g>
<path id="trace" fill="none" stroke="#007780" stroke-width="3"/></svg>
<small id="reading">Waiting for controller</small>
<script>
const samples=[];
const supply=document.querySelector('#supply');
let reportedDuty=null;
function updateMeter(){
 const voltage=supply.valueAsNumber;
 document.querySelector('#volts').textContent=reportedDuty!==null && Number.isFinite(voltage) && voltage>=0
  ? (voltage*reportedDuty/100).toFixed(2)+' V' : '—';
}
supply.oninput=updateMeter;
async function sampleDuty(){
 try{
  const response=await fetch('/duty',{cache:'no-store',signal:AbortSignal.timeout(1200)});
  if(!response.ok)throw Error();
  const duty=Number(await response.text());
  if(!Number.isInteger(duty)||duty<0||duty>100)throw Error();
  samples.push({time:performance.now(),duty});
  reportedDuty=duty;
  document.querySelector('#reading').textContent='Controller duty: '+duty+'%';
 }catch{
  reportedDuty=null;
  document.querySelector('#reading').textContent='Waiting for controller';
 }
 const now=performance.now();
 updateMeter();
 while(samples.length && now-samples[0].time>60000)samples.shift();
 let path='';
 samples.forEach((s,i)=>{
  const x=345-(now-s.time)*302/60000, y=118-1.06*s.duty;
  path+=i && s.time-samples[i-1].time<2200 ? ' H'+x+' V'+y : ' M'+x+' '+y;
  path+=' h0.2';
 });
 document.querySelector('#trace').setAttribute('d',path);
 setTimeout(sampleDuty,750);
}
sampleDuty();
const slider=document.querySelector('#speed'), value=document.querySelector('#value');
let running=false, busy=false, generation=0;
function zero(){running=false;generation++;slider.value=0;value.textContent='0%'}
async function halt(){zero();try{await fetch('/stop',{method:'POST'})}catch{}}
async function send(){
 if(busy || !running)return;
 busy=true;const g=generation;
 try{const r=await fetch('/set?p='+slider.value,{method:'POST',signal:AbortSignal.timeout(1200)});
 if(!r.ok)throw Error()}catch{if(g===generation)halt()}finally{busy=false}
}
slider.oninput=()=>{value.textContent=slider.value+'%';if(+slider.value===0){halt();return}running=true;send()};
document.querySelector('#stop').onclick=halt;
document.addEventListener('visibilitychange',()=>{if(document.hidden)halt()});
window.addEventListener('pagehide',()=>{zero();navigator.sendBeacon('/stop')});
setInterval(send,300);
</script>)HTML";

void setMotor(int percent) {
  ledcWrite(ENA, (percent * 255 + 50) / 100);
  applied = percent;
}
void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  digitalWrite(ENA, LOW);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  if (!ledcAttach(ENA, 5000, 8)) {
    Serial.println("PWM setup failed");
    return;
  }
  setMotor(0);
  WiFi.mode(WIFI_AP);
  // Choose a new access-point password before flashing.
  if (!WiFi.softAP("ScotchYoke", "scotch-demo-2026", 1, false, 1)) return;
  Serial.println(WiFi.softAPIP());
  server.on("/", HTTP_GET, [](){
    server.send_P(200, "text/html", page);
  });
  server.on("/duty", HTTP_GET, [](){
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "text/plain", String(applied));
  });
  server.on("/set", HTTP_POST, [](){
    String p = server.arg("p");
    if (p.isEmpty() || p.length() > 3 || p.toInt() > 100 ||
        p[strspn(p.c_str(), "0123456789")] != '\0') {
      setMotor(0);
      server.send(400, "text/plain", "Invalid duty");
      return;
    }
    lastCommand = millis();
    setMotor(p.toInt());
    server.send(200, "text/plain", String(applied));
  });
  server.on("/stop", HTTP_POST, [](){
    setMotor(0);
    server.send(200, "text/plain", "0");
  });
  server.begin();
}
void loop() {
  server.handleClient();
  if (applied && (millis() - lastCommand >= TIMEOUT_MS || !WiFi.softAPgetStationNum())) setMotor(0);
  delay(1);
}
