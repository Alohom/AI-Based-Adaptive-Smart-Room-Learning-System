int ldrPin = A3;
int tempPin = A4;
int pirPin = 2;
int potPin = A2;
int ledPin = 10;

float meanLight[24] = {0};
int countData[24] = {0};

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {

  
  int hour = map(analogRead(potPin), 0, 1023, 0, 23);

  float light = analogRead(ldrPin);
  int motion = digitalRead(pirPin);

  
  meanLight[hour] = (meanLight[hour] * countData[hour] + light) / (countData[hour] + 1);
  countData[hour]++;

  
  float expectedLight = meanLight[hour];

  
  bool dark = light < (expectedLight * 0.7);  
  bool roomUsed = motion == HIGH;

  if(dark && roomUsed) {
    digitalWrite(ledPin, HIGH);   
  } else {
    digitalWrite(ledPin, LOW);    
  }

  
  Serial.print("Hour: "); Serial.print(hour);
  Serial.print(" Light: "); Serial.print(light);
  Serial.print(" Expected: "); Serial.print(expectedLight);
  Serial.print(" Motion: "); Serial.print(motion);
  Serial.print(" Dark?: "); Serial.println(dark);

  delay(1000);
}
