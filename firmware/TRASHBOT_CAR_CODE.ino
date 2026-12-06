//rc car code
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <WiFi.h>
#include <WebServer.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

#define s_base 0
#define s_shld 1
#define s_elbw 2
#define s_grip 3

#define ena 25
#define in1 26
#define in2 27
#define enb 14
#define in3 12
#define in4 13

WebServer server(80);

const char page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
 <title>TrashBot Control</title>
 <meta name="viewport" content="width=device-width, initial-scale=1">
 <style>
 body { font-family: sans-serif; background: #333; color: white; text-align:center; padding:10px; }
 .slide { margin: 20px 0; }
 input[type=range] { width:80%; }
 button { width:80px; height:60px; margin:5px; font-size:18px; border-radius:10px; }
 </style>
</head>
<body>
 <h1>TrashBot Remote</h1>
 <h3>Arm</h3>
 <div class="slide">Base <input type="range" min="0" max="180" value="90" oninput="s('base',this.value)"></div>
 <div class="slide">Shoulder <input type="range" min="15" max="165" value="90" oninput="s('shld',this.value)"></div>
 <div class="slide">Elbow <input type="range" min="0" max="150" value="90" oninput="s('elbw',this.value)"></div>
 <div class="slide">Grip <input type="range" min="10" max="90" value="45" oninput="s('grip',this.value)"></div>
 <h3>Car</h3>
 <div>
 <button onmousedown="c('f')" onmouseup="c('s')">FWD</button><br>
 <button onmousedown="c('l')" onmouseup="c('s')">LFT</button>
 <button onmousedown="c('s')">STOP</button>
 <button onmousedown="c('r')" onmouseup="c('s')">RGT</button><br>
 <button onmousedown="c('b')" onmouseup="c('s')">BCK</button>
 </div>
 <script>
 function s(n,v){fetch('/'+n+'?v='+v);}
 function c(d){fetch('/car?d='+d);}
 </script>
</body>
</html>
)rawliteral";

int cvt(int deg){
  return map(deg, 0, 180, 150, 600);
}

void sv(){
  if(server.hasArg("v")){
    int v = server.arg("v").toInt();
    String p = server.uri();
    int pulse = cvt(v);
    
    if(p=="/base") pwm.setPWM(s_base, 0, pulse);
    else if(p=="/shld") pwm.setPWM(s_shld, 0, pulse);
    else if(p=="/elbw") pwm.setPWM(s_elbw, 0, pulse);
    else if(p=="/grip") pwm.setPWM(s_grip, 0, pulse);
  }
  server.send(200,"text/plain","ok");
}

void cr(){
  if(server.hasArg("d")){
    String d = server.arg("d");
    if(d=="f"){
      digitalWrite(in1,1); digitalWrite(in2,0);
      digitalWrite(in3,1); digitalWrite(in4,0);
    }
    else if(d=="b"){
      digitalWrite(in1,0); digitalWrite(in2,1);
      digitalWrite(in3,0); digitalWrite(in4,1);
    }
    else if(d=="l"){
      digitalWrite(in1,0); digitalWrite(in2,1);
      digitalWrite(in3,1); digitalWrite(in4,0);
    }
    else if(d=="r"){
      digitalWrite(in1,1); digitalWrite(in2,0);
      digitalWrite(in3,0); digitalWrite(in4,1);
    }
    else{
      digitalWrite(in1,0); digitalWrite(in2,0);
      digitalWrite(in3,0); digitalWrite(in4,0);
    }
  }
  server.send(200,"text/plain","ok");
}

void setup(){
  Serial.begin(115200);
  WiFi.softAP("TrashBot", "CHANGE_THIS_PASSWORD");
  
  Wire.begin();
  pwm.begin();
  pwm.setPWMFreq(50);

  pinMode(ena, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enb, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);

  digitalWrite(ena, HIGH); 
  digitalWrite(enb, HIGH); 

  server.on("/",[](){server.send_P(200,"text/html",page);});
  server.on("/base",sv);
  server.on("/shld",sv);
  server.on("/elbw",sv);
  server.on("/grip",sv);
  server.on("/car",cr);
  
  server.begin();
}

void loop(){
  server.handleClient();
}