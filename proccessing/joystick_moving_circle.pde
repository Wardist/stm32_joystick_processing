import processing.serial.*;

Serial myPort;

int xVal = 2048;
int yVal = 2048;

float circleX;
float circleY;

void setup() {
  size(800, 600);

  println(Serial.list());
  myPort = new Serial(this, Serial.list()[1], 9600);
  myPort.bufferUntil('\n');

  circleX = width / 2;
  circleY = height / 2;
}

void draw() {
  background(255);

  // map ADC values to speed from -10 to 10
  float xSpeed = map(xVal, 0, 4095, -10, 10);
  float ySpeed = map(yVal, 0, 4095, -10, 10);

  // remove any possible drifting when joy stick is not touched
  if (abs(xSpeed) < 0.8) {
    xSpeed = 0;
  }
  if (abs(ySpeed) < 0.8) {
    ySpeed = 0;
  }

  // move circle
  circleX += xSpeed;
  circleY += ySpeed;

  // keep circle inside screen
  float r = 50 / 2;
  circleX = constrain(circleX, r, width - r);
  circleY = constrain(circleY, r, height - r);

  fill(0, 100, 255);
  ellipse(circleX, circleY, 50, 50);

  fill(0);
  textSize(16);
  text("ADC X: " + xVal, 20, 30);
  text("ADC Y: " + yVal, 20, 55);
  text("Speed X: " + nf(xSpeed, 1, 2), 20, 80);
  text("Speed Y: " + nf(ySpeed, 1, 2), 20, 105);
}

void serialEvent(Serial myPort) {
  String data = myPort.readStringUntil('\n');

  if (data != null) {
    data = trim(data);

    String[] parts = split(data, ',');

    if (parts.length == 2) {
      xVal = int(parts[0]);
      yVal = int(parts[1]);
    }
  }
}
