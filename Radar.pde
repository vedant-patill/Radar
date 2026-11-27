
import processing.serial.*;

Serial myPort;

int angle = 90;
int distance = 400;
String data = "";

void setup() {
  size(800, 600);

  println(Serial.list());

  // Change 0 to the Arduino's port index
  myPort = new Serial(this, Serial.list()[0], 9600);
  myPort.bufferUntil('\n');
}

void serialEvent(Serial p) {
  data = p.readStringUntil('\n');

  if (data != null) {
    data = trim(data);
    String[] values = split(data, ',');

    if (values.length == 2) {
      angle = int(values[0]);
      distance = int(values[1]);
    }
  }
}

void draw() {
  background(0);

  translate(width/2, height-40);

  stroke(0, 255, 0);
  noFill();

  // Radar circles
  for (int r = 150; r <= 450; r += 150) {
    arc(0, 0, r, r, PI, TWO_PI);
  }

  // Radar lines
  for (int a = 0; a <= 180; a += 30) {
    float x = 450 * cos(radians(180-a));
    float y = -450 * sin(radians(180-a));
    line(0, 0, x, y);
  }

  // Scanning line
  float sx = 450 * cos(radians(180-angle));
  float sy = -450 * sin(radians(180-angle));

  stroke(0, 255, 0);
  strokeWeight(3);
  line(0, 0, sx, sy);

  // Detected object
  if (distance > 0 && distance <= 150) {
    float d = map(distance, 0, 150, 0, 450);

    float ox = d * cos(radians(180-angle));
    float oy = -d * sin(radians(180-angle));

    fill(255, 0, 0);
    noStroke();
    ellipse(ox, oy, 12, 12);
  }

  fill(0, 255, 0);
  textSize(18);
  text("ULTRASONIC RADAR", -120, -510);
  text("Angle: " + angle + " deg", -370, -480);
  text("Distance: " + distance + " cm", 130, -480);
}
