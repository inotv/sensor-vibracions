 #include "AdafruitManager.h"

AdafruitManager::AdafruitManager(Memory* memory) :
    mem(memory),
    io(IO_USERNAME, IO_KEY, memory->getSSID().c_str(), memory->getWiFiPassword().c_str())
{
  io.connect();
  feed = io.feed("acceleration", FEED_OWNER);
  Serial.print("Connecting to Adafruit: ");
  while(io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.println(io.statusText());  
}

void AdafruitManager::updateAcceleration(double acc)
{
  feed->save(acc);
}

void AdafruitManager::loop()
{
  io.run();
}
