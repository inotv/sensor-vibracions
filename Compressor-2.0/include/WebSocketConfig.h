#pragma once
#include <WebSocketsServer.h>

#define NUMBER_OF_SAMPLES 720
#define SAMPLE_TRESHOLD 0
#define SEQUENCE_IDLE 0x00
#define GET_SAMPLE 0x10
#define WEBSOCKET_PORT 8765

void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t lenght);

void webSocketSend(String message);

void webSocketBegin();

void webSocketLoop();