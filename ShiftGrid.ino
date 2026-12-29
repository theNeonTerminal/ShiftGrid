#include <EasyShiftout.h>
#include <WiFi.h>
#include <WebServer.h>

const char *ssid = "YOUR SSID";
const char *password = "YOUR PASSWORD";

// Initilizing libraires
EasyShiftout expansion;
WebServer server(80);

//WebPage
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>EasyShiftOut WebServer (74HC595 x3)</title>
    <style>
        * {
        font-family: "cascadia code", system-ui;
        line-height: 1.5;
        }

        body {
        height: 100vh;
        margin: 0;
        padding: 0;
        font-size: 16px;
        background-color: #1D2A35;
        }

        .container {
        display: block;
        margin: 0 auto;
        }

        .led {
        border: 1px solid #000;
        line-height: 45px;
        padding: 10px;
        font-size: xx-large;
        display: inline-block;
        text-align: center;
        border-radius: 5px;
        margin: 10px;
        width: 40%;
        background-color: dodgerblue;
        cursor: default;
        transition: all 0.25s linear;
        }
        .led:hover {
        background-color: #00bfff;
        box-shadow: #00bfff 5px 5px 15px;
        }

        .off {
        background-color: #ff0000;
        padding: 5px;
        border-radius: 5px;
        cursor: pointer;
        color: #000;
        transition: all 0.25s linear;
        }
        .off:hover {
        padding: 5px 20px;
        }

        .on {
        background-color: #00ff00;
        padding: 5px;
        border-radius: 5px;
        cursor: pointer;
        color: #000;
        transition: all 0.25s linear;
        }
        .on:hover {
        padding: 5px 20px;
        }/*# sourceMappingURL=style.css.map */
    </style>
</head>
<body>
    <u><h2>74HC595 EasyShiftOut Library Demo Test with WebServer</h2></u>
    <div class="container">
        <div class="led">
            LED1: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED2: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED3: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED4: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED5: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED6: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED7: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED8: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED9: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED10: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED11: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED12: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED13: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED14: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED15: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED16: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED17: <span class="status off">OFF</span>
        </div>
        <div class="led">
            LED18: <span class="status off">OFF</span> </div>
        <div class="led"> LED19: <span class="status off">OFF</span> </div>
        <div class="led"> LED20: <span class="status off">OFF</span> </div>
        <div class="led"> LED21: <span class="status off">OFF</span> </div>
        <div class="led"> LED22: <span class="status off">OFF</span> </div>
        <div class="led"> LED23: <span class="status off">OFF</span> </div>
        <div class="led"> LED24: <span class="status off">OFF</span> </div>
    </div> <hr>

    <button id="all-on" class="led">Turn all on</button>
    <button id="all-off" class="led">Turn all off</button>
    <button id="random" class="led">Turn on random</button>

    <script>
    const ledStates = {};
    document.querySelectorAll('.led .status').forEach((span, index) => {
        const key = `LED${index}`;
        const isOn = span.classList.contains('on');
        ledStates[key] = isOn;
    });
    document.querySelectorAll('.led .status').forEach((span, index) => {
        span.addEventListener('click', () => {
            const key = `LED${index}`;
            ledStates[key] = !ledStates[key];
            span.textContent = ledStates[key] ? 'ON' : 'OFF';
            span.classList.toggle('on', ledStates[key]);
            span.classList.toggle('off', !ledStates[key]);
            updateServer();
        });
    });
    document.getElementById('random').addEventListener('click', () => {
        const keys = Object.keys(ledStates);
        const randIndex = Math.floor(Math.random() * keys.length);
        const key = keys[randIndex];
        const span = document.querySelectorAll('.led .status')[randIndex];

        ledStates[key] = true;
        span.textContent = 'ON';
        span.classList.add('on');
        span.classList.remove('off');
        updateServer();
    });
    document.getElementById('all-on').addEventListener('click', () => {
        document.querySelectorAll('.led .status').forEach((span, index) => {
            const key = `LED${index}`;
            ledStates[key] = true;
            span.textContent = 'ON';
            span.classList.add('on');
            span.classList.remove('off');
        });
        updateServer();
    });
    document.getElementById('all-off').addEventListener('click', () => {
        document.querySelectorAll('.led .status').forEach((span, index) => {
            const key = `LED${index}`;
            ledStates[key] = false;
            span.textContent = 'OFF';
            span.classList.add('off');
            span.classList.remove('on');
        });
        updateServer();
    });
    function updateServer() {
        const query = Object.keys(ledStates)
            .map(key => `${key.toLowerCase()}=${ledStates[key] ? 1 : 0}`)
            .join('&');
        fetch(`/update?${query}`);
    }

    </script>
</body>
</html>
)rawliteral";

void handleRoot() {server.send(200, "text/html", webpage);}
void handleUpdate() {
  for (int i = 0; i < 24; i++) {
    String key = "led" + String(i);
    bool state = server.arg(key).toInt() == 1;
    expansion.writePort(i, state ? HIGH : LOW);
  }
  server.send(200, "text/plain", "OK");
}

void setup(){
  Serial.begin(115200);

  expansion.begin(3); // 3 registers
  WiFi.mode(WIFI_STA); //WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  server.on("/", handleRoot);
  server.on("/update", handleUpdate);
  server.begin(); //WebServer
  Serial.println("HTTP server started");
  delay(100);
  Serial.println("All setup done!");
}

void loop(){
  // To use exapnsion, do it like this
  // expansion.writePort( portPinNumber (0, 1, ... (8*n)-1) , HIGH/LOW);   n = number of shift registers
  server.handleClient();
}
