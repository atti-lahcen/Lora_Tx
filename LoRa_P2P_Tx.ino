//Last modification on 18/10/2023

#define LED_SEND  PA8
#define LED_RECV  PB2
#define LED_SYNC  PA0
#define VSS_PIN   PB5
#define PWR_ON    LOW

#define NODE_ID   1

#include "DFRobot_SHT20.h"

DFRobot_SHT20 sht20;

double myFreq = 868000000;
uint16_t sf = 12, bw = 0, cr = 0, preamble = 8, txPower = 22;

void send_cb(void) {
  Serial.println("send callback");
}

void setup() {
  pinMode(LED_SEND, OUTPUT);
  digitalWrite(LED_SEND, LOW);
  pinMode(LED_SYNC, OUTPUT);
  digitalWrite(LED_SYNC, HIGH);
  Serial.begin(115200);
  Serial.println("RAK3172_Canopus LoRaWan P2P Example");
  Serial.println("------------------------------------------------------");
  delay(2000);

  if (api.lorawan.nwm.get() != 0) {
    Serial.printf("Set Node device work mode %s\r\n",
                  api.lorawan.nwm.set(0) ? "Success" : "Fail");
    api.system.reboot();
  }

  Serial.println("P2P Start");
  Serial.printf("Hardware ID: %s\r\n", api.system.chipId.get().c_str());
  Serial.printf("Model ID: %s\r\n", api.system.modelId.get().c_str());
  Serial.printf("RUI API Version: %s\r\n",
                api.system.apiVersion.get().c_str());
  Serial.printf("Firmware Version: %s\r\n",
                api.system.firmwareVersion.get().c_str());
  Serial.printf("AT Command Version: %s\r\n",
                api.system.cliVersion.get().c_str());
  Serial.printf("Set P2P mode frequency %3.3f: %s\r\n", (myFreq / 1e6),
                api.lorawan.pfreq.set(myFreq) ? "Success" : "Fail");
  Serial.printf("Set P2P mode spreading factor %d: %s\r\n", sf,
                api.lorawan.psf.set(sf) ? "Success" : "Fail");
  Serial.printf("Set P2P mode bandwidth %d: %s\r\n", bw,
                api.lorawan.pbw.set(bw) ? "Success" : "Fail");
  Serial.printf("Set P2P mode code rate 4/%d: %s\r\n", (cr + 5),
                api.lorawan.pcr.set(cr) ? "Success" : "Fail");
  Serial.printf("Set P2P mode preamble length %d: %s\r\n", preamble,
                api.lorawan.ppl.set(preamble) ? "Success" : "Fail");
  Serial.printf("Set P2P mode tx power %d: %s\r\n", txPower,
                api.lorawan.ptp.set(txPower) ? "Success" : "Fail");
  api.lorawan.registerPSendCallback(send_cb);
  // let's kick-start things by waiting 3 seconds.
  pinMode(VSS_PIN, OUTPUT);
  digitalWrite(VSS_PIN, PWR_ON);
  delay(100);
  Wire.begin();

  Serial.println("SHT20 ");
  sht20.initSHT20();  // Init SHT20 Sensor
  delay(100);
  sht20.checkSHT20();  // Check SHT20 Sensor
}

void loop() {
   float humd = sht20.readHumidity();     // Read Humidity
   float temp = sht20.readTemperature();  // Read Temperature
  Serial.print(" Temperature: ");
  Serial.print(temp, 2);
  Serial.print("C");
  Serial.print("\t Humidity: ");
  Serial.print(humd, 2);
  Serial.println("%");
  String msg = "*" + String(NODE_ID) + "," + String(int(temp*100)) + "," + String(int(humd*100)) + "#";
  Serial.printf("\r\nmsg: ");
  Serial.println(msg);
  uint8_t payload[msg.length()+1];
  for (int i = 0; i < msg.length(); i++) {
    payload[i] = msg[i];}
  Serial.printf("Lenght: %d\r\n",msg.length());
  bool send_result = api.lorawan.psend(sizeof(payload), payload);
  Serial.printf("P2P send %s\r\n", send_result ? "Success" : "Fail");
  delay(180000);
  digitalWrite(LED_SYNC, !digitalRead(LED_SYNC));
}
