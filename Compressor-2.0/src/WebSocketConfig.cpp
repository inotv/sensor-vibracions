#include "WebSocketConfig.h"

WebSocketsServer webSocket(WEBSOCKET_PORT);
uint8_t socketNumber;
bool webSocketConnected = false;

void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t lenght)
{
  switch (type)
  {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected!\n", num);
      //
      webSocketConnected = false;
      break;
    case WStype_CONNECTED:
      Serial.printf("[%u] Connected from ", num);
      Serial.println(webSocket.remoteIP(num));
      // send message back to client
      webSocket.sendTXT(num, "Connected");
      webSocketConnected = true;
      socketNumber = num;
      break;
    case WStype_TEXT:
      // Serial.printf("[%u] get Text 2: %s\n", num, payload);
      break;
    default:
      Serial.println("Case?");
      break;
  }
}

void webSocketSend(String message)
{
    if (webSocketConnected){
        webSocket.sendTXT(socketNumber, message);
    }
}

void webSocketBegin()
{
    webSocket.begin();
    webSocket.onEvent(webSocketEvent);

}

void webSocketLoop()
{
    webSocket.loop();
}


