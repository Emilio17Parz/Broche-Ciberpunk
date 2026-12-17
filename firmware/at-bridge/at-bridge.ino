// Diagnostic only: USB serial <-> ESP32-C3 UART passthrough on the RP2040.
// Pins and flow control from LilyGO example/Micropython/esp32c3_port/esp_at_port.py.
void setup(){
  Serial.begin(115200);
  Serial2.setTX(8);Serial2.setRX(9);Serial2.setCTS(10);Serial2.setRTS(11);
  Serial2.setFIFOSize(1024);Serial2.begin(115200);
}
void loop(){
  while(Serial.available())Serial2.write(Serial.read());
  while(Serial2.available())Serial.write(Serial2.read());
}
