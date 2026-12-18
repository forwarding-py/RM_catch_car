/**
 * @file drv8833.c
 * @brief DRV8833双H桥电机驱动器控制实现
 */

#include "drv8833.h"
#include "tim.h"

/** @brief TIM2引脚的定时器 */
#define IN_TIM2 &htim2
/** @brief TIM3引脚的定时器 */
#define IN_TIM3 &htim3
/** @brief TIM4引脚的定时器 */
#define IN_TIM4 &htim4

/** @brief CHANNEL1引脚的定时器通道 */
#define CH1 TIM_CHANNEL_1
/** @brief CHANNEL2引脚的定时器通道 */
#define CH2 TIM_CHANNEL_2
/** @brief CHANNEL3引脚的定时器通道 */
#define CH3 TIM_CHANNEL_3
/** @brief CHANNEL4引脚的定时器通道 */
#define CH4 TIM_CHANNEL_4

/** @brief 最大速度值 */
#define MAX_SPEED 100


/** @brief 当前衰减模式 */
static DecayMode currentDecayMode = SLOW_DECAY;

/**
 * @brief 设置各通道IN1引脚的PWM占空比
 * @param duty 占空比值
 */
// static inline void __SetIn1PWM(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t duty)
// {
//     __HAL_TIM_SET_COMPARE(htim, channel, duty);
// }
// /**
//  * @brief 设置各通道IN2引脚的PWM占空比
//  * @param duty 占空比值
//  */
// static inline void __SetIn2PWM(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t duty)
// {
//     __HAL_TIM_SET_COMPARE(htim, channel, duty);
//}
static inline void __SetLFIn1PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM2, CH2, duty);//2-2  1IN1
}
static inline void __SetLFIn2PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM2, CH3, duty);//2-3  1IN2
}
static inline void __SetLHIn1PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM3, CH1, duty);//3-1  2IN1
}
static inline void __SetLHIn2PWM(uint8_t duty)
{
   __HAL_TIM_SET_COMPARE(IN_TIM3, CH2, duty);//3-2  2IN2
}
static inline void __SetRFIn1PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM3, CH3, duty);//3-3  3IN1
}
static inline void __SetRFIn2PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM3, CH4, duty);//3-4  3IN2
}static inline void __SetRHIn1PWM(uint8_t duty)
{
   __HAL_TIM_SET_COMPARE(IN_TIM4, CH1, duty);//4-1  4IN1
}
static inline void __SetRHIn2PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM4, CH2, duty);//4-2  4IN2
}
static inline void __SetUDIn1PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM4, CH3, duty);//4-3  5IN1
}
static inline void __SetUDIn2PWM(uint8_t duty)
{
    __HAL_TIM_SET_COMPARE(IN_TIM4, CH4, duty);//4-4  5IN2
}


/**
 * @brief 初始化DRV8833
 */
void DRV8833_Init(void)
{
    HAL_TIM_PWM_Start(IN_TIM2, CH2);
    HAL_TIM_PWM_Start(IN_TIM2, CH3);
    HAL_TIM_PWM_Start(IN_TIM3, CH1);
    HAL_TIM_PWM_Start(IN_TIM3, CH2);
    HAL_TIM_PWM_Start(IN_TIM3, CH3);
    HAL_TIM_PWM_Start(IN_TIM3, CH4);
    HAL_TIM_PWM_Start(IN_TIM4, CH1);
    HAL_TIM_PWM_Start(IN_TIM4, CH2);
    HAL_TIM_PWM_Start(IN_TIM4, CH3);
    HAL_TIM_PWM_Start(IN_TIM4, CH4);
}

/**
 * @brief 设置衰减模式
 * @param mode 衰减模式
 */
void DRV8833_SetDecayMode(DecayMode mode)
{
    currentDecayMode = mode;
}

/**
 * @brief 控制电机前进
 * @param speed 速度值（0-100）
 */
void LF_Forward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;
    
    if (currentDecayMode == FAST_DECAY) {
        __SetLFIn1PWM(speed);
        __SetLFIn2PWM(0);
    } else {
        __SetLFIn1PWM(MAX_SPEED);
        __SetLFIn2PWM(MAX_SPEED - speed);
    }
}
void LH_Forward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetLHIn1PWM(speed);
        __SetLHIn2PWM(0);
    } else {
        __SetLHIn1PWM(MAX_SPEED);
        __SetLHIn2PWM(MAX_SPEED - speed);
    }
}
void RF_Forward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetRFIn1PWM(speed);
        __SetRFIn2PWM(0);
    } else {
        __SetRFIn1PWM(MAX_SPEED);
        __SetRFIn2PWM(MAX_SPEED - speed);
    }
}
void RH_Forward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetRHIn1PWM(speed);
        __SetRHIn2PWM(0);
    } else {
        __SetRHIn1PWM(MAX_SPEED);
        __SetRHIn2PWM(MAX_SPEED - speed);
    }
}
void UD_Forward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetUDIn1PWM(speed);
        __SetUDIn2PWM(0);
    } else {
        __SetUDIn1PWM(MAX_SPEED);
        __SetUDIn2PWM(MAX_SPEED - speed);
    }
}
/**
 * @brief 控制电机后退
 * @param speed 速度值（0-100）
 */
void LF_Backward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;
    
    if (currentDecayMode == FAST_DECAY) {
        __SetLFIn1PWM(0);
        __SetLFIn2PWM(speed);
    } else {
        __SetLFIn1PWM(MAX_SPEED - speed);
        __SetLFIn2PWM(MAX_SPEED);
    }
}
void LH_Backward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetLHIn1PWM(0);
        __SetLHIn2PWM(speed);
    } else {
        __SetLHIn1PWM(MAX_SPEED - speed);
        __SetLHIn2PWM(MAX_SPEED);
    }
}
void RF_Backward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetRFIn1PWM(0);
        __SetRFIn2PWM(speed);
    } else {
        __SetRFIn1PWM(MAX_SPEED - speed);
        __SetRFIn2PWM(MAX_SPEED);
    }
}
void RH_Backward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetRHIn1PWM(0);
        __SetRHIn2PWM(speed);
    } else {
        __SetRHIn1PWM(MAX_SPEED - speed);
        __SetRHIn2PWM(MAX_SPEED);
    }
}
void UD_Backward(uint8_t speed)
{
    if (speed > MAX_SPEED)
        speed = MAX_SPEED;

    if (currentDecayMode == FAST_DECAY) {
        __SetUDIn1PWM(0);
        __SetUDIn2PWM(speed);
    } else {
        __SetUDIn1PWM(MAX_SPEED-speed);
        __SetUDIn2PWM(MAX_SPEED);
    }
}


/**
 * @brief 电机刹车
 */
void LF_Brake(void)
{
    __SetLFIn1PWM(MAX_SPEED);
    __SetLFIn2PWM(MAX_SPEED);
}
void LH_Brake(void)
{
    __SetLHIn1PWM(MAX_SPEED);
    __SetLHIn2PWM(MAX_SPEED);
}
void RF_Brake(void)
{
    __SetRFIn1PWM(MAX_SPEED);
    __SetRFIn2PWM(MAX_SPEED);
}
void RH_Brake(void)
{
    __SetRHIn1PWM(MAX_SPEED);
    __SetRHIn2PWM(MAX_SPEED);
}
void UD_Brake(void)
{
    __SetUDIn1PWM(MAX_SPEED);
    __SetUDIn2PWM(MAX_SPEED);
}
/**
 * @brief 电机滑行
 */
void LF_Coast(void)
{
    __SetLFIn1PWM(0);
    __SetLFIn2PWM(0);
}
void LH_Coast(void)
{
    __SetLHIn1PWM(0);
    __SetLHIn2PWM(0);
}
void RF_Coast(void)
{
    __SetRFIn1PWM(0);
    __SetRFIn2PWM(0);
}
void RH_Coast(void)
{
    __SetRHIn1PWM(0);
    __SetRHIn2PWM(0);
}
void UD_Coast(void)
{
    __SetUDIn1PWM(0);
    __SetUDIn2PWM(0);
}
void Forward(uint8_t speed1,uint8_t speed2,uint8_t speed3,uint8_t speed4)
{
    LF_Forward(speed1);
    LH_Forward(speed2);
    RF_Backward(speed3);
    RH_Backward(speed4);
}
void Backward(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4)
{
    LF_Backward(speed1);
    LH_Backward(speed2);
    RF_Forward(speed3);
    RH_Forward(speed4);
}
void Turn_Left(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4)
{
    LF_Backward(speed1);
    LH_Backward(speed2);
    RF_Backward(speed3);
    RH_Backward(speed4);
}
void Turn_Right(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4)
{
    LF_Forward(speed1);
    LH_Forward(speed2);
    RF_Forward(speed3);
    RH_Forward(speed4);
}
void Move_Left(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4)
{
    LF_Backward(speed1);
    LH_Forward(speed2);
    RF_Backward(speed3);
    RH_Forward(speed4);
}
void Move_Right(uint8_t speed1, uint8_t speed2, uint8_t speed3, uint8_t speed4)
{
    LF_Forward(speed1);
    LH_Backward(speed2);
    RF_Forward(speed3);
    RH_Backward(speed4);
}
void Move_UP(uint8_t speed)
{
    UD_Backward(speed);
}
void Move_DOWN(uint8_t speed)
{
      UD_Forward(speed);
}
void Brake(void)
{
    LF_Brake();
    LH_Brake();
    RF_Brake();
    RH_Brake();
}