
static const char* SW_VER = "Produce inspection siren. V.1.0";

#define ARRAY_SIZE(X) (sizeof(X)/sizeof(X[0]))

static const uint8_t SIREN_PIN = 13;
static const uint8_t WLIGHT_PIN = 13;

enum WarningState {
  OFF = LOW,
  ON = HIGH
};

enum WarningIndex {
  SIREN,
  WLIGHT
};

static uint8_t warning_state[] = { 
  OFF,
  OFF
};

WarningState state[] = {
  OFF,
  OFF,
};

void siren_on() {
    digitalWrite(SIREN_PIN, ON);
    state[SIREN] = ON;
}

void siren_off() {
    digitalWrite(SIREN_PIN, OFF);
    state[SIREN] = OFF;
}

void wlight_on() {
    digitalWrite(WLIGHT_PIN, ON);
    state[WLIGHT] = ON;
}

void wlight_off() {
    digitalWrite(WLIGHT_PIN, OFF);
    state[WLIGHT] = OFF;
}

void siren_state() {
    Serial.print("Siren state: ");
    Serial.println(state[SIREN]);
}

void wlight_state() {
    Serial.print("Warning light state: ");
    Serial.println(state[WLIGHT]);
}

void version() {
    Serial.println(SW_VER);
}

struct Command {
  char const* const command;
  void (*handler)();
};

 
Command CMD_TABLE[] = {
  {"SIREN ON", siren_on},
  {"SIREN OFF", siren_off},
  {"WLIGHT ON", wlight_on},
  {"WLIGHT OFF", wlight_off},
  {"SIREN STATE", siren_state},
  {"WLIGHT STATE", wlight_state},
  {"VER", version},
};

enum CommandIndex {
  SIREN_ON,
  SIREN_OFF,
  WLIGHT_ON,
  WLIGHT_OFF,
  SIREN_STATE,
  WLIGHT_STATE,
  VERSION  
};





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
  Serial.println(LED_BUILTIN);
}

void dispatch_command(String& cmd) {
  // timeout -> empty cmd
  if (cmd.length() == 0)
    return;
    
  bool dispatched = false;
  for (int i = 0; i < ARRAY_SIZE(CMD_TABLE); ++i) {
    if (cmd == CMD_TABLE[i].command) {
      Serial.print("Dispatch command: ");
      Serial.println(CMD_TABLE[i].command);
      CMD_TABLE[i].handler();
      dispatched = true;
    }
  }
  if (! dispatched)
    Serial.print("Command was not dispatched: ");
    Serial.println(cmd);
}

// the loop function runs over and over again forever
void loop() {
  //digitalWrite(LED_BUILTIN, HIGH);   // turn the LED on (HIGH is the voltage level)
  //delay(200);                       // wait for a second
  //digitalWrite(LED_BUILTIN, LOW);    // turn the LED off by making the voltage LOW
  //delay(100);                       // wait for a second
  String input = Serial.readString();
  dispatch_command(input);  
}
