#define PWM_PIN 11
#define LED_OFF 0
#define LED_DIM 80
#define LED_MID 160
#define LED_FULL  255


typedef enum{
  LIGHT_OFF,
  LIGHT_DIM,
  LIGHT_MED,
  LIGHT_FULL
}states_t;

typedef enum{
  ON,
  OFF
}events_t;


states_t Curr_State;
events_t Curr_Event;

void StateChange(events_t event){
  switch(Curr_State){
    case LIGHT_OFF:
      switch(event){
        case ON:
          analogWrite(PWM_PIN, LED_DIM);
          Curr_State = LIGHT_DIM;
          break; 
      }
      break;
    case LIGHT_DIM:
      switch(event){
        case ON:
          analogWrite(PWM_PIN, LED_MID);
          Curr_State = LIGHT_MED;
          break;
        case OFF:
          analogWrite(PWM_PIN, LED_OFF);
          Curr_State = LIGHT_OFF;
          break;  
      }
      break;
    case LIGHT_MED:
      switch(event){
        case ON:
          analogWrite(PWM_PIN, LED_FULL);
          Curr_State = LIGHT_FULL;
          break;
        case OFF:
          analogWrite(PWM_PIN, LED_OFF);
          Curr_State = LIGHT_OFF;
          break;  
      }
      break;
    case LIGHT_FULL:
      switch(event){
        case ON:
          analogWrite(PWM_PIN, LED_DIM);
          Curr_State = LIGHT_DIM;
          break;
        case OFF:
          analogWrite(PWM_PIN, LED_OFF);
          Curr_State = LIGHT_OFF;
          break;  
      }
      break;
  }
}

void setInitialState(){
  Curr_State = LIGHT_OFF;
}

void setup() {

  setInitialState();
  Serial.begin(115200);
  Serial.println("Enter ON(o) or OFF(x)");
  Serial.println("------------------------------------");

}

void loop() {
  
  if(Serial.available()>0){
    char event_inp = Serial.read();
    if(event_inp == 'o'){
      Curr_Event = ON;
      StateChange(Curr_Event);
    }else if(event_inp == 'x'){
      Curr_Event = OFF;
      StateChange(Curr_Event);
    }else{
      Serial.println("------------Enter a valid Char----------");
    }

    while (Serial.available()) Serial.read();

  }

}
