//
// Created by Buer_vakabauta on 2024/10/24.
//

#ifndef ENCODER_H
#define ENCODER_H

#define  TIM3_ARR 65536 - 1
#define  TIM3_PSC 1 - 1

void Encoder_Init_TIM3(void);
int32_t Encoder_Get(void);

#endif //ENCODER_H
