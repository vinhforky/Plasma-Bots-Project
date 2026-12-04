#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <PS2X_lib.h>

#define M1_A 2
#define M1_B 3
#define M2_A 4
#define M2_B 5
#define M3_A 7
#define M3_B 6
#define M4_A 1
#define M4_B 0
#define SERVO_1 12
#define SERVO_2 11
#define SERVO_3 10
#define SERVO_4 9
#define SERVO_5 8
#define BUZZER 14
#define SW 3
#define LED_1 15
#define LED_2 13

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

int mapToPulse(int value) {
	return map(min(100, max(0, value)), 0, 100, 0, 4095);
}

#define PS2_DAT 7   // DIN
#define PS2_CMD 2   // DOUT
#define PS2_SEL 10  // CS
#define PS2_CLK 6   // CLK
#define pressures false
#define rumble false

PS2X ps2x;

int error = 1;
int tryNum = 1;

#define SERVO_PULSE_MIN 102  // 0.5 ms
#define SERVO_PULSE_MAX 512  // 2.5 ms
int servoAngle[16] = {90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90};
void servoSetAngle(int ch, int deg) {
	deg = constrain(deg, 0, 180);
	pwm.setPWM(ch, 0, map(deg, 0, 180, SERVO_PULSE_MIN, SERVO_PULSE_MAX));
	servoAngle[ch] = deg;
}
void servoMoveTo(int ch, int deg, float seconds) {
	int from = servoAngle[ch];
	int steps = max(1, (int)(seconds * 50));  // one step per 20 ms PWM frame
	for (int i = 1; i <= steps; i++) {
		servoSetAngle(ch, from + (deg - from) * i / steps);
		delay(20);
	}
}
struct ServoMotion { int from; int to; unsigned long start; unsigned long dur; bool active; };
ServoMotion servoMotion[16];  // zero-initialized: every channel starts inactive
void servoStart(int ch, int deg, float seconds) {
	servoMotion[ch].from = servoAngle[ch];
	servoMotion[ch].to = deg;
	servoMotion[ch].start = millis();
	servoMotion[ch].dur = seconds > 0 ? (unsigned long)(seconds * 1000) : 0;
	servoMotion[ch].active = true;
}
// Nudges every running motion to where it should be right now. Returns true while at least
// one is still moving, so callers can loop on it without tracking channels themselves.
bool servoTickAll() {
	bool running = false;
	for (int ch = 0; ch < 16; ch++) {
		if (!servoMotion[ch].active) continue;
		unsigned long elapsed = millis() - servoMotion[ch].start;
		if (servoMotion[ch].dur == 0 || elapsed >= servoMotion[ch].dur) {
			servoSetAngle(ch, servoMotion[ch].to);  // land exactly on target, never one step short
			servoMotion[ch].active = false;
		} else {
			int from = servoMotion[ch].from;
			int to = servoMotion[ch].to;
			servoSetAngle(ch, from + (to - from) * (int)elapsed / (int)servoMotion[ch].dur);
			running = true;
		}
	}
	return running;
}
void servoWaitAll() {
	while (servoTickAll()) delay(20);
}
void servoRelease(int ch) {
	pwm.setPWM(ch, 0, 4096);  // full-off: the channel stops pulsing and the servo goes slack
}

void setup() {
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(50);
  pinMode(SW, INPUT);
  
  while (error != 0) {
  	delay(1000);
  	error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT, pressures, rumble);
  	Serial.print("#try config ");
  	Serial.println(tryNum);
  	tryNum++;
  }
  
  pwm.setPWM(M1_A, 0, 0);
  pwm.setPWM(M1_B, 0, mapToPulse(0));
  
  pwm.setPWM(M2_A, 0, 0);
  pwm.setPWM(M2_B, 0, mapToPulse(0));
  
  pwm.setPWM(M3_A, 0, 0);
  pwm.setPWM(M3_B, 0, mapToPulse(0));
  
  pwm.setPWM(M4_A, 0, 0);
  pwm.setPWM(M4_B, 0, mapToPulse(0));
  
  servoSetAngle(SERVO_1, 0);
  
  servoSetAngle(SERVO_2, 0);
  
  servoSetAngle(SERVO_3, 0);
  
  servoSetAngle(SERVO_4, 0);
  
  servoSetAngle(SERVO_5, 0);
  
  while (true) {
    ps2x.read_gamepad();
    
    if (ps2x.Analog(PSS_LY) > 150) {
      pwm.setPWM(M1_A, 0, 0);
      pwm.setPWM(M1_B, 0, mapToPulse(100));
      
      pwm.setPWM(M2_A, 0, 0);
      pwm.setPWM(M2_B, 0, mapToPulse(100));
      
      pwm.setPWM(M3_A, 0, 0);
      pwm.setPWM(M3_B, 0, mapToPulse(100));
      
      pwm.setPWM(M4_A, 0, 0);
      pwm.setPWM(M4_B, 0, mapToPulse(100));
    
    } else {
      if (50 > ps2x.Analog(PSS_LY)) {
        pwm.setPWM(M1_A, 0, mapToPulse(100));
        pwm.setPWM(M1_B, 0, 0);
        
        pwm.setPWM(M2_A, 0, mapToPulse(100));
        pwm.setPWM(M2_B, 0, 0);
        
        pwm.setPWM(M3_A, 0, mapToPulse(100));
        pwm.setPWM(M3_B, 0, 0);
        
        pwm.setPWM(M4_A, 0, mapToPulse(100));
        pwm.setPWM(M4_B, 0, 0);
      
      } else {
        if (ps2x.Analog(PSS_LX) > 150) {
          pwm.setPWM(M1_A, 0, 0);
          pwm.setPWM(M1_B, 0, mapToPulse(100));
          
          pwm.setPWM(M2_A, 0, mapToPulse(100));
          pwm.setPWM(M2_B, 0, 0);
          
          pwm.setPWM(M3_A, 0, mapToPulse(100));
          pwm.setPWM(M3_B, 0, 0);
          
          pwm.setPWM(M4_A, 0, 0);
          pwm.setPWM(M4_B, 0, mapToPulse(100));
        
        } else {
          if (50 > ps2x.Analog(PSS_LX)) {
            pwm.setPWM(M1_A, 0, mapToPulse(100));
            pwm.setPWM(M1_B, 0, 0);
            
            pwm.setPWM(M2_A, 0, 0);
            pwm.setPWM(M2_B, 0, mapToPulse(100));
            
            pwm.setPWM(M3_A, 0, 0);
            pwm.setPWM(M3_B, 0, mapToPulse(100));
            
            pwm.setPWM(M4_A, 0, mapToPulse(100));
            pwm.setPWM(M4_B, 0, 0);
          
          } else {
            pwm.setPWM(M1_A, 0, 0);
            pwm.setPWM(M1_B, 0, mapToPulse(0));
            
            pwm.setPWM(M2_A, 0, 0);
            pwm.setPWM(M2_B, 0, mapToPulse(0));
            
            pwm.setPWM(M3_A, 0, 0);
            pwm.setPWM(M3_B, 0, mapToPulse(0));
            
            pwm.setPWM(M4_A, 0, 0);
            pwm.setPWM(M4_B, 0, mapToPulse(0));
          
          }
        }
      }
    }
    if (ps2x.Button(PSB_L2)) {
      servoMoveTo(SERVO_1, 90, 20);
    
    } else {
      servoSetAngle(SERVO_1, 0);
    
    }
  }
}

void loop() {
}

115200 baud
