const int buzzerPin = 9;
const int potPin = A15;

const int recordButtonPin = 5;

const int redPin = 4;
const int greenPin = 3;
const int bluePin = 2;

const bool commonAnode = false;

const int buttonPins[] = {13, 12, 11, 10};
const int baseNotes[] = {262, 294, 330, 349};

const unsigned long recordInterval = 50;
const int maxSamples = 1200;

int recordedNotes[maxSamples];

int sampleCount = 0;
bool isRecording = false;
bool isPlayingBack = false;

unsigned long lastSampleTime = 0;

int lastRecordReading = HIGH;
int stableRecordState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(recordButtonPin, INPUT_PULLUP);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  for (int buttonIndex = 0; buttonIndex < 4; buttonIndex++) {
    pinMode(buttonPins[buttonIndex], INPUT_PULLUP);
  }

  setLedGreen();
}

void loop() {
  checkRecordButton();

  if (isPlayingBack == true) {
    return;
  }

  int currentNote = getCurrentNote();

  playNote(currentNote);

  if (isRecording == true) {
    recordCurrentNote(currentNote);
  }
}

int getCurrentNote() {
  int potValue = analogRead(potPin);

  float pitchMultiplier = map(potValue, 0, 1023, 50, 200) / 100.0;

  for (int buttonIndex = 0; buttonIndex < 4; buttonIndex++) {
    if (digitalRead(buttonPins[buttonIndex]) == LOW) {
      return baseNotes[buttonIndex] * pitchMultiplier;
    }
  }

  return 0;
}

void playNote(int noteFrequency) {
  if (noteFrequency > 0) {
    tone(buzzerPin, noteFrequency);
  } else {
    noTone(buzzerPin);
  }
}

void recordCurrentNote(int currentNote) {
  if (millis() - lastSampleTime >= recordInterval) {
    if (sampleCount < maxSamples) {
      recordedNotes[sampleCount] = currentNote;
      sampleCount++;
      lastSampleTime = millis();
    } else {
      stopRecordingAndPlay();
    }
  }
}

void checkRecordButton() {
  int currentReading = digitalRead(recordButtonPin);

  if (currentReading != lastRecordReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime > debounceDelay) {
    if (currentReading != stableRecordState) {
      stableRecordState = currentReading;

      if (stableRecordState == LOW) {
        if (isRecording == false) {
          startRecording();
        } else {
          stopRecordingAndPlay();
        }
      }
    }
  }

  lastRecordReading = currentReading;
}

void startRecording() {
  isRecording = true;
  sampleCount = 0;
  lastSampleTime = millis();

  setLedRed();

  tone(buzzerPin, 1000);
  delay(100);
  noTone(buzzerPin);
}

void stopRecordingAndPlay() {
  isRecording = false;
  noTone(buzzerPin);

  delay(300);

  playRecording();
}

void playRecording() {
  isPlayingBack = true;
  setLedBlue();

  for (int sampleIndex = 0; sampleIndex < sampleCount; sampleIndex++) {
    playNote(recordedNotes[sampleIndex]);
    delay(recordInterval);
  }

  noTone(buzzerPin);
  isPlayingBack = false;
  setLedGreen();
}

void setLedColor(bool redOn, bool greenOn, bool blueOn) {
  if (commonAnode == false) {
    digitalWrite(redPin, redOn);
    digitalWrite(greenPin, greenOn);
    digitalWrite(bluePin, blueOn);
  } else {
    digitalWrite(redPin, !redOn);
    digitalWrite(greenPin, !greenOn);
    digitalWrite(bluePin, !blueOn);
  }
}

void setLedRed() {
  setLedColor(true, false, false);
}

void setLedGreen() {
  setLedColor(false, true, false);
}

void setLedBlue() {
  setLedColor(false, false, true);
}