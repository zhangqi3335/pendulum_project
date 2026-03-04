//
// Created by Buer_vakabauta on 2024/10/27.
//

#ifndef CLIONSTM32DEMO_ESP8266_H
#define CLIONSTM32DEMO_ESP8266_H
#include "stm32f10x.h"
void ESP_Send(const char* str);
void ESP_Connect();
void ESP_Transport_Mode_Open();
void ESP_Transport_Mode_Close();


#endif //CLIONSTM32DEMO_ESP8266_H
