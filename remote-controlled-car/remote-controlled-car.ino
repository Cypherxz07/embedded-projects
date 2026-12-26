#include <WiFi.h>
#include <WebServer.h>

#define LEFT_MOTOR_FORWARD 25
#define LEFT_MOTOR_BACKWARD 26
#define LEFT_MOTOR_ENABLE 27
#define RIGHT_MOTOR_FORWARD 32
#define RIGHT_MOTOR_BACKWARD 33
#define RIGHT_MOTOR_ENABLE 14

unsigned long lastCmd = 0;

const char* apSSID = "Remote Controlled Car";
const char* apPassword = "12345678";

const char page[] = R"rawliteral(
<!DOCTYPE html>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body {
  display: grid;
  place-items: center;
  min-height: 50vh;
  margin: 0;
}

button {
  touch-action: none;
  user-select: none;
  width: 100px;
  height: 100px;
  border: 2px gray solid;
  border-radius: 10px;
  margin: 10px;
}

div {
  align-items: center;
}

.stop {
  background-color: red;
  color: white;
}
</style>
<div><button data-cmd="forward">Forward</button></div>
<div>
  <button data-cmd="left">Left</button>
  <button class="stop" data-cmd="stop">Stop</button>
  <button data-cmd="right">Right</button>
</div>
<div><button data-cmd="backward">Backward</button></div>
<script>
let timer;

function release() { clearInterval(timer); send('stop'); }

function send(c) { fetch('/' + c); }

document.querySelectorAll('button').forEach(b => {
  b.onpointerdown = () => {
    clearInterval(timer);
    send(b.dataset.cmd);
    timer = setInterval(() => send(b.dataset.cmd), 200);
  };
  b.onpointerup = b.onpointercancel = release;
});
</script>
)rawliteral";

WebServer server(80);

void handleRoot() {
  server.send(200, "text/html", page);
}

void reply() {
  server.send(200, "text/plain", "ok");
}

void handleForward() {
  moveForward();
  reply();
  lastCmd = millis();
}

void handleBackward() {
  moveBackward();
  reply();
  lastCmd = millis();
}

void handleLeft() {
  moveLeft();
  reply();
  lastCmd = millis();
}

void handleRight() {
  moveRight();
  reply();
  lastCmd = millis();
}

void handleStop() {
  stopMotors();
  reply();
}

void setup() {
  // put your setup code here, to run once:
  pinMode(LEFT_MOTOR_FORWARD, OUTPUT);
  pinMode(LEFT_MOTOR_BACKWARD, OUTPUT);
  pinMode(LEFT_MOTOR_ENABLE, OUTPUT);
  pinMode(RIGHT_MOTOR_FORWARD, OUTPUT);
  pinMode(RIGHT_MOTOR_BACKWARD, OUTPUT);
  pinMode(RIGHT_MOTOR_ENABLE, OUTPUT);

  stopMotors();

  Serial.begin(115200);

  if (!WiFi.softAP(apSSID, apPassword)) {
    Serial.println("AP failed to start");
    return;
  }

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/forward", handleForward);
  server.on("/backward", handleBackward);
  server.on("/left", handleLeft);
  server.on("/right", handleRight);
  server.on("/stop", handleStop);
  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  server.handleClient();
  if (millis() - lastCmd > 500) {
    stopMotors();
  }
}

void moveForward() {
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void moveBackward() {
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, HIGH);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, HIGH);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void moveLeft() {
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, HIGH);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void moveRight() {
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, HIGH);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void stopMotors() {
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  analogWrite(LEFT_MOTOR_ENABLE, 0);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
  analogWrite(RIGHT_MOTOR_ENABLE, 0);
}