
#define ARRAY_SIZE(X) (sizeof(X)/sizeof(X[0]))

static const uint8_t SIREN_PIN = 13;
static const uint8_t WLIGHT_PIN = 13;

enum WarningState {
  OFF = LOW,
  ON = HIGH
};

void siren_on() {
    pinMode(SIREN_PIN, ON);
    state[SIREN] = ON;
}

void siren_off() {
    pinMode(SIREN_PIN, OFF);
    state[SIREN] = OFF;
}

void wlight_on() {
    pinMode(WLIGHT_PIN, ON);
    state[WLIGHT] = ON;
}

void wlight_off() {
    pinMode(WLIGHT_PIN, OFF);
    state[WLIGHT] = OFF;
}


struct Command {
  char const* const command;
  void (*f)
}

static const char* CMD_TABLE[] = {
  "SIREN ON",
  "SIREN OFF",
  "WLIGHT ON",
  "WLIGHT OFF",
  "SIREN STATE",
  "WLIGHT STATE"
};

enum CommandIndex {
  SIREN_ON,
  SIREN_OFF,
  WLIGHT_ON,
  WLIGHT_OFF,
  SIREN_STATE,
  WLIGHT_STATE  
};

enum WarningIndex {
  SIREN,
  WLIGHT
};

static uint8_t warning_state[2] = { 
  SIREN_OFF,
  WLIGHT_OFF
};

WarningState state[] = {
  OFF,
  OFF,
};

static const char* SW_VER = "Produce inspection siren. V.0.1";



// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(SIREN_PIN, OUTPUT);
  pinMode(WLIGHT_PIN, OUTPUT);
  wlight_off();
  siren_off();
  Serial.begin(9600);
  Serial.println(SW_VER);  
}

void dispatch_command(String& cmd) {
  // timeout -> empty cmd
  if (cmd.length() == 0)
    return;
    
  bool dispatched = false;
  for (int i = 0; i < ARRAY_SIZE(CMD_TABLE); ++i) {
    if (cmd == CMD_TABLE[i]) {
      Serial.print("Dispatch command: ");
      Serial.println(CMD_TABLE[i]);
      dispatched = true;
    }
  }
  if (! dispatched)
    Serial.print("Command was not dispatched: ");
    Serial.println(cmd);
}

// the loop function runs over and over again forever
void loop() {
  digitalWrite(LED_BUILTIN, HIGH);   // turn the LED on (HIGH is the voltage level)
  delay(100);                       // wait for a second
  digitalWrite(LED_BUILTIN, LOW);    // turn the LED off by making the voltage LOW
  delay(100);                       // wait for a second
  String input = Serial.readString();
  dispatch_command(input);  
}
