//
// Created by 48230 on 25-7-24.
//
#include "main.h"
#include "tim.h"
#include "gpio.h"
void Steering_engine_init() {
    HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);//开合与放开
    HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_3);//机械臂的俯仰
}

void Grasp() {
    __HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_1,1820);
}

void Loosen() {
    __HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_1,2500);
}





