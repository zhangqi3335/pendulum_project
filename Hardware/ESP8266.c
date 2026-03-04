//
// Created by Buer_vakabauta on 2024/10/27.
//
#include "UART.h"
#include "ESP8266.h"
#include "Delay.h"
#include "OLED.h"
#define commend_connect_TCP UART_SendString("AT+CIPSTART=\"TCP\",\"192.168.221.21\",1347\r\n")

void ESP_Send(const char* str){
    UART_SendString("AT+CIPMODE=1\r\n");
    UART_SendString("AT+CIPSEND\r\n");
    UART_SendString(str);
    UART_SendString("AT+CIPMODE=0\r\n");
}

void ESP_Connect(){
   // UART_SendString("AT+RST");
    //UART_SendString("AT+CWMODE=1");
    //UART_SendString("AT+CIPMUX=0");
    UART_SendString("AT\r\n");//避免行首吞字
    Delay_ms(1000);
    UART_SendString("AT+CIPSTART=\"TCP\",\"192.168.221.21\",1347\r\n");
    Delay_ms(1000);
}


void ESP_Transport_Mode_Open(){
    UART_SendString("AT+CIPMODE=1\r\n");
    Delay_ms(1000);
    UART_SendString("AT+CIPSEND\r\n");
    Delay_ms(1000);


}

void ESP_Transport_Mode_Close(){
    UART_SendString("AT+CIPMODE=0\r\n");
}

void ESP_Reset(){
    UART_SendString("AT+RST\r\n");

}
