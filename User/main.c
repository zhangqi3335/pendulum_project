//
// Created by Buer_vakabauta on 2024/10/16.
//
#define DEBUG 1
#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Motor.h"
#include "ADCconfig.h"
#include "Encoder.h"
#include "Timer.h"
#include "PID.h"
#include "math.h"
#ifdef DEBUG
#include "OLED.h"
#include "UART.h"
#include "ESP8266.h"
#include "stdio.h"
#include "cstring"
#else
#include "NODEBUG.h"
#endif

float angle0=0;
float angle = 0;

int32_t cnt=0;
float pwm=0;
float pwm1=0;
float pwm2=0;
PID_structer angle_PID;
PID_structer pos_PID;

int main() {
//-----------------------------------
    int16_t motor_speed = 0;

//-------------------------------------
    angle_PID.KP=58;
    angle_PID.KD=-485;
    pos_PID.KP=-3;
    Adc_Init();
    Motor_Init();
    Encoder_Init_TIM3();
//-------------------------------------


    UART_Init(115200);
    Delay_ms(3000);
    ESP_Connect();
    ESP_Transport_Mode_Open();
    UART_SendString("ESP Connected!");
    angle0 = ADC_read();

    Timer_Init_TIM4();
//------------------------------------------------------


    while(1){
        if(strlen(uart_buffer)!=0){
            UART_SendString(uart_buffer);
            if(uart_buffer[1]=='1') {
                //设置速度和转动时间
                uint32_t delay_time=0;
                uint8_t loop_cnt;
                uint32_t stop_time=0;
                sscanf(uart_buffer, "#1,%d,%d,%d,%d", &motor_speed, &delay_time,&loop_cnt,&stop_time);
                while(loop_cnt) {

                    Motor_SetSpeed(motor_speed);
                    Delay_ms(delay_time);
                    Motor_SetSpeed(0);
                    Delay_ms(stop_time);
                    Motor_SetSpeed(-motor_speed);
                    Delay_ms(delay_time);
                    Motor_SetSpeed(0);
                    Delay_ms(stop_time);
                    loop_cnt--;

                }
                Motor_SetSpeed(0);
                UART_clearBuffer();
            }

            else if(uart_buffer[1]=='2') {
                Motor_SetSpeed(1000);
                Delay_ms(100);//启摆
                Motor_SetSpeed(0);
                while (1){
                    int16_t angle1=angle;
                    Delay_ms(50);
                    int16_t angle2=angle;
                    if(angle>165&&angle<195){ Delay_ms(500);
                        continue;}
                    else if(angle2>angle1){
                        Motor_SetSpeed(-1000);
                        Delay_ms(200);//启摆
                        Motor_SetSpeed(0);
                    }
                    else{
                        Motor_SetSpeed(1000);
                        Delay_ms(200);//启摆
                        Motor_SetSpeed(0);
                    }
                    Delay_ms(200);

                }

            }
            else if(uart_buffer[1]=='3'){
                PID_init(&angle_PID);
                PID_init(&pos_PID);

                cnt=65535;
                while (1) {
                    pwm1 = Cal_Speed(&angle_PID, 183, angle);
                    pwm2 = Position_PID(&pos_PID, Speedrate, 0);
                    pwm = pwm1 + pwm2;

                    if(angle<90||angle>270){ Motor_SetSpeed(0);UART_SendString("PWM OUT OF RANGE!");break;}
                    Motor_SetSpeed(pwm);
                    Delay_ms(20);
                }
                UART_clearBuffer();


            }
            else if(uart_buffer[1]=='4') {
                    auto_run();
                UART_clearBuffer();
            }


            else UART_clearBuffer();
            }


        }

    }







void TIM4_IRQHandler(void)
{

    if (TIM_GetITStatus(TIM4, TIM_IT_Update) == SET){
        if (cnt == 65535) {
            if (strlen(uart_buffer) != 0) {
                switch (uart_buffer[1]) {
                    case '1': angle_PID.KP++; break;
                    case '2': angle_PID.KI++; break;
                    case '3': angle_PID.KD+=5; break;
                    case '4': angle_PID.KP--; break;
                    case '5': angle_PID.KI--; break;
                    case '6': angle_PID.KD-=5; break;
                    case '7': pos_PID.KP++; break;
                    case '8': pos_PID.KI++; break;
                    case '9': pos_PID.KD++; break;
                    case '0': pos_PID.KP--; break;
                    case 'a': pos_PID.KI--; break;
                    case 'b': pos_PID.KD--; break;
                    default:
                        // 无效输入处理逻辑，可根据需求添加
                        break;
                }

                // 格式化并发送 PID 参数
                char buffer2[64];
                sprintf(buffer2, "PID: Angle(KP: %d, KI: %d, KD: %d) Position(KP: %d, KI: %d, KD: %d)\n",
                        angle_PID.KP, angle_PID.KI, angle_PID.KD, pos_PID.KP, pos_PID.KI, pos_PID.KD);
                UART_SendString(buffer2);

                // 清除缓冲区
                UART_clearBuffer();

            }
        }

    }

        Speedrate=Encoder_Get();
        angle=ADC_read()*0.08789;
        char buffer[32];
        sprintf(buffer, "%.2f,%d,%.2f\n", angle, Speedrate,pwm);
        UART_SendString(buffer);

        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);

}